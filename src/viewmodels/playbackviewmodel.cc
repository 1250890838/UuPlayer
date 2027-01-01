#include "playbackviewmodel.h"

#include "cache.h"
#include "playbackservice.h"

namespace viewmodel {

PlaybackViewModel::PlaybackViewModel(core::PlaybackService* playback,
                                     core::SongCache* cache, QObject* parent)
    : QObject(parent),
      m_playback(playback),
      m_cache(cache),
      m_queueModel(playback, cache) {
  connect(m_playback, &core::PlaybackService::isPlayingChanged, this,
          &PlaybackViewModel::isPlayingChanged);
  connect(m_playback, &core::PlaybackService::durationChanged, this,
          &PlaybackViewModel::durationChanged);
  connect(m_playback, &core::PlaybackService::positionChanged, this,
          &PlaybackViewModel::positionChanged);
  connect(m_playback, &core::PlaybackService::playmodeChanged, this,
          &PlaybackViewModel::playmodeChanged);
  connect(m_playback, &core::PlaybackService::volumeChanged, this,
          [this] { emit volumnChanged(); });
  connect(m_playback, &core::PlaybackService::currentMediaIdChanged, this,
          [this] {
            emit currentMediaIdChanged();
            emit currMediaItemChanged();
          });
  connect(m_cache, &core::SongCache::itemAdded, this, [this](qulonglong id) {
    if (id == m_playback->currentMediaId()) {
      emit currMediaItemChanged();
    }
  });
  connect(m_cache, &core::SongCache::itemChanged, this,
          [this](qulonglong id) {
            if (id == m_playback->currentMediaId()) {
              emit currMediaItemChanged();
            }
          });
}

void PlaybackViewModel::play(qulonglong id) {
  m_playback->play(id);
}

void PlaybackViewModel::resume() {
  m_playback->resume();
}

void PlaybackViewModel::pause() {
  m_playback->pause();
}

void PlaybackViewModel::next() {
  m_playback->next();
}

void PlaybackViewModel::previous() {
  m_playback->previous();
}

bool PlaybackViewModel::isPlaying() const {
  return m_playback->isPlaying();
}

qint64 PlaybackViewModel::duration() const {
  return m_playback->duration();
}

qint64 PlaybackViewModel::position() const {
  return m_playback->position();
}

void PlaybackViewModel::setPosition(qint64 position) {
  m_playback->setPosition(position);
}

play_mode::PlayMode PlaybackViewModel::playmode() const {
  return m_playback->playmode();
}

void PlaybackViewModel::setPlaymode(play_mode::PlayMode mode) {
  m_playback->setPlaymode(mode);
}

float PlaybackViewModel::volumn() const {
  return m_playback->volume();
}

void PlaybackViewModel::setVolumn(float volumn) {
  m_playback->setVolume(volumn);
}

entities::MediaItem PlaybackViewModel::currMediaItem() const {
  return m_cache->get(m_playback->currentMediaId());
}

qulonglong PlaybackViewModel::currentMediaId() const {
  return m_playback->currentMediaId();
}

}  // namespace viewmodel
