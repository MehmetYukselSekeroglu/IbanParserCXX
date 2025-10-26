#include "ibananalyzer.h"
#include <QRegularExpression>
#include <QNetworkRequest>
#include <QEventLoop>
#include <QDebug>

IBANAnalyzer::IBANAnalyzer(QObject *parent) : QObject(parent)
{
    initializeBankCodes();
    networkManager = new QNetworkAccessManager(this);
    connect(networkManager, &QNetworkAccessManager::finished,
            this, &IBANAnalyzer::onWebDataReceived);
}

void IBANAnalyzer::initializeBankCodes()
{
    bankCodes = {
        {"00001", "TC Merkez Bankası"},
        {"00004", "İller Bankası"},
        {"00010", "Ziraat Bankası"},
        {"00012", "Halkbank"},
        {"00015", "Vakıflar Bankası"},
        {"00017", "Kalkınma Bankası"},
        {"00029", "Birleşik Fon Bankası"},
        {"00032", "Türk Ekonomi Bankası"},
        {"00046", "Akbank"},
        {"00059", "Şekerbank"},
        {"00062", "Garanti Bankası"},
        {"00064", "İş Bankası"},
        {"00067", "Yapı ve Kredi Bankası"},
        {"00099", "ING Bank"},
        {"00100", "Adabank"},
        {"00111", "Finansbank"},
        {"00123", "HSBC"},
        {"00132", "Takasbank"},
        {"00134", "Denizbank"},
        {"00135", "Anadolu Bank"},
        {"00137", "Rabobank"},
        {"00138", "Dilerbank"},
        {"00139", "GSD Bank"},
        {"00141", "Nurol Yatırım Bankası"},
        {"00142", "Bankpozitif Kredi ve Kalkınma Bankası"},
        {"00143", "Aktif Yatırım Bankası"},
        {"00146", "Odea Bank"},
        {"00147", "Bank of Tokyo-Mitsubishi UFJ Turkey"},
        {"00203", "Albaraka Türk Katılım Bankası"},
        {"00205", "Kuveyt Türk Katılım Bankası"},
        {"00206", "Türkiye Finans Katılım Bankası"},
        {"00209", "Ziraat Katılım Bankası"},
        {"00210", "Vakıf Katılım Bankası"},
        {"00806", "Merkezi Kayıt Kuruluşu"},
        {"00109", "ICBC Turkey Bank"}
    };
}

QString IBANAnalyzer::cleanIBAN(const QString &iban)
{
    // remove() const QString üzerinde çalışmaz, bu yüzden kopya oluştur
    QString cleaned = iban;
    cleaned.remove(' ');
    return cleaned.toUpper();
}

QStringList IBANAnalyzer::countryDetect(const QString &iban)
{
    if(iban.length() < 2) return {"Unknown", "0", "false", "false", "false", "XX"};

    QString countryCode = iban.left(2).toUpper();

    if(countryCode == "TR") {
        return {"Turkey", "26", "true", "true", "true", "TR"};
    }
    else if(countryCode == "DE") {
        return {"Germany", "22", "true", "true", "true", "DE"};
    }
    else if(countryCode == "FR") {
        return {"France", "27", "true", "true", "true", "FR"};
    }
    else if(countryCode == "NL") {
        return {"Netherlands", "18", "true", "true", "true", "NL"};
    }
    else if(countryCode == "GB") {
        return {"United Kingdom", "22", "true", "true", "true", "GB"};
    }

    return {"Other", "0", "false", "false", "false", countryCode};
}

IBANAnalyzer::IBANData IBANAnalyzer::parseTurkishIBAN(const QString &iban)
{
    IBANData data;
    data.isValid = false;

    if(iban.length() != 26) {
        data.errorMessage = "IBAN length invalid for Turkey";
        return data;
    }

    try {
        data.controlNumber = iban.mid(2, 2);
        data.bankCode = iban.mid(4, 5);
        data.reserveCode = iban.mid(9, 1);
        data.accountNumber = iban.mid(10, 16);
        data.branchCode = iban.mid(10, 4);
        data.customerNumber = iban.mid(13, 9);
        data.accountSuffixCode = iban.mid(22, 4);

        if(bankCodes.contains(data.bankCode)) {
            data.bankName = bankCodes[data.bankCode];
            data.isValid = true;
        } else {
            data.bankName = "Bilinmeyen Banka";
            data.isValid = false;
            data.errorMessage = "Banka kodu tanınmadı";
        }
    }
    catch(const std::exception&) {
        data.errorMessage = "Türk IBAN'ı için eksik veri";
        data.isValid = false;
    }

    return data;
}

IBANAnalyzer::IBANData IBANAnalyzer::parseOtherIBAN(const QString &iban)
{
    IBANData data;
    data.controlNumber = "DESTEKLENMİYOR";
    data.bankCode = "DESTEKLENMİYOR";
    data.reserveCode = "DESTEKLENMİYOR";
    data.accountNumber = "DESTEKLENMİYOR";
    data.bankName = "DESTEKLENMİYOR";
    data.branchCode = "DESTEKLENMİYOR";
    data.customerNumber = "DESTEKLENMİYOR";
    data.accountSuffixCode = "DESTEKLENMİYOR";
    data.isValid = false;
    data.errorMessage = "Bu ülke tam olarak desteklenmiyor";

    return data;
}

