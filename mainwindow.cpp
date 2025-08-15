#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QDateTime>
#include "chatwindow.h"
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , chatWindow(nullptr)
{
    ui->setupUi(this);
    setupConnections();
    
    ui->statusbar->showMessage("Ready to start chatting...");
}

MainWindow::~MainWindow()
{
    if (chatWindow) {
        delete chatWindow;
    }
    delete ui;
}

void MainWindow::setupConnections()
{
    connect(ui->openChatButton, &QPushButton::clicked, this, &MainWindow::openChatWindow);
    connect(ui->mainSendButton, &QPushButton::clicked, this, &MainWindow::sendMessage);
    connect(ui->mainMessageInput, &QLineEdit::returnPressed, this, &MainWindow::sendMessage);
    connect(ui->mainMessageInput, &QLineEdit::textChanged, this, &MainWindow::onMainWindowTextChanged);
}

void MainWindow::openChatWindow()
{
    if (!chatWindow) {
        chatWindow = new ChatWindow(nullptr);
        
        connect(chatWindow, &ChatWindow::messageReceived, this, &MainWindow::onMessageReceived);
        connect(chatWindow, &ChatWindow::chatClosed, this, &MainWindow::onChatClosed);
        connect(chatWindow, &ChatWindow::userTyping, this, &MainWindow::onUserTyping);
        connect(this, &MainWindow::messageSent, chatWindow, &ChatWindow::receiveMessage);
        
        QRect mainGeometry = this->geometry();
        chatWindow->move(mainGeometry.x() + mainGeometry.width() + 10, mainGeometry.y());
    }
    
    chatWindow->show();
    chatWindow->raise();
    chatWindow->activateWindow();
    
    showStatusMessage("Chat window opened");
}

void MainWindow::onMessageReceived(const QString &message)
{
    ui->logDisplay->append(message);
    showStatusMessage("Message received from Chat User");
}

void MainWindow::onChatClosed()
{
    showStatusMessage("Chat window closed");
    ui->logDisplay->append("INFO: Chat window was closed");
    
    if (chatWindow) {
        chatWindow->deleteLater();
        chatWindow = nullptr;
    }
}

void MainWindow::onUserTyping(const QString &username)
{
    showStatusMessage(QString("%1 is typing...").arg(username));
}

void MainWindow::sendMessage()
{
    QString message = ui->mainMessageInput->text().trimmed();
    if (message.isEmpty()) {
        return;
    }
    
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    QString formattedMessage = QString("[%1] Main User: %2").arg(timestamp, message);
    
    ui->logDisplay->append(formattedMessage);
    ui->mainMessageInput->clear();
    ui->mainStatusLabel->setText("Message sent");
    
    emit messageSent(formattedMessage);
    showStatusMessage("Message sent to Chat User");
}

void MainWindow::onMainWindowTextChanged()
{
    if (!ui->mainMessageInput->text().isEmpty()) {
        ui->mainStatusLabel->setText("Main User typing...");
    } else {
        ui->mainStatusLabel->setText("Ready to chat");
    }
}

void MainWindow::showStatusMessage(const QString &message)
{
    ui->statusbar->showMessage(message, 3000);
}
