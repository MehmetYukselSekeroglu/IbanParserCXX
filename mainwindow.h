#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "IBANAnalyzer.h"  // ← tam tanımı ekle

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_pushButton_parse_clicked();
    void on_pushButton_clear_clicked();
    void on_lineEdit_iban_input_returnPressed();

private:
    Ui::MainWindow *ui;
    IBANAnalyzer *analyzer;

    void displayResults(const IBANAnalyzer::IBANData &result);
    void showStatusMessage(const QString &message, bool isError = false);
};

#endif // MAINWINDOW_H