#ifdef HAVE_GUMBO

QString IBANAnalyzer::extractTextFromElement(GumboNode* element)
{
    if (element->type != GUMBO_NODE_ELEMENT) {
        return "";
    }

    QString result;
    GumboVector* children = &element->v.element.children;
    for (unsigned int i = 0; i < children->length; ++i) {
        GumboNode* child = static_cast<GumboNode*>(children->data[i]);
        if (child->type == GUMBO_NODE_TEXT) {
            result += QString::fromUtf8(child->v.text.text);
        } else if (child->type == GUMBO_NODE_ELEMENT) {
            result += extractTextFromElement(child);
        }
    }
    return result.trimmed();
}

void IBANAnalyzer::parseHTMLTable(GumboNode* node, QString &city, QString &district)
{
    if (node->type != GUMBO_NODE_ELEMENT) {
        return;
    }

    if (node->v.element.tag == GUMBO_TAG_TABLE) {
        GumboAttribute* classAttr = gumbo_get_attribute(&node->v.element.attributes, "class");
        if (classAttr) {
            QString className = QString::fromUtf8(classAttr->value);
            if (className.contains("table") && className.contains("table-bordered") &&
                className.contains("table-sm") && className.contains("table-resolve-verify")) {

                QVector<QString> tableData;

                std::function<void(GumboNode*)> extractTableData = [&](GumboNode* n) {
                    if (n->type == GUMBO_NODE_ELEMENT) {
                        if (n->v.element.tag == GUMBO_TAG_TD) {
                            QString text = extractTextFromElement(n);
                            if (!text.isEmpty()) {
                                tableData.append(text);
                            }
                        }
                        GumboVector* children = &n->v.element.children;
                        for (unsigned int i = 0; i < children->length; ++i) {
                            extractTableData(static_cast<GumboNode*>(children->data[i]));
                        }
                    }
                };

                extractTableData(node);

                if (tableData.size() >= 3) {
                    district = tableData[1];
                    city = tableData[2];
                }
                return;
            }
        }
    }

    GumboVector* children = &node->v.element.children;
    for (unsigned int i = 0; i < children->length; ++i) {
        parseHTMLTable(static_cast<GumboNode*>(children->data[i]), city, district);
    }
}

void IBANAnalyzer::scrapeWebData(const QString &iban, IBANData &data)
{
    QString url = QString("https://iban.gen.tr/iban-cozumleme-ve-dogrulama?kod=%1").arg(iban);
    QNetworkRequest request;
    request.setUrl(QUrl(url));
    request.setRawHeader("User-Agent", "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36");

    QNetworkAccessManager localManager;
    QEventLoop loop;
    QObject::connect(&localManager, &QNetworkAccessManager::finished, &loop, &QEventLoop::quit);

    QNetworkReply *reply = localManager.get(request);
    loop.exec();

    if(reply->error() == QNetworkReply::NoError) {
        QByteArray htmlData = reply->readAll();
        GumboOutput* output = gumbo_parse(htmlData.constData());

        if(output) {
            QString city, district;
            parseHTMLTable(output->root, city, district);

            if(!city.isEmpty() && city != ">> ALINAMADI <<") {
                data.city = city;
                data.district = district;
                data.webDataAvailable = true;
            }

            gumbo_destroy_output(&kGumboDefaultOptions, output);
        }
    }
    reply->deleteLater();
}
#endif

void IBANAnalyzer::onWebDataReceived(QNetworkReply *reply)
{
    reply->deleteLater();
}

IBANAnalyzer::IBANData IBANAnalyzer::analyzeIBAN(const QString &iban)
{
    QString cleanedIBAN = cleanIBAN(iban);
    QStringList countryInfo = countryDetect(cleanedIBAN);

    IBANData data;
    data.country = countryInfo[0];
    data.standardLength = countryInfo[1].toInt();
    data.sepaSupport = (countryInfo[2] == "true");
    data.accountCheck = countryInfo[3];
    data.branchCheck = countryInfo[4];
    data.countryCode = countryInfo[5];
    data.isValid = false;
    data.webDataAvailable = false;
    data.city = ">> ALINAMADI <<";
    data.district = ">> ALINAMADI <<";

    int rawLength = cleanedIBAN.length();

    if(rawLength != data.standardLength && data.standardLength > 0) {
        data.errorMessage = QString("IBAN uzunluk uyumsuzluğu. Beklenen: %1, Girilen: %2")
                                .arg(data.standardLength).arg(rawLength);
        return data;
    }

    if(countryInfo[0] == "Turkey") {
        data = parseTurkishIBAN(cleanedIBAN);

#ifdef HAVE_GUMBO
        if(data.isValid) {
            scrapeWebData(cleanedIBAN, data);
        }
#endif
    } else if(countryInfo[0] != "Unknown") {
        data = parseOtherIBAN(cleanedIBAN);
    } else {
        data.errorMessage = "Bilinmeyen ülke kodu";
    }

    if(data.isValid) {
        data.country = countryInfo[0];
        data.standardLength = countryInfo[1].toInt();
        data.sepaSupport = (countryInfo[2] == "true");
        data.accountCheck = countryInfo[3];
        data.branchCheck = countryInfo[4];
        data.countryCode = countryInfo[5];
    }

    return data;
}
