#ifndef CHATWINDOW_H
#define CHATWINDOW_H

#include <QWidget>
#include <QCloseEvent>

QT_BEGIN_NAMESPACE
namespace Ui {
class ChatWindow;
}
QT_END_NAMESPACE

class ChatWindow : public QWidget
{
    Q_OBJECT

public:
    explicit ChatWindow(QWidget *parent = nullptr);
    ~ChatWindow();

signals:
    void messageReceived(const QString &message);
    void chatClosed();
    void userTyping(const QString &username);

public slots:
    void sendMessage();
    void onTextChanged();
    void receiveMessage(const QString &message);

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    Ui::ChatWindow *ui;
    QString currentUser;
};

#endif // CHATWINDOW_H
