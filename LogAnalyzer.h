#ifndef LOGANALYZER_H
#define LOGANALYZER_H

#include "LogEntry.h"
#include <vector>
#include <map>
#include <unordered_map>
#include <string>
#include <ctime>

class LogAnalyzer {
private:
    std::vector<LogEntry> entries;
    std::map<std::string, int> levelFrequency;
    std::unordered_map<std::string, int> ipFrequency;
    std::multimap<std::string, LogEntry> timeOrderedLogs;

    bool parseLine(const std::string& line, LogEntry& entry);
    std::time_t parseTimestampToSeconds(const std::string& ts) const;

public:
    bool loadFromFile(const std::string& filename);
    int getTotalLogs() const;
    void displayLogLevelFrequency() const;
    void displayTopIPAddresses(int topN = 3) const;
    void displayErrorLogs() const;
    void searchByKeyword(const std::string& keyword) const;
    void countRequestsInTimeWindow(int windowMinutes) const;
};

#endif
