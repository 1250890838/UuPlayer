#pragma once

#include <QObject>
#include <QString>
#include <QUrlQuery>

#include "entities/types.h"

namespace core {

class ApiClient;

class AuthRepository : public QObject {
  Q_OBJECT
  using ErrorCode = error_code::ErrorCode;

 public:
  explicit AuthRepository(ApiClient* api, QObject* parent = nullptr);

  void loginInByPhone(const QString& phone, const QString& password,
                      const QString& md5Password, const QString& countrycode,
                      const QString& captcha);
  void requestCaptcha(const QString& phone);
  void verifyCaptcha(const QString& phone, const QString& captcha);

  void loginInByEmail(const QString& email, const QString& password,
                      const QString& md5Password);

  void requestQrKey();
  void requestQrImage(const QString& key);
  void checkScan(const QString& key);

  void logout();

 signals:
  void captchaSent(ErrorCode code, const QString& message);
  void captchaVerified(ErrorCode code, const QString& message);
  void loginReady(ErrorCode code, int apiCode, const QString& cookie,
                  const QString& message);
  void logoutReady(ErrorCode code, int apiCode, const QString& message);

  void qrKeyReady(ErrorCode code, const QString& key);
  void qrImageReady(ErrorCode code, const QString& base64Image);
  void scanChecked(ErrorCode code, int apiCode, const QString& cookie);

 private:
  void requestLogin(const QString& endpoint, const QUrlQuery& query);

  ApiClient* m_api = nullptr;
};

}  // namespace core
