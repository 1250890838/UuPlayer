#include "cache.h"

namespace core {

SongCache::SongCache(QObject* parent) : QObject(parent) {}

void SongCache::put(const entities::MediaItem& item) {
  if (item.id == 0) {
    return;
  }
  entities::MediaItem metadata = item;
  metadata.url = QUrl();
  metadata.lyrics = {};
  const auto it = m_items.constFind(item.id);
  if (it == m_items.constEnd()) {
    m_items.insert(item.id, metadata);
    emit itemAdded(item.id);
    return;
  }
  if (it.value() != metadata) {
    m_items.insert(item.id, metadata);
    emit itemChanged(item.id);
  }
}

entities::MediaItem SongCache::get(qulonglong id) const {
  return m_items.value(id);
}

bool SongCache::contains(qulonglong id) const {
  return m_items.contains(id);
}

}  // namespace core
