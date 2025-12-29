#include "cache.h"

LRUCache::LRUCache(size_t maxSizeBytes)
    : maxSize(maxSizeBytes), currentSize(0) {}

bool LRUCache::get(const std::string& url, std::string& response) {
    std::lock_guard<std::mutex> lock(mtx);
    auto it = cacheMap.find(url);
    if (it == cacheMap.end()) return false;

    usageOrder.erase(it->second.second);
    usageOrder.push_front(url);
    it->second.second = usageOrder.begin();

    response = it->second.first.response;
    return true;
}

void LRUCache::put(const std::string& url, const std::string& response) {
    std::lock_guard<std::mutex> lock(mtx);
    size_t responseSize = response.size();

    auto it = cacheMap.find(url);
    if (it != cacheMap.end()) {
        currentSize -= it->second.first.size;
        usageOrder.erase(it->second.second);
        cacheMap.erase(it);
    }

    evictIfNeeded(responseSize);

    usageOrder.push_front(url);
    cacheMap[url] = { {response, responseSize}, usageOrder.begin() };
    currentSize += responseSize;
}


void LRUCache::evictIfNeeded(size_t sizeNeeded) {
    while (currentSize + sizeNeeded > maxSize && !usageOrder.empty()) {
        auto oldest = usageOrder.back();
        currentSize -= cacheMap[oldest].first.size;
        cacheMap.erase(oldest);
        usageOrder.pop_back();
    }
}
