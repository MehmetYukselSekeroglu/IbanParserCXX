#ifndef IBANANALYZER_H
#define IBANANALYZER_H

#include <QString>
#include <QMap>
#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>

#ifdef HAVE_GUMBO
#include <gumbo.h>
#endif

class IBANAnalyzer : public QObject
{
    Q_OBJECT

public:
    struct IBANData {
        QString country;
        int standardLength;
        bool sepaSupport;
        QString accountCheck;
        QString branchCheck;
        QString countryCode;
        QString controlNumber;
        QString bankCode;
        QString reserveCode;
        QString accountNumber;
        QString bankName;
        QString branchCode;
        QString customerNumber;
        QString accountSuffixCode;
        bool isValid;
        QString errorMessage;
        QString city;
        QString district;
        bool webDataAvailable;
    };

    explicit IBANAnalyzer(QObject *parent = nullptr);
    IBANData analyzeIBAN(const QString &iban);

private slots:
    void onWebDataReceived(QNetworkReply *reply);

private:
    void initializeBankCodes();
    QMap<QString, QString> bankCodes;
    QString cleanIBAN(const QString &iban);
    QStringList countryDetect(const QString &iban);
    IBANData parseTurkishIBAN(const QString &iban);
    IBANData parseOtherIBAN(const QString &iban);

#ifdef HAVE_GUMBO
    void scrapeWebData(const QString &iban, IBANData &data);
    QString extractTextFromElement(GumboNode* element);
    void parseHTMLTable(GumboNode* node, QString &city, QString &district);
#endif

    QNetworkAccessManager *networkManager;
};

#endif // IBANANALYZER_H
