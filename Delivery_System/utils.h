#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <functional>
#include <climits>
#include <windows.h>

namespace TableFormatter {

    inline void setConsoleEncoding() {
        SetConsoleOutputCP(65001);
        SetConsoleCP(1251);
    }

    inline void printSeparator(int totalWidth, char fillChar = '-') {
        std::cout << std::setfill(fillChar) << std::setw(totalWidth) << "" << std::setfill(' ') << std::endl;
    }

    inline void printHeader(const std::string& title, int totalWidth = 80) {
        int padding = (totalWidth - (int)title.length() - 4) / 2;
        if (padding < 0) padding = 0;
        std::cout << "\n";
        printSeparator(totalWidth, '=');
        std::cout << std::setw(padding) << "" << "  " << title << "  " << std::setw(padding) << "" << std::endl;
        printSeparator(totalWidth, '=');
    }

    inline std::string centerText(const std::string& text, int width) {
        if ((int)text.length() >= width) return text.substr(0, width);
        int padding = (width - (int)text.length()) / 2;
        return std::string(padding, ' ') + text + std::string(width - text.length() - padding, ' ');
    }
}

class InputValidator {
public:
    static void clearInputBuffer() {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }

    static int getInt(const std::string& prompt, int min = INT_MIN, int max = INT_MAX) {
        int value;
        while (true) {
            std::cout << prompt;
            if (std::cin >> value && value >= min && value <= max) {
                clearInputBuffer();
                return value;
            }
            std::cout << "ќшибка! ¬ведите целое число от " << min << " до " << max << std::endl;
            clearInputBuffer();
        }
    }

    static double getDouble(const std::string& prompt, double min = -1e9, double max = 1e9) {
        double value;
        while (true) {
            std::cout << prompt;
            if (std::cin >> value && value >= min && value <= max) {
                clearInputBuffer();
                return value;
            }
            std::cout << "ќшибка! ¬ведите число от " << min << " до " << max << std::endl;
            clearInputBuffer();
        }
    }

    static std::string getString(const std::string& prompt, bool allowEmpty = false) {
        std::string value;
        while (true) {
            std::cout << prompt;
            std::getline(std::cin, value);
            if (!allowEmpty && value.empty()) {
                std::cout << "ќшибка! ¬ведите непустую строку" << std::endl;
                continue;
            }
            return value;
        }
    }
};