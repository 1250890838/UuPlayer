#pragma once

#include <QString>

namespace core::endpoints {

inline const QString host = QStringLiteral("http://localhost:3000");

inline QString qrKey() {
  return host + QStringLiteral("/login/qr/key");
}
inline QString qrCreate() {
  return host + QStringLiteral("/login/qr/create");
}
inline QString qrCheck() {
  return host + QStringLiteral("/login/qr/check");
}

inline QString loginByPhone() {
  return host + QStringLiteral("/login/cellphone");
}
inline QString sendCaptcha() {
  return host + QStringLiteral("/captcha/sent");
}
inline QString verifyCaptcha() {
  return host + QStringLiteral("/captcha/verify");
}

inline QString loginByEmail() {
  return host + QStringLiteral("/login");
}
inline QString logout() {
  return host + QStringLiteral("/logout");
}

inline QString topPlaylists() {
  return host + QStringLiteral("/top/playlist");
}
inline QString playlistCategories() {
  return host + QStringLiteral("/playlist/catlist");
}
inline QString playlistDetail() {
  return host + QStringLiteral("/playlist/detail");
}
inline QString playlistSubscribers() {
  return host + QStringLiteral("/playlist/subscribers");
}
inline QString playlistComments() {
  return host + QStringLiteral("/comment/playlist");
}

inline QString songUrl() {
  return host + QStringLiteral("/song/url/v1");
}
inline QString songLyric() {
  return host + QStringLiteral("/lyric");
}

inline QString homepage() {
  return host + QStringLiteral("/homepage/block/page");
}

}  // namespace core::endpoints
