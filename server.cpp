#include <QApplication>
#include <QMainWindow>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTextEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QLabel>
#include <QTcpServer>
#include <QTcpSocket>
#include <QDateTime>

class ServerWindow : public QMainWindow {
    Q_OBJECT
public:
    ServerWindow(QWidget *parent = nullptr) : QMainWindow(parent) {
        setWindowTitle("TCP Server");
        resize(500, 400);

        auto *central = new QWidget(this);
        setCentralWidget(central);
        auto *layout = new QVBoxLayout(central);

        auto *topLayout = new QHBoxLayout();
        topLayout->addWidget(new QLabel("Port:"));
        portInput = new QSpinBox();
        portInput->setRange(1024, 65535);
        portInput->setValue(8888);
        topLayout->addWidget(portInput);
        toggleBtn = new QPushButton("Start Listening");
        topLayout->addWidget(toggleBtn);
        topLayout->addStretch();
        layout->addLayout(topLayout);

        logArea = new QTextEdit();
        logArea->setReadOnly(true);
        layout->addWidget(logArea);

        server = new QTcpServer(this);
        connect(toggleBtn, &QPushButton::clicked, this, &ServerWindow::toggleServer);
        connect(server, &QTcpServer::newConnection, this, &ServerWindow::onNewConnection);
    }

private slots:
    void toggleServer() {
        if (server->isListening()) {
            server->close();
            toggleBtn->setText("Start Listening");
            log("Server stopped.");
        } else {
            if (server->listen(QHostAddress::Any, portInput->value())) {
                toggleBtn->setText("Stop Listening");
                log(QString("Server started on port %1").arg(portInput->value()));
            } else {
                log(QString("Failed to start server: %1").arg(server->errorString()));
            }
        }
    }

    void onNewConnection() {
        while (server->hasPendingConnections()) {
            QTcpSocket *socket = server->nextPendingConnection();
            log(QString("New client connected: %1:%2")
                .arg(socket->peerAddress().toString())
                .arg(socket->peerPort()));

            connect(socket, &QTcpSocket::readyRead, this, [this, socket]() {
                QByteArray data = socket->readAll();
                QString msg = QString::fromUtf8(data);
                log(QString("Received from %1:%2: %3")
                    .arg(socket->peerAddress().toString())
                    .arg(socket->peerPort())
                    .arg(msg));

                QString reply = QString("Server ACK: \"%1\" (received at %2)")
                    .arg(msg)
                    .arg(QDateTime::currentDateTime().toString("hh:mm:ss.zzz"));
                socket->write(reply.toUtf8());
            });

            connect(socket, &QTcpSocket::disconnected, this, [this, socket]() {
                log(QString("Client disconnected: %1:%2")
                    .arg(socket->peerAddress().toString())
                    .arg(socket->peerPort()));
                socket->deleteLater();
            });
        }
    }

    void log(const QString &msg) {
        QString timestamp = QDateTime::currentDateTime().toString("[hh:mm:ss.zzz]");
        logArea->append(timestamp + " " + msg);
    }

private:
    QTcpServer *server;
    QSpinBox *portInput;
    QPushButton *toggleBtn;
    QTextEdit *logArea;
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    ServerWindow w;
    w.show();
    return app.exec();
}

#include "server.moc"
