#include "lru_cache.h"

LRUCache::LRUCache(size_t capacity) : capacity_(capacity) {}

std::string LRUCache::get(const std::string& key) {
    auto it = map_.find(key);
    if (it == map_.end()) {
        return "";
    }
    // Move accessed item to front (most recently used)
    items_.splice(items_.begin(), items_, it->second);
    return it->second->second;
}

void LRUCache::set(const std::string& key, const std::string& value) {
    auto it = map_.find(key);
    if (it != map_.end()) {
        // Key already exists: update value and move to front
        it->second->second = value;
        items_.splice(items_.begin(), items_, it->second);
        return;
    }
    // Key is new: check if we need to evict
    if (items_.size() == capacity_) {
        // Evict the least recently used entry (back of the list)
        std::string lru_key = items_.back().first;
        items_.pop_back();
        map_.erase(lru_key);
    }
    // Insert new entry at the front
    items_.emplace_front(key, value);
    map_[key] = items_.begin();
}


bool LRUCache::del(const std::string& key) {
    auto it = map_.find(key);
    if (it == map_.end()) {
        return false;
    }
    // Remove from both data structures
    items_.erase(it->second);
    map_.erase(it);
    return true;
}