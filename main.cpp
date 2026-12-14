#include "LogAnalyzer.h"
#include <iostream>
#include <limits>

void showMenu() {
    std::cout << "\n--- Log File Analyzer Menu ---\n"
              << "1. Display Total Logs & Log Level Frequency\n"
              << "2. Display Top 3 Most Frequent IP Addresses\n"
              << "3. Display All ERROR Logs\n"
              << "4. Search Logs by Keyword\n"
              << "5. Calculate Requests Per Time Window (minutes)\n"
              << "6. Run Full Sample Report\n"
              << "0. Exit\n"
              << "Enter your choice: ";
}

int main() {
    LogAnalyzer analyzer;
    const std::string filename = "logfile.txt";

    if (!analyzer.loadFromFile(filename)) {
        return 1;
    }

    int choice;
    while (true) {
        showMenu();
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 0) {
            std::cout << "Exiting Log File Analyzer.\n";
            break;
        }

        std::cout << "\n";
        switch (choice) {
            case 1:
                std::cout << "Total logs: " << analyzer.getTotalLogs() << "\n";
                analyzer.displayLogLevelFrequency();
                break;
            case 2:
                analyzer.displayTopIPAddresses(3);
                break;
            case 3:
                analyzer.displayErrorLogs();
                break;
            case 4: {
                std::string keyword;
                std::cout << "Enter search keyword: ";
                std::getline(std::cin, keyword);
                analyzer.searchByKeyword(keyword);
                break;
            }
            case 5: {
                int minutes;
                std::cout << "Enter time window in minutes: ";
                if (std::cin >> minutes) {
                    analyzer.countRequestsInTimeWindow(minutes);
                } else {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid number of minutes.\n";
                }
                break;
            }
            case 6:
                std::cout << "Total logs: " << analyzer.getTotalLogs() << "\n";
                analyzer.displayLogLevelFrequency();
                std::cout << "\n";
                analyzer.displayTopIPAddresses(3);
                std::cout << "\n";
                analyzer.displayErrorLogs();
                std::cout << "\n";
                analyzer.searchByKeyword("Database");
                std::cout << "\n";
                analyzer.countRequestsInTimeWindow(2);
                break;
            default:
                std::cout << "Invalid option. Try again.\n";
        }
    }

    return 0;
}
