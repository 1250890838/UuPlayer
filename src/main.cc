#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QWindow>
#include <QtQml/qqml.h>

#include <QWKQuick/qwkquickglobal.h>

#include "app/appcontext.h"
#include "app/singleinstanceguard.h"
#include "ui/imageprovider.h"
#include "ui/imagestore.h"
#include "ui/thememanager.h"

void qml_register_types_app();

namespace {

void activateMainWindow(QQmlApplicationEngine& engine) {
  if (engine.rootObjects().isEmpty()) {
    return;
  }
  auto* window = qobject_cast<QWindow*>(engine.rootObjects().constFirst());
  if (!window) {
    return;
  }
  if (window->windowStates().testFlag(Qt::WindowMinimized)) {
    window->setWindowStates(window->windowStates() & ~Qt::WindowMinimized);
  }
  window->show();
  window->raise();
  window->requestActivate();
}

}  // namespace

int main(int argc, char* argv[]) {
  QGuiApplication application(argc, argv);

  app::SingleInstanceGuard singleInstance;
  if (!singleInstance.acquire()) {
    return 0;
  }

  app::AppContext context;
  qml_register_types_app();

  QQmlApplicationEngine engine;
  QWK::registerTypes(&engine);

  auto* imageStore = new ui::ImageStore(context.api(), &engine);
  auto* themeManager = new ui::ThemeManager(imageStore, &engine);
  engine.rootContext()->setContextProperty(QStringLiteral("ThemeManager"),
                                           themeManager);
  engine.addImageProvider(QStringLiteral("net"),
                          new ui::ImageProvider(imageStore));

  qmlRegisterSingletonInstance("app", 1, 0, "PlaybackViewModel",
                               context.playbackViewModel());
  qmlRegisterSingletonInstance("app", 1, 0, "LyricsViewController",
                               context.lyrics());
  qmlRegisterSingletonInstance("app", 1, 0, "LoginController",
                               context.login());

  QObject::connect(
      &engine, &QQmlApplicationEngine::objectCreationFailed, &application,
      []() { QCoreApplication::exit(-1); }, Qt::QueuedConnection);

  bool activationPending = false;
  QObject::connect(
      &singleInstance, &app::SingleInstanceGuard::activationRequested,
      &application, [&engine, &activationPending]() {
        if (engine.rootObjects().isEmpty()) {
          activationPending = true;
        } else {
          activateMainWindow(engine);
        }
      });

  engine.loadFromModule("app", "Main");

  if (activationPending) {
    activateMainWindow(engine);
  }

  return application.exec();
}
