#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "ibananalyzer.h"

#include <QMessageBox>
#include <QDateTime>
#include <QApplication>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , analyzer(new IBANAnalyzer(this))
{
    ui->setupUi(this);

    // Başlangıç ayarları
    setWindowTitle("IBAN Parser - Kurumsal Analiz Aracı");

    // Status bar'ı ayarla
    showStatusMessage("Uygulama başlatıldı - IBAN girişi bekleniyor...");

    // İlk açılışta temiz bir arayüz
    ui->textBrowser_output->setHtml(
        "<div style='text-align: center; padding: 50px; color: #6c757d;'>"
        "<h3>🏦 IBAN Parser'a Hoş Geldiniz</h3>"
        "<p>IBAN numaranızı üstteki alana girip çözümle butonuna tıklayın.</p>"
        "<p>Detaylı banka bilgileri, şube kodu ve coğrafi konum bilgileri burada görüntülenecektir.</p>"
        "</div>"
        );
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::showStatusMessage(const QString &message, bool isError)
{
    QString color = isError ? "red" : "white";
    ui->statusbar->setStyleSheet(QString("QStatusBar { color: %1; }").arg(color));
    ui->statusbar->showMessage(QString("🕒 %1 | %2").arg(QDateTime::currentDateTime().toString("hh:mm:ss"), message));
}

void MainWindow::on_pushButton_parse_clicked()
{
    QString iban = ui->lineEdit_iban_input->text().trimmed();

    if(iban.isEmpty()) {
        QMessageBox::warning(this, "Uyarı",
                             "❌ Lütfen bir IBAN numarası giriniz.\n\n"
                             "Örnek: TR330006100519786457841326");
        ui->lineEdit_iban_input->setFocus();
        return;
    }

    // UI feedback
    ui->pushButton_parse->setText("⏳ Çözümleniyor...");
    ui->pushButton_parse->setEnabled(false);
    showStatusMessage("IBAN analiz ediliyor, lütfen bekleyin...");

    // UI'ı güncelle
    QApplication::processEvents();

    // IBAN analizini yap
    IBANAnalyzer::IBANData result = analyzer->analyzeIBAN(iban);

    // UI'ı eski haline getir
    ui->pushButton_parse->setText("🚀 IBAN Çözümle");
    ui->pushButton_parse->setEnabled(true);

    // Sonuçları göster
    displayResults(result);

    // Status bar'ı güncelle
    if(result.isValid) {
        showStatusMessage(QString("✅ IBAN başarıyla çözümlendi - %1").arg(result.bankName));
    } else {
        showStatusMessage("❌ IBAN çözümleme başarısız", true);
    }
}

void MainWindow::on_pushButton_clear_clicked()
{
    ui->lineEdit_iban_input->clear();
    ui->textBrowser_output->clear();
    ui->textBrowser_output->setHtml(
        "<div style='text-align: center; padding: 50px; color: #6c757d;'>"
        "<h3>🧹 Temizlendi</h3>"
        "<p>IBAN numaranızı üstteki alana girip çözümle butonuna tıklayın.</p>"
        "</div>"
        );
    ui->lineEdit_iban_input->setFocus();
    showStatusMessage("Alanlar temizlendi - Yeni IBAN girişi bekleniyor...");
}

void MainWindow::on_lineEdit_iban_input_returnPressed()
{
    on_pushButton_parse_clicked();
}

void MainWindow::displayResults(const IBANAnalyzer::IBANData &result)
{
    QString htmlResult;

    htmlResult.append("<div style='font-family: Arial, sans-serif; margin: 20px;'>");

    if(result.isValid) {
        // Tablo oluştur
        htmlResult.append("<table width='100%' cellpadding='0' cellspacing='0' border='0'>");

        // Header
        htmlResult.append("<tr><td colspan='2' bgcolor='#2E86AB' style='color:white; padding:15px; text-align:center; font-size:18px; font-weight:bold;'>");
        htmlResult.append("IBAN Analiz Raporu");
        htmlResult.append("</td></tr>");

        // Temel Bilgiler
        htmlResult.append("<tr><td colspan='2' bgcolor='#F8F9FA' style='padding:10px; font-weight:bold;'>📊 Temel Bilgiler</td></tr>");

        htmlResult.append("<tr><td width='30%' style='padding:8px; border-bottom:1px solid #eee;'>Tam IBAN</td>");
        htmlResult.append("<td style='padding:8px; border-bottom:1px solid #eee; font-family:Consolas;'><b>");
        htmlResult.append(ui->lineEdit_iban_input->text().toUpper());
        htmlResult.append("</b></td></tr>");

        htmlResult.append("<tr><td style='padding:8px; border-bottom:1px solid #eee;'>Ülke</td><td style='padding:8px; border-bottom:1px solid #eee;'>");
        htmlResult.append(result.country);
        htmlResult.append(" <span style='background:#A23B72; color:white; padding:2px 6px; border-radius:3px; font-size:12px;'>");
        htmlResult.append(result.countryCode);
        htmlResult.append("</span></td></tr>");

        htmlResult.append("<tr><td style='padding:8px; border-bottom:1px solid #eee;'>Standart Uzunluk</td><td style='padding:8px; border-bottom:1px solid #eee;'>");
        htmlResult.append(QString::number(result.standardLength));
        htmlResult.append(" karakter</td></tr>");

        htmlResult.append("<tr><td style='padding:8px; border-bottom:1px solid #eee;'>SEPA Desteği</td><td style='padding:8px; border-bottom:1px solid #eee;'>");
        htmlResult.append(result.sepaSupport ? "✅ Mevcut" : "❌ Mevcut Değil");
        htmlResult.append("</td></tr>");

        htmlResult.append("<tr><td style='padding:8px; border-bottom:1px solid #eee;'>Hesap Kontrolü</td><td style='padding:8px; border-bottom:1px solid #eee;'>");
        htmlResult.append(result.accountCheck);
        htmlResult.append("</td></tr>");

        htmlResult.append("<tr><td style='padding:8px; border-bottom:1px solid #eee;'>Şube Kontrolü</td><td style='padding:8px; border-bottom:1px solid #eee;'>");
        htmlResult.append(result.branchCheck);
        htmlResult.append("</td></tr>");

        // Banka Bilgileri
        htmlResult.append("<tr><td colspan='2' bgcolor='#F8F9FA' style='padding:10px; font-weight:bold;'>🏦 Banka Bilgileri</td></tr>");

        htmlResult.append("<tr><td style='padding:8px; border-bottom:1px solid #eee;'>Banka Adı</td><td style='padding:8px; border-bottom:1px solid #eee;'><b>");
        htmlResult.append(result.bankName);
        htmlResult.append("</b></td></tr>");

        htmlResult.append("<tr><td style='padding:8px; border-bottom:1px solid #eee;'>Banka Kodu</td><td style='padding:8px; border-bottom:1px solid #eee; font-family:Consolas;'>");
        htmlResult.append(result.bankCode);
        htmlResult.append("</td></tr>");

        htmlResult.append("<tr><td style='padding:8px; border-bottom:1px solid #eee;'>Global Kontrol Kodu</td><td style='padding:8px; border-bottom:1px solid #eee; font-family:Consolas;'>");
        htmlResult.append(result.controlNumber);
        htmlResult.append("</td></tr>");

        htmlResult.append("<tr><td style='padding:8px; border-bottom:1px solid #eee;'>Rezerv Numarası</td><td style='padding:8px; border-bottom:1px solid #eee; font-family:Consolas;'>");
        htmlResult.append(result.reserveCode);
        htmlResult.append("</td></tr>");

        // Hesap Detayları
        htmlResult.append("<tr><td colspan='2' bgcolor='#F8F9FA' style='padding:10px; font-weight:bold;'>💳 Hesap Detayları</td></tr>");

        htmlResult.append("<tr><td style='padding:8px; border-bottom:1px solid #eee;'>Hesap Numarası</td><td style='padding:8px; border-bottom:1px solid #eee; font-family:Consolas;'>");
        htmlResult.append(result.accountNumber);
        htmlResult.append("</td></tr>");

        htmlResult.append("<tr><td style='padding:8px; border-bottom:1px solid #eee;'>Şube Kodu</td><td style='padding:8px; border-bottom:1px solid #eee; font-family:Consolas;'>");
        htmlResult.append(result.branchCode);
        htmlResult.append("</td></tr>");

        htmlResult.append("<tr><td style='padding:8px; border-bottom:1px solid #eee;'>Müşteri Numarası</td><td style='padding:8px; border-bottom:1px solid #eee; font-family:Consolas;'>");
        htmlResult.append(result.customerNumber);
        htmlResult.append("</td></tr>");

        htmlResult.append("<tr><td style='padding:8px; border-bottom:1px solid #eee;'>Hesap Ek Kodu</td><td style='padding:8px; border-bottom:1px solid #eee; font-family:Consolas;'>");
        htmlResult.append(result.accountSuffixCode);
        htmlResult.append("</td></tr>");

        // Coğrafi Bilgiler
        if(result.webDataAvailable) {
            htmlResult.append("<tr><td colspan='2' bgcolor='#F8F9FA' style='padding:10px; font-weight:bold;'>🌍 Coğrafi Bilgiler</td></tr>");

            htmlResult.append("<tr><td style='padding:8px; border-bottom:1px solid #eee;'>İl</td><td style='padding:8px; border-bottom:1px solid #eee;'>");
            htmlResult.append(result.city);
            htmlResult.append("</td></tr>");

            htmlResult.append("<tr><td style='padding:8px; border-bottom:1px solid #eee;'>İlçe</td><td style='padding:8px; border-bottom:1px solid #eee;'>");
            htmlResult.append(result.district);
            htmlResult.append("</td></tr>");

            htmlResult.append("<tr><td colspan='2' style='padding:8px; text-align:center; color:#666; font-size:12px;'>📍 Konum verisi iban.gen.tr servisinden alınmıştır</td></tr>");
        } else {
            htmlResult.append("<tr><td colspan='2' style='padding:12px; background:#FFF3CD; text-align:center; color:#856404;'>🌐 Coğrafi veri alınamadı - İnternet bağlantınızı kontrol edin</td></tr>");
        }

        // Footer
        htmlResult.append("<tr><td colspan='2' bgcolor='#18A558' style='color:white; padding:12px; text-align:center; font-weight:bold;'>✅ IBAN Başarıyla Doğrulandı ve Analiz Edildi</td></tr>");

        htmlResult.append("<tr><td colspan='2' style='padding:8px; text-align:center; color:#666; font-size:12px;'>Analiz Tamamlanma Zamanı: ");
        htmlResult.append(QDateTime::currentDateTime().toString("dd.MM.yyyy HH:mm:ss"));
        htmlResult.append(" • Developed by Mehmet Yüksel Şekeroğlu</td></tr>");

        htmlResult.append("</table>");

    } else {
        // Hata durumu
        htmlResult.append("<table width='100%' cellpadding='0' cellspacing='0' border='0'>");
        htmlResult.append("<tr><td bgcolor='#E74C3C' style='color:white; padding:15px; text-align:center; font-size:18px; font-weight:bold;'>❌ Geçersiz IBAN</td></tr>");
        htmlResult.append("<tr><td style='padding:20px; text-align:center;'>");
        htmlResult.append("<p style='margin:10px 0;'>");
        htmlResult.append(result.errorMessage);
        htmlResult.append("</p>");
        htmlResult.append("<div style='background:#F8F9FA; padding:10px; margin:15px 0; display:inline-block;'>");
        htmlResult.append("<strong>Örnek Format:</strong><br>");
        htmlResult.append("<code style='font-family:Consolas;'>TR33 0006 1005 1978 6457 8413 26</code>");
        htmlResult.append("</div>");
        htmlResult.append("</td></tr>");
        htmlResult.append("</table>");
    }

    htmlResult.append("</div>");
    ui->textBrowser_output->setHtml(htmlResult);
}
