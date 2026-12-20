#pragma once

#include <QObject>
#include <qqmlregistration.h>

namespace play_mode {
Q_NAMESPACE
QML_NAMED_ELEMENT(PlayMode)
enum PlayMode { Sequentially, ListLoop, SingleLoop, Shuffle };
Q_ENUM_NS(PlayMode)
}  // namespace play_mode

namespace error_code {
Q_NAMESPACE
QML_NAMED_ELEMENT(ErrorCode)
enum ErrorCode {
  NoError = 0,
  ConnectionRefusedError,
  TimeoutError,
  JsonContentError,
  OtherError
};
Q_ENUM_NS(ErrorCode)
}  // namespace error_code

namespace sound_level {
Q_NAMESPACE
QML_NAMED_ELEMENT(SoundLevel)
enum SoundQualityLevel {
  Standard,
  Higher,
  Exhigh,
  Lossless,
  Hires,
  Jyeffect,
  Sky,
  Jymaster
};
Q_ENUM_NS(SoundQualityLevel)
}  // namespace sound_level
