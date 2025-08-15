#include "chatwindow.h"
#include "./ui_chatwindow.h"
#include <QDateTime>

ChatWindow::ChatWindow(QWidget *parent)
    : QWidget{parent}
    , ui(new Ui::ChatWindow)
    , currentUser("Chat User")
{
    ui->setupUi(this);
    
    connect(ui->sendButton, &QPushButton::clicked, this, &ChatWindow::sendMessage);
    connect(ui->messageInput, &QLineEdit::returnPressed, this, &ChatWindow::sendMessage);
    connect(ui->messageInput, &QLineEdit::textChanged, this, &ChatWindow::onTextChanged);
    
    ui->messageInput->setFocus();
}

ChatWindow::~ChatWindow()
{
    delete ui;
}

void ChatWindow::sendMessage()
{
    QString message = ui->messageInput->text().trimmed();
    if (message.isEmpty()) {
        return;
    }
    
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    QString formattedMessage = QString("[%1] %2: %3").arg(timestamp, currentUser, message);
    
    ui->chatDisplay->append(formattedMessage);
    ui->messageInput->clear();
    ui->statusLabel->setText("Message sent");
    
    emit messageReceived(formattedMessage);
}

void ChatWindow::onTextChanged()
{
    if (!ui->messageInput->text().isEmpty()) {
        ui->statusLabel->setText("Typing...");
        emit userTyping(currentUser);
    } else {
        ui->statusLabel->setText("Ready");
    }
}

void ChatWindow::receiveMessage(const QString &message)
{
    ui->chatDisplay->append(message);
}

void ChatWindow::closeEvent(QCloseEvent *event)
{
    emit chatClosed();
    QWidget::closeEvent(event);
}
