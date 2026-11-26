// ============================================================================
//  Utils.h  -  small helpers for safe console input and text formatting
// ----------------------------------------------------------------------------
//  Every input is read as a whole line (std::getline) and then validated, so
//  typing letters where a number is expected never crashes or loops forever.
//  If input ends (Ctrl+D / Ctrl+Z, or a piped file finishes) the program
//  exits cleanly.
// ============================================================================
#ifndef UTILS_H
#define UTILS_H

#include <string>

namespace Utils {
    std::string trim(const std::string& s);
    std::string toLower(std::string s);
    bool        containsIgnoreCase(const std::string& text, const std::string& part);
    std::string money(double amount);                        // "Rs. 12,500.00"
    std::string padRight(const std::string& s, int width);

    std::string readLine(const std::string& prompt);
    std::string readNonEmpty(const std::string& prompt);
    int         readInt(const std::string& prompt, int minVal, int maxVal);
    double      readDouble(const std::string& prompt, double minVal, double maxVal);
    bool        readYesNo(const std::string& prompt);
    void        pause();
    void        printHeader(const std::string& title);
}

#endif
