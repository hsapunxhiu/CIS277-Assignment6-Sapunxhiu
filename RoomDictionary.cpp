#include "RoomDictionary.h"

#include <cstddef>
#include <optional>
#include <string>
#include <utility>
#include <vector>

RoomDictionary::RoomDictionary(std::size_t bucketCount)
    : buckets_(bucketCount), entryCount_(0) {}

std::size_t RoomDictionary::indexFor(unsigned key) const {
    return key % bucketCount();
}

bool RoomDictionary::put(unsigned key, const std::string& value) {
    auto& bucket = buckets_[indexFor(key)];
    for (auto& entry : bucket) {
        if (entry.first == key) {
            entry.second = value;  // Update existing key; size unchanged
            return false;
        }
    }
    bucket.emplace_back(key, value);
    ++entryCount_;
    return true;
}

std::optional<std::string> RoomDictionary::find(unsigned key) const {
    const auto& bucket = buckets_[indexFor(key)];
    for (const auto& entry : bucket) {
        if (entry.first == key) {
            return entry.second;
        }
    }
    return std::nullopt;
}

bool RoomDictionary::erase(unsigned key) {
    auto& bucket = buckets_[indexFor(key)];
    for (std::size_t i = 0; i < bucket.size(); ++i) {
        if (bucket[i].first == key) {
            bucket.erase(bucket.begin() + static_cast<std::ptrdiff_t>(i));
            --entryCount_;
            return true;
        }
    }
    return false;
}

std::size_t RoomDictionary::size() const {
    return entryCount_;
}

std::size_t RoomDictionary::bucketCount() const {
    return buckets_.size();
}