#pragma once

#include <QHash>
#include <QList>
#include <QObject>
#include <QUrl>
#include <optional>

#include "audioplayer.h"
#include "entities/types.h"

namespace core {

class SongRepository;

class PlaybackService : public QObject {
  Q_OBJECT
 public:
  explicit PlaybackService(SongRepository* songs, QObject* parent = nullptr);

  bool isPlaying() const;
  qint64 duration() const;
  qint64 position() const;
  void setPosition(qint64 position);
  play_mode::PlayMode playmode() const;
  void setPlaymode(play_mode::PlayMode mode);
  float volume() const;
  void setVolume(float volume);
  qulonglong currentMediaId() const { return m_currentMediaId; }
  QList<qulonglong> mediaIds() const { return m_mediaIds; }

  void append(qulonglong id);
  void append(const QList<qulonglong>& ids);
  void insertNextToPlaying(qulonglong id);
  void play(qulonglong id,
            sound_level::SoundQualityLevel level =
                sound_level::SoundQualityLevel::Exhigh);
  void resume();
  void pause();
  void next();
  void previous();

 signals:
  void isPlayingChanged();
  void durationChanged();
  void positionChanged(qint64 position);
  void playmodeChanged();
  void volumeChanged();
  void currentMediaIdChanged();
  void queueChanged();

 private slots:
  void onUrlReady(error_code::ErrorCode code, qulonglong id, const QUrl& url);
  void onPlaybackStateChanged(QMediaPlayer::PlaybackState state);
  void onMediaStatusChanged(QMediaPlayer::MediaStatus status);

 private:
  void playByIndex(int index);
  void operateForPlaybackMode(bool forward);

  SongRepository* m_songRepos = nullptr;
  AudioPlayer m_player;
  QList<qulonglong> m_mediaIds;
  QHash<qulonglong, QUrl> m_urls;
  play_mode::PlayMode m_playbackMode = play_mode::ListLoop;
  std::optional<int> m_currentIndex;
  qulonglong m_pendingUrlId = 0;
  qulonglong m_currentMediaId = 0;
};

}  // namespace core
