#include "singleinstanceguard.h"

#include <QDir>
#include <QLocalSocket>
#include <QStandardPaths>
#include <QThread>

namespace app {
namespace {

constexpr int kNotifyAttempts = 10;
constexpr int kConnectTimeoutMs = 100;

QString instanceLockPath() {
  const QString dir =
      QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
  QDir().mkpath(dir);
  return QDir(dir).filePath(QStringLiteral("instance.lock"));
}

QString instanceServerName() {
  QString user = qEnvironmentVariable("USER");
  if (user.isEmpty()) {
    user = qEnvironmentVariable("USERNAME");
  }
  user.replace(QLatin1Char('\\'), QLatin1Char('_'));
  user.replace(QLatin1Char('/'), QLatin1Char('_'));
  return QStringLiteral("uu-single-instance-") + user;
}

}  // namespace

SingleInstanceGuard::SingleInstanceGuard(QObject* parent)
    : QObject(parent),
      m_lockFile(instanceLockPath()),
      m_serverName(instanceServerName()) {}

bool SingleInstanceGuard::acquire() {
  if (!m_lockFile.tryLock()) {
    notifyExistingInstance();
    return false;
  }

  connect(&m_server, &QLocalServer::newConnection, this,
          &SingleInstanceGuard::onNewConnection);
  QLocalServer::removeServer(m_serverName);
  if (!m_server.listen(m_serverName)) {
    qWarning() << "Failed to listen for single-instance activation:"
               << m_server.errorString();
  }
  return true;
}

bool SingleInstanceGuard::notifyExistingInstance() const {
  for (int attempt = 0; attempt < kNotifyAttempts; ++attempt) {
    QLocalSocket socket;
    socket.connectToServer(m_serverName);
    if (socket.waitForConnected(kConnectTimeoutMs)) {
      socket.write("activate");
      socket.waitForBytesWritten();
      socket.disconnectFromServer();
      return true;
    }
    QThread::msleep(50);
  }
  return false;
}

void SingleInstanceGuard::onNewConnection() {
  while (QLocalSocket* socket = m_server.nextPendingConnection()) {
    connect(socket, &QLocalSocket::readyRead, this, [this, socket]() {
      if (socket->readAll().trimmed() == "activate") {
        emit activationRequested();
      }
    });
    connect(socket, &QLocalSocket::disconnected, socket,
            &QObject::deleteLater);
  }
}

}  // namespace app
