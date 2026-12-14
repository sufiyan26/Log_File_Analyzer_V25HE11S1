#include "LogAnalyzer.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <iomanip>

bool LogAnalyzer::parseLine(const std::string& line, LogEntry& entry) {
    if (line.empty()) return false;

    std::istringstream iss(line);
    std::string datePart, timePart, level, ip;

    if (!(iss >> datePart >> timePart >> level >> ip)) {
        return false; // Invalid format
    }

    // Basic validation for YYYY-MM-DD and HH:MM:SS lengths
    if (datePart.size() != 10 || timePart.size() != 8) {
        return false;
    }

    std::string message;
    std::getline(iss >> std::ws, message);
    if (message.empty()) {
        return false;
    }

    entry = LogEntry(datePart + " " + timePart, level, ip, message);
    return true;
}

std::time_t LogAnalyzer::parseTimestampToSeconds(const std::string& ts) const {
    std::tm tmStruct = {};
    std::istringstream ss(ts);
    ss >> std::get_time(&tmStruct, "%Y-%m-%d %H:%M:%S");
    if (ss.fail()) return -1;
    tmStruct.tm_isdst = -1;
    return std::mktime(&tmStruct);
}

bool LogAnalyzer::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file '" << filename << "'.\n";
        return false;
    }

    entries.clear();
    levelFrequency.clear();
    ipFrequency.clear();
    timeOrderedLogs.clear();

    std::string line;
    int lineNumber = 0;

    while (std::getline(file, line)) {
        lineNumber++;
        if (line.empty()) continue;

        LogEntry entry;
        if (parseLine(line, entry)) {
            entries.push_back(entry);
            levelFrequency[entry.level]++;
            ipFrequency[entry.ip]++;
            timeOrderedLogs.insert({entry.timestamp, entry});
        } else {
            std::cerr << "Warning: Skipping malformed log entry at line " << lineNumber << ".\n";
        }
    }

    file.close();
    return true;
}

int LogAnalyzer::getTotalLogs() const {
    return static_cast<int>(entries.size());
}

void LogAnalyzer::displayLogLevelFrequency() const {
    std::cout << "Log Level Frequency:\n";
    // Print in standard order if present, plus any additional levels
    const std::vector<std::string> standardOrder = {"INFO", "WARN", "ERROR"};
    for (const auto& lvl : standardOrder) {
        auto it = levelFrequency.find(lvl);
        if (it != levelFrequency.end()) {
            std::cout << it->first << ": " << it->second << "\n";
        }
    }
    for (const auto& pair : levelFrequency) {
        if (std::find(standardOrder.begin(), standardOrder.end(), pair.first) == standardOrder.end()) {
            std::cout << pair.first << ": " << pair.second << "\n";
        }
    }
}

void LogAnalyzer::displayTopIPAddresses(int topN) const {
    std::cout << "Top " << topN << " IP Addresses:\n";
    if (ipFrequency.empty()) {
        std::cout << "No IP records available.\n";
        return;
    }

    std::vector<std::pair<std::string, int>> ipList(ipFrequency.begin(), ipFrequency.end());

    // Sort descending by request count, then ascending by IP for deterministic tie-breaking
    std::sort(ipList.begin(), ipList.end(), [](const auto& a, const auto& b) {
        if (a.second != b.second) return a.second > b.second;
        return a.first < b.first;
    });

    int limit = std::min(topN, static_cast<int>(ipList.size()));
    for (int i = 0; i < limit; ++i) {
        std::cout << ipList[i].first << " -> " << ipList[i].second
                  << (ipList[i].second == 1 ? " request\n" : " requests\n");
    }
}

void LogAnalyzer::displayErrorLogs() const {
    std::cout << "Error Logs:\n";
    bool found = false;
    for (const auto& entry : entries) {
        if (entry.level == "ERROR") {
            entry.display();
            found = true;
        }
    }
    if (!found) {
        std::cout << "No ERROR logs found.\n";
    }
}

void LogAnalyzer::searchByKeyword(const std::string& keyword) const {
    std::cout << "Search results for '" << keyword << "':\n";
    bool found = false;
    for (const auto& entry : entries) {
        if (entry.message.find(keyword) != std::string::npos) {
            entry.display();
            found = true;
        }
    }
    if (!found) {
        std::cout << "No matching logs found.\n";
    }
}

void LogAnalyzer::countRequestsInTimeWindow(int windowMinutes) const {
    if (timeOrderedLogs.empty()) {
        std::cout << "No logs available for time window analysis.\n";
        return;
    }
    if (windowMinutes <= 0) {
        std::cout << "Time window must be greater than 0 minutes.\n";
        return;
    }

    std::time_t startTime = parseTimestampToSeconds(timeOrderedLogs.begin()->first);
    if (startTime == -1) {
        std::cout << "Error parsing log timestamps.\n";
        return;
    }

    std::time_t endTime = startTime + (windowMinutes * 60);
    int count = 0;

    for (const auto& pair : timeOrderedLogs) {
        std::time_t current = parseTimestampToSeconds(pair.first);
        if (current >= startTime && current <= endTime) {
            count++;
        } else if (current > endTime) {
            break; // multimap is sorted chronologically
        }
    }

    std::cout << "Requests within " << windowMinutes << "-minute window starting at "
              << timeOrderedLogs.begin()->first << ": " << count << "\n";
}
