#include "playlistdetailsviewmodel.h"

#include "app/appcontext.h"
#include "playbackservice.h"
#include "repositories/commentrepository.h"
#include "repositories/playlistrepository.h"
#include "repositories/songrepository.h"

namespace viewmodel {

PlaylistDetailsViewModel::PlaylistDetailsViewModel() {
  app::AppContext* context = app::AppContext::instance();
  m_playlists = context->playlists();
  m_commentsRepository = context->comments();
  m_songs = context->songs();
  m_playback = context->playbackService();

  m_mediasProxyModel.setSourceModel(&m_mediasModel);
  m_mediasProxyModel.setDynamicSortFilter(true);

  connect(m_playlists, &core::PlaylistRepository::detailReady, this,
          [this](error_code::ErrorCode code,
                 const entities::PlaylistItem& playlist) {
            if (code != error_code::NoError) {
              return;
            }
            m_playlist.setValue(playlist);
            m_name.setValue(playlist.name());
            m_desc.setValue(playlist.desc());
            m_creatorName.setValue(playlist.creator().name());
            m_coverUrl.setValue(playlist.coverUrl());
            m_creatorCoverUrl.setValue(playlist.creator().avatarUrl());
            m_subscribedCount.setValue(playlist.subscribedCount());
            m_createTime.setValue(playlist.createTime());

            m_mediasModel.clear();
            m_mediasModel.appendItems(playlist.mediaItems());
            emit mediasChanged();
          });

  connect(m_playlists, &core::PlaylistRepository::subscribersReady, this,
          [this](error_code::ErrorCode code,
                 const QList<entities::UserItem>& subscribers) {
            if (code != error_code::NoError) {
              return;
            }
            QList<entities::UserItem> all = m_subscribers.value();
            all.append(subscribers);
            m_subscribers.setValue(all);
          });

  connect(m_commentsRepository,
          &core::CommentRepository::playlistCommentsReady, this,
          [this](error_code::ErrorCode code,
                 const QList<entities::CommentItem>& comments) {
            if (code != error_code::NoError) {
              return;
            }
            QList<entities::CommentItem> all = m_comments.value();
            all.append(comments);
            m_comments.setValue(all);
          });
}

void PlaylistDetailsViewModel::fetchDetail(qulonglong id) {
  m_comments.setValue({});
  m_subscribers.setValue({});
  m_playlists->fetchDetail(id);
}

void PlaylistDetailsViewModel::fetchComments(qulonglong id, quint32 offset,
                                              quint32 limit) {
  m_commentsRepository->fetchPlaylistComments(id, int(offset), int(limit));
}

void PlaylistDetailsViewModel::fetchSubscribers(qulonglong id, quint32 offset,
                                                 quint32 limit) {
  m_playlists->fetchSubscribers(id, int(offset), int(limit));
}

void PlaylistDetailsViewModel::playAll() {
  const QList<entities::MediaItem> items = m_mediasModel.items();
  if (items.isEmpty()) {
    return;
  }
  QList<qulonglong> ids;
  ids.reserve(items.size());
  for (const entities::MediaItem& item : items) {
    ids.append(item.id);
  }
  m_playback->append(ids);
  m_playback->play(ids.first());
}

void PlaylistDetailsViewModel::togglePlay(qulonglong id) {
  if (m_playback->isPlaying() && m_playback->currentMediaId() == id) {
    m_playback->pause();
    return;
  }
  playItem(id);
}

void PlaylistDetailsViewModel::playItem(qulonglong id) {
  if (m_mediasModel.getItemForId(id).id == 0) {
    return;
  }
  m_playback->append(id);
  m_playback->play(id, sound_level::SoundQualityLevel::Standard);
  m_songs->fetchLyric(id);
}

}  // namespace viewmodel