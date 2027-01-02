#pragma once

#include <QLockFile>
#include <QLocalServer>
#include <QObject>

namespace app {

class SingleInstanceGuard : public QObject {
  Q_OBJECT
 public:
  explicit SingleInstanceGuard(QObject* parent = nullptr);

  bool acquire();

 signals:
  void activationRequested();

 private slots:
  void onNewConnection();

 private:
  bool notifyExistingInstance() const;

  QLockFile m_lockFile;
  QLocalServer m_server;
  QString m_serverName;
};

}  // namespace app
