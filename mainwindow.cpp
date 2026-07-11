#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "translatepopup.h"
#include "dictionary.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTextCursor>
#include <QKeyEvent>
#include <QRegularExpression>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowTitle("Англо-русский переводчик");
    resize(800, 500);

    textEdit = new QPlainTextEdit(this);
    textEdit->setPlaceholderText("Введите английский текст и нажмите Enter...");
    textEdit->setStyleSheet(
        "QPlainTextEdit {"
        "  font-size: 16px;"
        "  padding: 10px;"
        "  border: 2px solid #ccc;"
        "  border-radius: 6px;"
        "  background: #FAFAFA;"
        "}"
    );

    resultLabel = new QLabel(this);
    resultLabel->setWordWrap(true);
    resultLabel->setStyleSheet(
        "QLabel {"
        "  font-size: 18px;"
        "  padding: 15px;"
        "  border: 2px solid #4CAF50;"
        "  border-radius: 8px;"
        "  background: #E8F5E9;"
        "  color: #2E7D32;"
        "  font-weight: bold;"
        "}"
    );
    resultLabel->hide();

    auto *layout = new QVBoxLayout;
    layout->setContentsMargins(20, 20, 20, 20);
    layout->addWidget(textEdit);
    layout->addWidget(resultLabel);

    if (auto *central = ui->centralwidget) {
        central->setLayout(layout);
    }

    popup = new TranslatePopup(this);

    textEdit->installEventFilter(this);

    connect(textEdit, &QPlainTextEdit::textChanged, this, &MainWindow::onTextChanged);
}

MainWindow::~MainWindow()
{
    delete ui;
}

QString MainWindow::currentWord() const
{
    QTextCursor cursor = textEdit->textCursor();
    cursor.movePosition(QTextCursor::StartOfWord, QTextCursor::MoveAnchor);
    cursor.movePosition(QTextCursor::EndOfWord, QTextCursor::KeepAnchor);
    return cursor.selectedText().trimmed();
}

void MainWindow::onTextChanged()
{
    QString word = currentWord();

    if (word.length() > 3) {
        auto translations = Dictionary::translate(word.toStdString());

        if (!translations.empty()) {
            QStringList items;
            for (const auto &t : translations)
                items << QString::fromStdString(t);

            popup->setTranslationText(items.join(", "));

            QRect cr = textEdit->cursorRect();
            QPoint globalPos = textEdit->viewport()->mapToGlobal(cr.topLeft());
            globalPos.setX(globalPos.x() + cr.width() / 2);

            popup->showAt(globalPos);
            return;
        }
    }

    popup->hide();
}

bool MainWindow::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == textEdit && event->type() == QEvent::KeyPress) {
        auto *keyEvent = static_cast<QKeyEvent *>(event);
        if (keyEvent->key() == Qt::Key_Return || keyEvent->key() == Qt::Key_Enter) {
            translateFullText();
        }
    }
    return QMainWindow::eventFilter(obj, event);
}

void MainWindow::translateFullText()
{
    QString text = textEdit->toPlainText().trimmed();
    if (text.isEmpty()) {
        resultLabel->hide();
        return;
    }

    QStringList words = text.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
    QStringList translation;

    static const QStringList articles = {"a", "an", "the"};

    for (const QString &word : words) {
        QString clean = word.toLower();
        if (articles.contains(clean))
            continue;

        auto dictResult = Dictionary::translate(clean.toStdString());
        if (!dictResult.empty()) {
            translation << QString::fromStdString(dictResult[0]);
        } else {
            translation << word;
        }
    }

    resultLabel->setText(translation.join(" "));
    resultLabel->show();
}
