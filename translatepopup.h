#ifndef TRANSLATEPOPUP_H
#define TRANSLATEPOPUP_H

#include <QFrame>
#include <QLabel>
#include <QVBoxLayout>

class TranslatePopup : public QFrame
{
    Q_OBJECT
public:
    explicit TranslatePopup(QWidget *parent = nullptr);
    void setTranslationText(const QString &text);
    void showAt(const QPoint &globalPos);

private:
    QLabel *label;
};

#endif // TRANSLATEPOPUP_H
