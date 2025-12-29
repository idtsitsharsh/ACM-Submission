#ifndef CACHE_H
#define CACHE_H

#include <string>
#include <unordered_map>
#include <list>
#include <mutex>

struct CacheEntry {
    std::string response;
    size_t size;
};

class LRUCache {
public:
    LRUCache(size_t maxSizeBytes);

    bool get(const std::string& url, std::string& response);

    void put(const std::string& url, const std::string& response);

private:
    size_t maxSize;
    size_t currentSize;

    std::list<std::string> usageOrder;  
    std::unordered_map<std::string, std::pair<CacheEntry, std::list<std::string>::iterator>> cacheMap;

    std::mutex mtx;
    void evictIfNeeded(size_t sizeNeeded);
};

#endif
