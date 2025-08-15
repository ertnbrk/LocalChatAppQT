#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "chatwindow.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

signals:
    void messageSent(const QString &message);

public slots:
    void onMessageReceived(const QString &message);
    void onChatClosed();
    void onUserTyping(const QString &username);
    void openChatWindow();
    void showStatusMessage(const QString &message);
    void sendMessage();
    void onMainWindowTextChanged();

private:
    Ui::MainWindow *ui;
    ChatWindow *chatWindow;
    void setupConnections();
};
#endif // MAINWINDOW_H
