#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    setWindowTitle("AI Chat");
    setMinimumSize(500, 600);

    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(10, 10, 10, 10);
    mainLayout->setSpacing(8);

    // --- Область отображения чата ---
    chatDisplay = new QTextEdit(this);
    chatDisplay->setReadOnly(true);
    chatDisplay->setStyleSheet(
        "QTextEdit {"
        "  background-color: #2d2d2d;"
        "  border: 1px solid #555555;"
        "  border-radius: 8px;"
        "  padding: 8px;"
        "  font-size: 14px;"
        "}"
    );
    mainLayout->addWidget(chatDisplay);

    // --- Панель ввода ---
    QHBoxLayout *inputLayout = new QHBoxLayout();
    inputLayout->setSpacing(8);

    messageInput = new QLineEdit(this);
    messageInput->setPlaceholderText("Введите сообщение...");
    messageInput->setStyleSheet(
        "QLineEdit {"
        "  border: 1px solid #cdd5e0;"
        "  border-radius: 20px;"
        "  padding: 8px 16px;"
        "  font-size: 14px;"
        "  background-color: #2d2d2d;"
        "}"
        "QLineEdit:focus {"
        "  border: 1px solid #4a90e2;"
        "}"
    );

    sendButton = new QPushButton("Отправить", this);
    sendButton->setFixedHeight(40);
    sendButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #4a90e2;"
        "  color: white;"
        "  border: none;"
        "  border-radius: 20px;"
        "  padding: 8px 20px;"
        "  font-size: 14px;"
        "  font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "  background-color: #357abd;"
        "}"
        "QPushButton:pressed {"
        "  background-color: #2a6099;"
        "}"
    );

    attachButton = new QPushButton("📂", this);
    attachButton->setFixedSize(40, 40);
    attachButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #4a90e2;"
        "  border: none;"
        "  border-radius: 20px;"
        "  font-size: 20px;"
        "}"
        "  QPushButton:hover {"
        "  background-color: #c0c0c0;"
        "}"
        );
    inputLayout->addWidget(attachButton);  // перед sendButton

    inputLayout->addWidget(messageInput);
    inputLayout->addWidget(sendButton);
    mainLayout->addLayout(inputLayout);

    // --- Соединения сигналов ---
    connect(sendButton, &QPushButton::clicked, this, &MainWindow::sendMessage);
    connect(messageInput, &QLineEdit::returnPressed, this, &MainWindow::onReturnPressed);
    connect(attachButton, &QPushButton::clicked, this, &MainWindow::sendImage);
}

void MainWindow::sendMessage()
{
    QString text = messageInput->text().trimmed();
    if (text.isEmpty())
        return;

    addMessage(text, true);
    messageInput->clear();
    messageInput->setFocus();
}

void MainWindow::onReturnPressed()
{
    sendMessage();
}

void MainWindow::addMessage(const QString &text, bool isOwn)
{
    QString time = QDateTime::currentDateTime().toString("hh:mm");
    QString name = isOwn ? "Вы" : "Собеседник";

    QString color     = isOwn ? "#2d2d2d" : "#2d2d2d";
    QString align     = isOwn ? "right"   : "left";
    QString nameColor = isOwn ? "#00ced1" : "#555555";

    QString html = QString(
        "<div style='text-align:%1; margin: 4px 0;'>"
        "  <span style='font-size:11px; color:%2;'>%3 &nbsp; %4</span><br>"
        "  <span style='"
        "    display:inline-block;"
        "    background-color:%5;"
        "    border-radius:12px;"
        "    padding:6px 12px;"
        "    max-width:70%;"
        "    font-size:18px;"
        "    color:#ffffff;"
        "  '>%6</span>"
        "</div>"
    ).arg(align, nameColor, name, time, color, text.toHtmlEscaped());

    chatDisplay->append(html);

    // Прокрутить вниз
    QScrollBar *scrollBar = chatDisplay->verticalScrollBar();
 //   scrollBar->setValue(scrollBar->maximum());
}

void MainWindow::sendImage()
{
    QString filePath = QFileDialog::getOpenFileName(
        this,
        "Выберите изображение",
        "",
        "Images (*.png *.jpg *.jpeg *.bmp *.gif)"
        );

    if (filePath.isEmpty())
        return;

    QString time = QDateTime::currentDateTime().toString("hh:mm");

    QString html = QString(
                       "<div style='text-align:right; margin: 4px 0;'>"
                       "  <span style='font-size:11px; color:#2a6099;'>Вы &nbsp; %1</span>"
                       "  <img src='%2' width='200' style='border-radius:8px;'/>"
                       "</div>"
                       ).arg(time, filePath);

    chatDisplay->append(html);

    QScrollBar *scrollBar = chatDisplay->verticalScrollBar();
//    scrollBar->setValue(scrollBar->maximum());
}
