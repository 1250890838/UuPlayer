#pragma once

#include <QHash>
#include <QObject>

#include "entities/mediaitem.h"

namespace core {

class SongCache : public QObject {
  Q_OBJECT
 public:
  explicit SongCache(QObject* parent = nullptr);

  void put(const entities::MediaItem& item);
  entities::MediaItem get(qulonglong id) const;
  bool contains(qulonglong id) const;

 signals:
  void itemAdded(qulonglong id);
  void itemChanged(qulonglong id);

 private:
  QHash<qulonglong, entities::MediaItem> m_items;
};

}  // namespace core
