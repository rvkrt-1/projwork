#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QLabel>
#include <QDateTime>
#include <QFileDialog>
#include <QPixMap>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void sendMessage();
    void onReturnPressed();
    void sendImage();

private:
    void setupUI();
    void addMessage(const QString &text, bool isOwn);

    QWidget     *centralWidget;
    QVBoxLayout *mainLayout;
    QTextEdit   *chatDisplay;
    QLineEdit   *messageInput;
    QPushButton *sendButton;
    QPushButton *attachButton;
};

#endif // MAINWINDOW_H
