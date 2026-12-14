#ifndef LOGENTRY_H
#define LOGENTRY_H

#include <string>
#include <iostream>

struct LogEntry {
    std::string timestamp;
    std::string level;
    std::string ip;
    std::string message;

    LogEntry() = default;
    LogEntry(const std::string& ts, const std::string& lvl, const std::string& ipAddr, const std::string& msg)
        : timestamp(ts), level(lvl), ip(ipAddr), message(msg) {}

    void display() const {
        std::cout << timestamp << " " << level << " " << ip << " " << message << "\n";
    }
};

#endif
