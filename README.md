# Log File Analyzer Using C++ STL Containers

**Student ID:** V25HE11S1  
**GitHub:** [sufiyan26](https://github.com/sufiyan26)  
**Language:** C++17 (Standard Template Library)

---

## Overview
The **Log File Analyzer** is a modular, object-oriented C++ command-line application that parses structured server log files (`logfile.txt`) and computes key diagnostic and traffic statistics using appropriate C++ STL containers[cite: 1, 2].

### Features
* **Log Ingestion & Validation:** Reads `logfile.txt` line-by-line via `std::ifstream`, validating timestamp and field structure while safely skipping malformed entries[cite: 3].
* **Log Level Frequency Analysis:** Counts occurrences of each log severity (`INFO`, `WARN`, `ERROR`)[cite: 2].
* **Top Active IP Identification:** Tracks total requests per IP address and ranks the top 3 most frequent IPs[cite: 2].
* **Error Log Filtering:** Extracts and displays all `ERROR`-level log records[cite: 2].
* **Keyword-Based Search:** Searches log messages for user-specified substrings[cite: 3].
* **Time-Window Request Analysis:** Calculates total requests occurring within a user-defined interval (in minutes) from the initial log timestamp[cite: 3].

---

## Project Structure
```text
Log_File_Analyzer_V25HE11S1/
├── LogEntry.h        # Struct representing a single parsed log record
├── LogAnalyzer.h     # Class declaration and STL container members
├── LogAnalyzer.cpp   # Parsing, indexing, and statistical analysis logic
├── main.cpp          # Interactive menu-driven CLI entry point
├── logfile.txt       # Sample server log dataset
├── Makefile          # Build automation script
└── README.md         # Project documentation
```

---

## STL Containers & Architecture
| Container / Component | Purpose | Complexity / Advantage |
| :--- | :--- | :--- |
| `std::vector<LogEntry>` | Stores all log records in sequential order[cite: 2] | $O(1)$ amortized insertion; fast linear scans for error filtering & keyword search |
| `std::map<std::string, int>` | Maintains frequency count per log level[cite: 2] | Automatically sorted keys with $O(\log N)$ lookup |
| `std::unordered_map<std::string, int>` | Tracks request count per IP address[cite: 2] | $O(1)$ average hash lookup and updates for large IP sets |
| `std::multimap<std::string, LogEntry>` | Indexes log entries chronologically by timestamp[cite: 2] | Supports duplicate timestamps while maintaining sorted order for range queries |

---

## Compilation & Execution

### Using `g++`
```bash
g++ -std=c++17 main.cpp LogAnalyzer.cpp -o log_analyzer
./log_analyzer
```

### Using `make`
```bash
make
./log_analyzer
```

---

## Sample Input (`logfile.txt`)
```text
2025-09-13 10:15:23 INFO 192.168.0.1 User login successful
2025-09-13 10:16:10 ERROR 192.168.0.2 Database connection failed
2025-09-13 10:16:45 WARN 192.168.0.3 Memory usage high
2025-09-13 10:17:30 INFO 192.168.0.1 File uploaded
2025-09-13 10:17:55 ERROR 192.168.0.2 Timeout occurred
```

## Sample Output (Option 6: Full Sample Report)
```text
Total logs: 5
Log Level Frequency:
INFO: 2
WARN: 1
ERROR: 2

Top 3 IP Addresses:
192.168.0.1 -> 2 requests
192.168.0.2 -> 2 requests
192.168.0.3 -> 1 request

Error Logs:
2025-09-13 10:16:10 ERROR 192.168.0.2 Database connection failed
2025-09-13 10:17:55 ERROR 192.168.0.2 Timeout occurred

Search results for 'Database':
2025-09-13 10:16:10 ERROR 192.168.0.2 Database connection failed

Requests within 2-minute window starting at 2025-09-13 10:15:23: 3
```
