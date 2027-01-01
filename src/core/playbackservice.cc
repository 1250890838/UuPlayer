#include "playbackservice.h"

#include <QRandomGenerator>

#include "repositories/songrepository.h"

namespace core {

PlaybackService::PlaybackService(SongRepository* songs, QObject* parent)
    : QObject(parent), m_songRepos(songs) {
  connect(&m_player, &QMediaPlayer::durationChanged, this,
          &PlaybackService::durationChanged);
  connect(&m_player, &QMediaPlayer::positionChanged, this,
          &PlaybackService::positionChanged);
  connect(&m_player, &QMediaPlayer::playbackStateChanged, this,
          &PlaybackService::onPlaybackStateChanged);
  connect(&m_player, &QMediaPlayer::mediaStatusChanged, this,
          &PlaybackService::onMediaStatusChanged);
  connect(m_songRepos, &SongRepository::urlReady, this,
          &PlaybackService::onUrlReady);
}

bool PlaybackService::isPlaying() const {
  return m_player.playbackState() == QMediaPlayer::PlayingState;
}

qint64 PlaybackService::duration() const {
  return m_player.duration();
}

qint64 PlaybackService::position() const {
  return m_player.position();
}

void PlaybackService::setPosition(qint64 position) {
  m_player.setPosition(position);
}

play_mode::PlayMode PlaybackService::playmode() const {
  return m_playbackMode;
}

void PlaybackService::setPlaymode(play_mode::PlayMode mode) {
  if (m_playbackMode == mode) {
    return;
  }
  m_playbackMode = mode;
  emit playmodeChanged();
}

float PlaybackService::volume() const {
  return m_player.volume();
}

void PlaybackService::setVolume(float volume) {
  m_player.setVolume(volume);
  emit volumeChanged();
}

void PlaybackService::play(qulonglong id,
                           sound_level::SoundQualityLevel level) {
  const int index = int(m_mediaIds.indexOf(id));
  if (index < 0) {
    return;
  }
  const QUrl url = m_urls.value(id);
  if (!url.isEmpty()) {
    playByIndex(index);
    return;
  }
  m_pendingUrlId = id;
  m_songRepos->fetchUrl(id, level);
}

void PlaybackService::resume() {
  m_player.play();
}

void PlaybackService::pause() {
  m_player.pause();
}

void PlaybackService::next() {
  operateForPlaybackMode(true);
}

void PlaybackService::previous() {
  operateForPlaybackMode(false);
}

void PlaybackService::append(qulonglong id) {
  if (id == 0 || m_mediaIds.contains(id)) {
    return;
  }
  m_mediaIds.append(id);
  emit queueChanged();
}

void PlaybackService::append(const QList<qulonglong>& ids) {
  bool changed = false;
  for (const qulonglong id : ids) {
    if (id == 0 || m_mediaIds.contains(id)) {
      continue;
    }
    m_mediaIds.append(id);
    changed = true;
  }
  if (changed) {
    emit queueChanged();
  }
}

void PlaybackService::insertNextToPlaying(qulonglong id) {
  if (id == 0 || m_mediaIds.contains(id)) {
    return;
  }
  int index = 0;
  if (m_currentIndex.has_value()) {
    index = *m_currentIndex + 1;
  }
  m_mediaIds.insert(index, id);
  emit queueChanged();
}

void PlaybackService::playByIndex(int index) {
  if (index < 0 || index >= m_mediaIds.size()) {
    return;
  }
  m_currentIndex = index;
  const qulonglong id = m_mediaIds.at(index);
  if (m_currentMediaId != id) {
    m_currentMediaId = id;
    emit currentMediaIdChanged();
  }
  const QUrl url = m_urls.value(id);
  if (url.isEmpty()) {
    m_pendingUrlId = id;
    m_songRepos->fetchUrl(id, sound_level::SoundQualityLevel::Exhigh);
    return;
  }
  m_player.playUrl(url);
}

void PlaybackService::operateForPlaybackMode(bool forward) {
  const int size = int(m_mediaIds.size());
  if (size == 0) {
    m_currentIndex.reset();
    return;
  }

  int index = m_currentIndex.value_or(-1);
  switch (m_playbackMode) {
    case play_mode::Sequentially:
      if (!m_currentIndex.has_value()) {
        index = forward ? 0 : size - 1;
      } else {
        index += forward ? 1 : -1;
        if (index < 0 || index >= size) {
          m_currentIndex.reset();
          return;
        }
      }
      break;

    case play_mode::ListLoop:
      if (!m_currentIndex.has_value()) {
        index = forward ? 0 : size - 1;
      } else {
        index = (index + (forward ? 1 : -1) + size) % size;
      }
      break;

    case play_mode::SingleLoop:
      if (!m_currentIndex.has_value()) {
        index = 0;
      }
      break;

    case play_mode::Shuffle:
      index = QRandomGenerator::global()->bounded(size);
      break;

    default:
      return;
  }

  playByIndex(index);
}

void PlaybackService::onUrlReady(error_code::ErrorCode code, qulonglong id,
                                 const QUrl& url) {
  if (code != error_code::NoError || url.isEmpty()) {
    if (id == m_pendingUrlId) {
      m_pendingUrlId = 0;
    }
    return;
  }
  m_urls.insert(id, url);

  if (id != m_pendingUrlId) {
    return;
  }
  m_pendingUrlId = 0;

  const int index = int(m_mediaIds.indexOf(id));
  if (index >= 0) {
    playByIndex(index);
  }
}

void PlaybackService::onPlaybackStateChanged(QMediaPlayer::PlaybackState) {
  emit isPlayingChanged();
}

void PlaybackService::onMediaStatusChanged(QMediaPlayer::MediaStatus status) {
  if (status == QMediaPlayer::EndOfMedia) {
    operateForPlaybackMode(true);
  }
}

}  // namespace core
