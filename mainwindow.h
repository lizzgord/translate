#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPlainTextEdit>
#include <QLabel>

class TranslatePopup;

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
    ~MainWindow() override;

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;

private slots:
    void onTextChanged();

private:
    Ui::MainWindow *ui;
    QPlainTextEdit *textEdit;
    QLabel *resultLabel;
    TranslatePopup *popup;

    QString currentWord() const;
    void translateFullText();
};
#endif // MAINWINDOW_H
