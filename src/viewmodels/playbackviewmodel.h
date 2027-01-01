#pragma once

#include <QObject>

#include "entities/mediaitem.h"
#include "entities/types.h"
#include "models/playbackqueuemodel.h"

namespace core {
class PlaybackService;
class SongCache;
}  // namespace core

namespace viewmodel {

class PlaybackViewModel : public QObject {
  Q_OBJECT
  Q_PROPERTY(bool isPlaying READ isPlaying NOTIFY isPlayingChanged FINAL)
  Q_PROPERTY(qint64 duration READ duration NOTIFY durationChanged FINAL)
  Q_PROPERTY(qint64 position READ position WRITE setPosition NOTIFY
                 positionChanged FINAL)
  Q_PROPERTY(play_mode::PlayMode playmode READ playmode WRITE setPlaymode
                 NOTIFY playmodeChanged)
  Q_PROPERTY(float volumn READ volumn WRITE setVolumn NOTIFY volumnChanged)
  Q_PROPERTY(entities::MediaItem currMediaItem READ currMediaItem NOTIFY
                 currMediaItemChanged FINAL)
  Q_PROPERTY(qulonglong currentMediaId READ currentMediaId NOTIFY
                 currentMediaIdChanged FINAL)
  Q_PROPERTY(PlaybackQueueModel* medias READ medias CONSTANT FINAL)

 public:
  explicit PlaybackViewModel(core::PlaybackService* playback,
                             core::SongCache* cache,
                             QObject* parent = nullptr);

  Q_INVOKABLE void play(qulonglong id);
  Q_INVOKABLE void resume();
  Q_INVOKABLE void pause();
  Q_INVOKABLE void next();
  Q_INVOKABLE void previous();

  bool isPlaying() const;
  qint64 duration() const;
  qint64 position() const;
  void setPosition(qint64 position);
  play_mode::PlayMode playmode() const;
  void setPlaymode(play_mode::PlayMode mode);
  float volumn() const;
  void setVolumn(float volumn);
  entities::MediaItem currMediaItem() const;
  qulonglong currentMediaId() const;
  PlaybackQueueModel* medias() { return &m_queueModel; }

 signals:
  void isPlayingChanged();
  void durationChanged();
  void positionChanged(qint64 position);
  void playmodeChanged();
  void volumnChanged();
  void currMediaItemChanged();
  void currentMediaIdChanged();

 private:
  core::PlaybackService* m_playback = nullptr;
  core::SongCache* m_cache = nullptr;
  PlaybackQueueModel m_queueModel;
};

}  // namespace viewmodel
