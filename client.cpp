#include <QApplication>
#include <QMainWindow>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTextEdit>
#include <QPushButton>
#include <QLineEdit>
#include <QSpinBox>
#include <QLabel>
#include <QTcpSocket>
#include <QDateTime>
#include <QHostAddress>

class ClientWindow : public QMainWindow {
    Q_OBJECT
public:
    ClientWindow(QWidget *parent = nullptr) : QMainWindow(parent) {
        setWindowTitle("TCP Client");
        resize(500, 400);

        auto *central = new QWidget(this);
        setCentralWidget(central);
        auto *layout = new QVBoxLayout(central);

        auto *connLayout = new QHBoxLayout();
        connLayout->addWidget(new QLabel("Host:"));
        hostInput = new QLineEdit("127.0.0.1");
        connLayout->addWidget(hostInput);
        connLayout->addWidget(new QLabel("Port:"));
        portInput = new QSpinBox();
        portInput->setRange(1024, 65535);
        portInput->setValue(8888);
        connLayout->addWidget(portInput);
        connectBtn = new QPushButton("Connect");
        connLayout->addWidget(connectBtn);
        layout->addLayout(connLayout);

        auto *msgLayout = new QHBoxLayout();
        msgInput = new QLineEdit();
        msgInput->setPlaceholderText("Enter message to send...");
        msgLayout->addWidget(msgInput);
        sendBtn = new QPushButton("Send");
        sendBtn->setEnabled(false);
        msgLayout->addWidget(sendBtn);
        layout->addLayout(msgLayout);

        logArea = new QTextEdit();
        logArea->setReadOnly(true);
        layout->addWidget(logArea);

        socket = new QTcpSocket(this);

        connect(connectBtn, &QPushButton::clicked, this, &ClientWindow::toggleConnection);
        connect(sendBtn, &QPushButton::clicked, this, &ClientWindow::sendMessage);
        connect(msgInput, &QLineEdit::returnPressed, this, &ClientWindow::sendMessage);

        connect(socket, &QTcpSocket::connected, this, [this]() {
            connectBtn->setText("Disconnect");
            sendBtn->setEnabled(true);
            msgInput->setEnabled(true);
            log("Connected to server.");
        });

        connect(socket, &QTcpSocket::disconnected, this, [this]() {
            connectBtn->setText("Connect");
            sendBtn->setEnabled(false);
            msgInput->setEnabled(false);
            log("Disconnected from server.");
        });

        connect(socket, &QTcpSocket::readyRead, this, [this]() {
            QByteArray data = socket->readAll();
            log(QString("Server reply: %1").arg(QString::fromUtf8(data)));
        });

        connect(socket, &QTcpSocket::errorOccurred, this, [this](QAbstractSocket::SocketError) {
            log(QString("Error: %1").arg(socket->errorString()));
        });
    }

private slots:
    void toggleConnection() {
        if (socket->state() == QAbstractSocket::ConnectedState) {
            socket->disconnectFromHost();
        } else {
            QHostAddress addr(hostInput->text().trimmed());
            if (addr.isNull())
                socket->connectToHost(hostInput->text(), portInput->value());
            else
                socket->connectToHost(addr, portInput->value());
            log(QString("Connecting to %1:%2...")
                .arg(hostInput->text())
                .arg(portInput->value()));
        }
    }

    void sendMessage() {
        QString text = msgInput->text().trimmed();
        if (text.isEmpty()) return;
        socket->write(text.toUtf8());
        log(QString("Sent: %1").arg(text));
        msgInput->clear();
    }

    void log(const QString &msg) {
        QString timestamp = QDateTime::currentDateTime().toString("[hh:mm:ss.zzz]");
        logArea->append(timestamp + " " + msg);
    }

private:
    QTcpSocket *socket;
    QLineEdit *hostInput;
    QSpinBox *portInput;
    QPushButton *connectBtn;
    QLineEdit *msgInput;
    QPushButton *sendBtn;
    QTextEdit *logArea;
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    ClientWindow w;
    w.show();
    return app.exec();
}

#include "client.moc"
