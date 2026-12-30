#include "playbackqueuemodel.h"

#include "cache.h"
#include "playbackservice.h"

namespace viewmodel {

PlaybackQueueModel::PlaybackQueueModel(core::PlaybackService* playback,
                                       core::SongCache* cache, QObject* parent)
    : QAbstractListModel(parent),
      m_playback(playback),
      m_cache(cache),
      m_ids(playback->mediaIds()) {
  connect(m_playback, &core::PlaybackService::queueChanged, this,
          &PlaybackQueueModel::reload);
  connect(m_cache, &core::SongCache::itemAdded, this,
          [this](qulonglong id) { refreshId(id); });
  connect(m_cache, &core::SongCache::itemChanged, this,
          [this](qulonglong id) { refreshId(id); });
}

int PlaybackQueueModel::rowCount(const QModelIndex& parent) const {
  return parent.isValid() ? 0 : int(m_ids.size());
}

QVariant PlaybackQueueModel::data(const QModelIndex& index, int role) const {
  if (!index.isValid() || index.row() < 0 || index.row() >= m_ids.size()) {
    return {};
  }
  const qulonglong id = m_ids.at(index.row());
  if (role == IdRole) {
    return id;
  }
  const entities::MediaItem item = m_cache->get(id);
  switch (role) {
    case NameRole:
      return item.name;
    case DurationRole:
      return item.duration;
    case AlbumRole:
      return QVariant::fromValue(item.albumdata);
    case ArtistRole:
      return QVariant::fromValue(item.artists);
    case ReasonRole:
      return item.reason;
    case UrlRole:
      return item.url;
    default:
      return {};
  }
}

QHash<int, QByteArray> PlaybackQueueModel::roleNames() const {
  return {{IdRole, "id"},         {NameRole, "name"},
          {DurationRole, "duration"}, {AlbumRole, "album"},
          {ArtistRole, "artists"}, {ReasonRole, "reason"},
          {UrlRole, "url"}};
}

void PlaybackQueueModel::reload() {
  beginResetModel();
  m_ids = m_playback->mediaIds();
  endResetModel();
  emit countChanged();
}

void PlaybackQueueModel::refreshId(qulonglong id) {
  const int row = int(m_ids.indexOf(id));
  if (row < 0) {
    return;
  }
  const QModelIndex idx = index(row, 0);
  emit dataChanged(idx, idx);
}

}  // namespace viewmodel
