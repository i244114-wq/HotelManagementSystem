#include "Utils.h"
#include <iostream>
#include <cstdlib>
#include <cstdio>

namespace Utils {

std::string trim(const std::string& s) {
    size_t a = 0, b = s.size();
    while (a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r' || s[a] == '\n')) a++;
    while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r' || s[b - 1] == '\n')) b--;
    return s.substr(a, b - a);
}

std::string toLower(std::string s) {
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] >= 'A' && s[i] <= 'Z') s[i] = char(s[i] - 'A' + 'a');
    return s;
}

bool containsIgnoreCase(const std::string& text, const std::string& part) {
    return toLower(text).find(toLower(part)) != std::string::npos;
}

std::string money(double amount) {
    char buf[64];
    long long paisa = (long long)(amount * 100 + (amount >= 0 ? 0.5 : -0.5));
    bool neg = paisa < 0;
    if (neg) paisa = -paisa;
    long long whole = paisa / 100;
    int frac = int(paisa % 100);
    std::string digits = std::to_string(whole), grouped;
    int cnt = 0;
    for (int i = int(digits.size()) - 1; i >= 0; i--) {
        grouped.insert(grouped.begin(), digits[i]);
        if (++cnt % 3 == 0 && i > 0) grouped.insert(grouped.begin(), ',');
    }
    std::snprintf(buf, sizeof(buf), "%s%s.%02d", neg ? "-Rs. " : "Rs. ", grouped.c_str(), frac);
    return buf;
}

std::string padRight(const std::string& s, int width) {
    if ((int)s.size() >= width) return s;
    return s + std::string(width - s.size(), ' ');
}

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::cout.flush();
    std::string line;
    if (!std::getline(std::cin, line)) {
        std::cout << "\n[Input ended] Goodbye!\n";
        std::exit(0);
    }
    return trim(line);
}

std::string readNonEmpty(const std::string& prompt) {
    while (true) {
        std::string s = readLine(prompt);
        if (!s.empty()) return s;
        std::cout << "  ! This field cannot be empty.\n";
    }
}

int readInt(const std::string& prompt, int minVal, int maxVal) {
    while (true) {
        std::string s = readLine(prompt);
        if (s.empty()) { std::cout << "  ! Please enter a number.\n"; continue; }
        char* end = nullptr;
        long v = std::strtol(s.c_str(), &end, 10);
        if (*end != '\0') { std::cout << "  ! '" << s << "' is not a whole number.\n"; continue; }
        if (v < minVal || v > maxVal) {
            std::cout << "  ! Please enter a number from " << minVal << " to " << maxVal << ".\n";
            continue;
        }
        return int(v);
    }
}

double readDouble(const std::string& prompt, double minVal, double maxVal) {
    while (true) {
        std::string s = readLine(prompt);
        if (s.empty()) { std::cout << "  ! Please enter a number.\n"; continue; }
        char* end = nullptr;
        double v = std::strtod(s.c_str(), &end);
        if (*end != '\0') { std::cout << "  ! '" << s << "' is not a number.\n"; continue; }
        if (v < minVal || v > maxVal) {
            std::cout << "  ! Please enter a value from " << minVal << " to " << maxVal << ".\n";
            continue;
        }
        return v;
    }
}

bool readYesNo(const std::string& prompt) {
    while (true) {
        std::string s = toLower(readLine(prompt + " (y/n): "));
        if (s == "y" || s == "yes") return true;
        if (s == "n" || s == "no") return false;
        std::cout << "  ! Please type y or n.\n";
    }
}

void pause() { readLine("\nPress Enter to continue..."); }

void printHeader(const std::string& title) {
    std::cout << "\n==================================================================\n";
    std::cout << "  " << title << "\n";
    std::cout << "==================================================================\n";
}

} // namespace Utils
