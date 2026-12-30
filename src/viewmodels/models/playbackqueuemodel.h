#pragma once

#include <QAbstractListModel>
#include <QList>

namespace core {
class PlaybackService;
class SongCache;
}  // namespace core

namespace viewmodel {

class PlaybackQueueModel : public QAbstractListModel {
  Q_OBJECT
  Q_PROPERTY(quint32 count READ count NOTIFY countChanged)

 public:
  enum MediaRoles {
    IdRole = Qt::UserRole + 1,
    NameRole,
    DurationRole,
    AlbumRole,
    ArtistRole,
    ReasonRole,
    UrlRole
  };

  PlaybackQueueModel(core::PlaybackService* playback, core::SongCache* cache,
                     QObject* parent = nullptr);

  int rowCount(const QModelIndex& parent = QModelIndex()) const override;
  QVariant data(const QModelIndex& index, int role) const override;
  QHash<int, QByteArray> roleNames() const override;

  quint32 count() const { return quint32(m_ids.size()); }

 signals:
  void countChanged();

 private:
  void reload();
  void refreshId(qulonglong id);

  core::PlaybackService* m_playback = nullptr;
  core::SongCache* m_cache = nullptr;
  QList<qulonglong> m_ids;
};

}  // namespace viewmodel
