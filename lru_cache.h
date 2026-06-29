#ifndef LRU_CACHE_H
#define LRU_CACHE_H

#include <string>
#include <list>
#include <unordered_map>

class LRUCache {
public:
    explicit LRUCache(size_t capacity);

    std::string get(const std::string& key);
    void set(const std::string& key, const std::string& value);
    bool del(const std::string& key);

private:
    size_t capacity_;
    std::list<std::pair<std::string, std::string>> items_;
    std::unordered_map<std::string, std::list<std::pair<std::string, std::string>>::iterator> map_;
};

#endif