#include <cstddef>
#include <list>
#include <optional>
#include <unordered_map>

// Write your solution here
// C++26 using GCC 16.2
// Debug with std::cerr or std::clog.
// !!! IMPORTANT !!!
// 99% of headers are pre-compiled for you server-side.
// If your submission fails to compile due to a missing header, add it to your submission.

template <typename Key, typename Value> class LRUCache {
  private:
    // Data
    using LruIterator = typename std::list<Key>::iterator;
    std::list<Key> lru_{};
    std::unordered_map<Key, std::pair<Value, LruIterator>> cache_{};
    size_t capacity_{};

  public:
    LRUCache(std::size_t capacity) {
        // TODO: Implement
        cache_.reserve(capacity);
        capacity_ = capacity;
    }

    void put(const Key &key, const Value &value) {
        // TODO: Implement
        auto it = cache_.find(key);
        if (it != cache_.end()) {
            it->second.first = value;
            lru_.splice(lru_.begin(), lru_, it->second.second);
            return;
        }

        if (cache_.size() == capacity_) {
            auto lruKey = lru_.back();
            auto it = cache_.find(lruKey);
            if (it != cache_.end()) {
                cache_.erase(it);
            }
            lru_.pop_back();
        }

        lru_.push_front(key);
        cache_.emplace(key, std::make_pair(value, lru_.begin()));
    }

    std::optional<Value> get(const Key &key) {
        // TODO: Implement
        auto it = cache_.find(key);
        if (it != cache_.end()) {
            lru_.splice(lru_.begin(), lru_, it->second.second);
            return it->second.first;
        }
        return std::nullopt;
    }

    bool contains(const Key &key) const {
        // TODO: Implement
        return cache_.find(key) != cache_.end();
    }

    bool erase(const Key &key) {
        // TODO: Implement
        auto it = cache_.find(key);
        if (it != cache_.end()) {
            lru_.erase(it->second.second);
            cache_.erase(it);
            return true;
        }
        return false;
    }

    std::size_t size() const {
        // TODO: Implement
        return cache_.size();
    }

    std::size_t capacity() const {
        // TODO: Implement
        return capacity_;
    }
};
