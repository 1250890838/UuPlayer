#include "authrepository.h"

#include <QDateTime>
#include <QJsonDocument>
#include <QJsonObject>

#include "apiclient.h"
#include "apiendpoints.h"

namespace core {
namespace {

QString timestamp() {
  return QString::number(QDateTime::currentMSecsSinceEpoch());
}

struct AuthResponse {
  error_code::ErrorCode error = error_code::NoError;
  int apiCode = 0;
  QString message;
  QString cookie;
};

AuthResponse parseResponse(error_code::ErrorCode code,
                           const QByteArray& body) {
  AuthResponse response;
  response.error = code;

  const QJsonDocument document = QJsonDocument::fromJson(body);
  if (!document.isObject()) {
    if (response.error == error_code::NoError) {
      response.error = error_code::JsonContentError;
    }
    return response;
  }

  const QJsonObject object = document.object();
  response.apiCode = object.value(QStringLiteral("code")).toInt();
  response.message = object.value(QStringLiteral("message")).toString();
  if (response.message.isEmpty()) {
    response.message = object.value(QStringLiteral("msg")).toString();
  }
  response.cookie = object.value(QStringLiteral("cookie")).toString();

  if (response.error == error_code::NoError && response.apiCode != 200) {
    response.error = error_code::JsonContentError;
  }
  return response;
}

}  // namespace

AuthRepository::AuthRepository(ApiClient* api, QObject* parent)
    : QObject(parent), m_api(api) {}

void AuthRepository::loginInByPhone(const QString& phone,
                                    const QString& password,
                                    const QString& md5Password,
                                    const QString& countrycode,
                                    const QString& captcha) {
  QUrlQuery query;
  query.addQueryItem(QStringLiteral("phone"), phone);
  if (!countrycode.isEmpty()) {
    query.addQueryItem(QStringLiteral("countrycode"), countrycode);
  }
  if (!captcha.isEmpty()) {
    query.addQueryItem(QStringLiteral("captcha"), captcha);
  } else if (!md5Password.isEmpty()) {
    query.addQueryItem(QStringLiteral("md5_password"), md5Password);
  } else {
    query.addQueryItem(QStringLiteral("password"), password);
  }
  requestLogin(endpoints::loginByPhone(), query);
}

void AuthRepository::requestCaptcha(const QString& phone) {
  QUrlQuery query;
  query.addQueryItem(QStringLiteral("phone"), phone);

  m_api->get(endpoints::sendCaptcha(), query, this,
             [this](error_code::ErrorCode code, const QByteArray& body) {
               const AuthResponse response = parseResponse(code, body);
               emit captchaSent(response.error, response.message);
             });
}

void AuthRepository::verifyCaptcha(const QString& phone,
                                   const QString& captcha) {
  QUrlQuery query;
  query.addQueryItem(QStringLiteral("phone"), phone);
  query.addQueryItem(QStringLiteral("captcha"), captcha);

  m_api->get(endpoints::verifyCaptcha(), query, this,
             [this](error_code::ErrorCode code, const QByteArray& body) {
               const AuthResponse response = parseResponse(code, body);
               emit captchaVerified(response.error, response.message);
             });
}

void AuthRepository::loginInByEmail(const QString& email,
                                    const QString& password,
                                    const QString& md5Password) {
  QUrlQuery query;
  query.addQueryItem(QStringLiteral("email"), email);
  if (!md5Password.isEmpty()) {
    query.addQueryItem(QStringLiteral("md5_password"), md5Password);
  } else {
    query.addQueryItem(QStringLiteral("password"), password);
  }
  requestLogin(endpoints::loginByEmail(), query);
}

void AuthRepository::requestQrKey() {
  QUrlQuery query;
  query.addQueryItem(QStringLiteral("timestamp"), timestamp());

  m_api->get(endpoints::qrKey(), query, this,
             [this](error_code::ErrorCode code, const QByteArray& body) {
               if (code != error_code::NoError) {
                 emit qrKeyReady(code, {});
                 return;
               }
               const QJsonObject object = QJsonDocument::fromJson(body).object();
               const QString key =
                   object.value(QStringLiteral("data"))
                       .toObject()
                       .value(QStringLiteral("unikey"))
                       .toString();
               if (object.value(QStringLiteral("code")).toInt() != 200 ||
                   key.isEmpty()) {
                 emit qrKeyReady(error_code::JsonContentError, {});
                 return;
               }
               emit qrKeyReady(error_code::NoError, key);
             });
}

void AuthRepository::requestQrImage(const QString& key) {
  QUrlQuery query;
  query.addQueryItem(QStringLiteral("key"), key);
  query.addQueryItem(QStringLiteral("qrimg"), QStringLiteral("true"));
  query.addQueryItem(QStringLiteral("timestamp"), timestamp());

  m_api->get(endpoints::qrCreate(), query, this,
             [this](error_code::ErrorCode code, const QByteArray& body) {
               if (code != error_code::NoError) {
                 emit qrImageReady(code, {});
                 return;
               }
               const QJsonObject object = QJsonDocument::fromJson(body).object();
               const QString image =
                   object.value(QStringLiteral("data"))
                       .toObject()
                       .value(QStringLiteral("qrimg"))
                       .toString();
               if (object.value(QStringLiteral("code")).toInt() != 200 ||
                   image.isEmpty()) {
                 emit qrImageReady(error_code::JsonContentError, {});
                 return;
               }
               emit qrImageReady(error_code::NoError, image);
             });
}

void AuthRepository::checkScan(const QString& key) {
  QUrlQuery query;
  query.addQueryItem(QStringLiteral("key"), key);
  query.addQueryItem(QStringLiteral("timestamp"), timestamp());

  m_api->get(endpoints::qrCheck(), query, this,
             [this](error_code::ErrorCode code, const QByteArray& body) {
               if (code != error_code::NoError) {
                 emit scanChecked(code, 0, {});
                 return;
               }
               const QJsonObject object = QJsonDocument::fromJson(body).object();
               const int apiCode =
                   object.value(QStringLiteral("code")).toInt();
               const QString cookie =
                   object.value(QStringLiteral("cookie")).toString();
               if (apiCode == 803 && !cookie.isEmpty()) {
                 m_api->setSessionCookie(cookie);
               }
               emit scanChecked(error_code::NoError, apiCode, cookie);
             });
}

void AuthRepository::logout() {
  m_api->get(endpoints::logout(), this,
             [this](error_code::ErrorCode code, const QByteArray& body) {
               const AuthResponse response = parseResponse(code, body);
               if (response.error == error_code::NoError) {
                 m_api->setSessionCookie({});
               }
               emit logoutReady(response.error, response.apiCode,
                                response.message);
             });
}

void AuthRepository::requestLogin(const QString& endpoint,
                                  const QUrlQuery& query) {
  m_api->get(endpoint, query, this,
             [this](error_code::ErrorCode code, const QByteArray& body) {
               const AuthResponse response = parseResponse(code, body);
               if (response.error == error_code::NoError &&
                   !response.cookie.isEmpty()) {
                 m_api->setSessionCookie(response.cookie);
               }
               emit loginReady(response.error, response.apiCode,
                               response.cookie, response.message);
             });
}

}  // namespace core
