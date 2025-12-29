#ifndef DATASTORE_H
#define DATASTORE_H

#include <string>
#include <chrono>
#include <unordered_map>
#include <mutex>

class DataStore
{
    std::unordered_map<std::string, std::string> store_;
    // std::mutex mutex_;
    std::unordered_map<std::string, std::chrono::steady_clock::time_point> expiry_;
    bool isExpired(const std::string &key);

public:
    void set(const std::string &key,
             const std::string &value,
             int ttl_seconds = -1);
    bool get(const std::string &key, std::string &value);
    bool del(const std::string &key);
    int ttl(const std::string &key);
    bool persist(const std::string &key);
};

#endif // DATASTORE_H
