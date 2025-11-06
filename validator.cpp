#include "validator.h"
#include <cctype>

bool isValidDouble(const std::string &s) {
    if (s.empty()) return false;
    int i = 0;
    if (s[i] == '+' || s[i] == '-') i++;
    bool hasDigits = false, hasDecimal = false;
    int digitsBefore = 0, digitsAfter = 0;

    for (; i < (int)s.size(); i++) {
        if (isdigit(s[i])) {
            hasDigits = true;
            if (!hasDecimal) digitsBefore++;
            else digitsAfter++;
        } else if (s[i] == '.') {
            if (hasDecimal) return false; // multiple decimals
            hasDecimal = true;
        } else {
            return false; // invalid char
        }
    }
    if (hasDecimal && (digitsBefore == 0 || digitsAfter == 0)) return false;
    return hasDigits;
}
