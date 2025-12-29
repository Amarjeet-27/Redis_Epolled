#include "datastore.h"
#include <chrono>

int DataStore::ttl(const std::string &key)
{
    // std::lock_guard<std::mutex> lock(mutex_);

    // Key does not exist
    if (store_.find(key) == store_.end())
    {
        return -2;
    }

    auto it = expiry_.find(key);

    // Key exists but has no expiry
    if (it == expiry_.end())
    {
        return -1;
    }

    auto now = std::chrono::steady_clock::now();

    // Key expired → cleanup and report as non-existent
    if (now >= it->second)
    {
        store_.erase(key);
        expiry_.erase(it);
        return -2;
    }

    // Return remaining TTL in seconds
    auto remaining =
        std::chrono::duration_cast<std::chrono::seconds>(
            it->second - now)
            .count();

    return static_cast<int>(remaining);
}

bool DataStore::persist(const std::string &key)
{
    // std::lock_guard<std::mutex> lock(mutex_);

    // Key does not exist
    if (store_.find(key) == store_.end())
    {
        return false;
    }

    // Key exists but no expiry
    auto it = expiry_.find(key);
    if (it == expiry_.end())
    {
        return false;
    }

    // Remove TTL
    expiry_.erase(it);
    return true;
}

void DataStore::set(const std::string &key,
                    const std::string &value,
                    int ttl_seconds)
{
    // std::lock_guard<std::mutex> lock(mutex_);

    store_[key] = value;

    if (ttl_seconds > 0)
    {
        expiry_[key] = std::chrono::steady_clock::now() +
                       std::chrono::seconds(ttl_seconds);
    }
    else
    {
        expiry_.erase(key);
    }
}

bool DataStore::isExpired(const std::string &key)
{
    auto it = expiry_.find(key);
    if (it == expiry_.end())
        return false;

    if (std::chrono::steady_clock::now() >= it->second)
    {
        store_.erase(key);
        expiry_.erase(it);
        return true;
    }
    return false;
}

bool DataStore::get(const std::string &key, std::string &value)
{
    // std::lock_guard<std::mutex> lock(mutex_);

    if (isExpired(key))
    {
        store_.erase(key);
        expiry_.erase(key);
        return false;
    }

    auto it = store_.find(key);
    if (it == store_.end())
        return false;

    value = it->second;
    return true;
}

bool DataStore::del(const std::string &key)
{
    // Implementation for deleting a key-value pair
    // std::lock_guard<std::mutex> lock(mutex_);
    expiry_.erase(key);
    return store_.erase(key) > 0;
}