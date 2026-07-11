#include "translatepopup.h"
#include <QScreen>
#include <QGuiApplication>

TranslatePopup::TranslatePopup(QWidget *parent)
    : QFrame(parent)
{
    setWindowFlags(Qt::Tool | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_ShowWithoutActivating);
    setAttribute(Qt::WA_TranslucentBackground);

    setStyleSheet(
        "TranslatePopup {"
        "  background-color: #FFFDE7;"
        "  border: 2px solid #F9A825;"
        "  border-radius: 8px;"
        "  padding: 4px;"
        "}"
    );

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(8, 4, 8, 4);

    label = new QLabel(this);
    label->setWordWrap(true);
    label->setStyleSheet(
        "QLabel {"
        "  color: #333;"
        "  font-size: 14px;"
        "  font-weight: bold;"
        "  background: transparent;"
        "}"
    );
    layout->addWidget(label);

    hide();
}

void TranslatePopup::setTranslationText(const QString &text)
{
    label->setText(text);
    adjustSize();
}

void TranslatePopup::showAt(const QPoint &globalPos)
{
    QScreen *screen = QGuiApplication::primaryScreen();
    if (!screen) return;

    QRect screenGeom = screen->availableGeometry();

    int x = globalPos.x();
    int y = globalPos.y() - height() - 8;

    if (x + width() > screenGeom.right())
        x = screenGeom.right() - width();
    if (x < screenGeom.left())
        x = screenGeom.left();
    if (y < screenGeom.top())
        y = globalPos.y() + 8;

    move(x, y);
    show();
    raise();
}
