#include "arithmetic.h"
#include <algorithm>
#include <string>

// Split into sign, integer, fraction
struct NumParts {
    bool negative;
    std::string integer;
    std::string fraction;
};

NumParts splitNumber(const std::string &s) {
    NumParts np;
    int start = 0;
    np.negative = false;
    if (s[start] == '+') start++;
    else if (s[start] == '-') { np.negative = true; start++; }

    size_t dot = s.find('.', start);
    if (dot == std::string::npos) {
        np.integer = s.substr(start);
        np.fraction = "";
    } else {
        np.integer = s.substr(start, dot - start);
        np.fraction = s.substr(dot + 1);
    }
    if (np.integer.empty()) np.integer = "0";
    return np;
}

// Pad both integer and fraction parts
void alignParts(NumParts &a, NumParts &b) {
    // pad integer
    int lenInt = std::max(a.integer.size(), b.integer.size());
    a.integer.insert(a.integer.begin(), lenInt - a.integer.size(), '0');
    b.integer.insert(b.integer.begin(), lenInt - b.integer.size(), '0');

    // pad fraction
    int lenFrac = std::max(a.fraction.size(), b.fraction.size());
    a.fraction.append(lenFrac - a.fraction.size(), '0');
    b.fraction.append(lenFrac - b.fraction.size(), '0');
}

// Compare absolute values
int compareAbs(const NumParts &a, const NumParts &b) {
    if (a.integer != b.integer) return (a.integer > b.integer) ? 1 : -1;
    if (a.fraction != b.fraction) return (a.fraction > b.fraction) ? 1 : -1;
    return 0;
}

// Add absolute values
std::string addAbs(const NumParts &a, const NumParts &b) {
    NumParts A = a, B = b;
    alignParts(A, B);

    int carry = 0;
    std::string fracRes;
    for (int i = (int)A.fraction.size() - 1; i >= 0; i--) {
        int sum = (A.fraction[i] - '0') + (B.fraction[i] - '0') + carry;
        carry = sum / 10;
        fracRes.push_back((sum % 10) + '0');
    }
    std::reverse(fracRes.begin(), fracRes.end());

    std::string intRes;
    for (int i = (int)A.integer.size() - 1; i >= 0; i--) {
        int sum = (A.integer[i] - '0') + (B.integer[i] - '0') + carry;
        carry = sum / 10;
        intRes.push_back((sum % 10) + '0');
    }
    if (carry) intRes.push_back(carry + '0');
    std::reverse(intRes.begin(), intRes.end());

    return intRes + (fracRes.empty() ? "" : "." + fracRes);
}

// Subtract absolute values (assumes |a| >= |b|)
std::string subAbs(const NumParts &a, const NumParts &b) {
    NumParts A = a, B = b;
    alignParts(A, B);

    int borrow = 0;
    std::string fracRes;
    for (int i = (int)A.fraction.size() - 1; i >= 0; i--) {
        int diff = (A.fraction[i] - '0') - (B.fraction[i] - '0') - borrow;
        if (diff < 0) { diff += 10; borrow = 1; } else borrow = 0;
        fracRes.push_back(diff + '0');
    }
    std::reverse(fracRes.begin(), fracRes.end());

    std::string intRes;
    for (int i = (int)A.integer.size() - 1; i >= 0; i--) {
        int diff = (A.integer[i] - '0') - (B.integer[i] - '0') - borrow;
        if (diff < 0) { diff += 10; borrow = 1; } else borrow = 0;
        intRes.push_back(diff + '0');
    }
    std::reverse(intRes.begin(), intRes.end());

    // strip leading zeros
    intRes.erase(0, intRes.find_first_not_of('0'));
    if (intRes.empty()) intRes = "0";

    return intRes + (fracRes.empty() ? "" : "." + fracRes);
}

std::string addStrings(const std::string &a, const std::string &b) {
    NumParts A = splitNumber(a);
    NumParts B = splitNumber(b);

    if (A.negative == B.negative) {
        std::string res = addAbs(A, B);
        if (A.negative) res = "-" + res;
        return res;
    } else {
        int cmp = compareAbs(A, B);
        if (cmp == 0) return "0";
        if (cmp > 0) {
            std::string res = subAbs(A, B);
            if (A.negative) res = "-" + res;
            return res;
        } else {
            std::string res = subAbs(B, A);
            if (B.negative) res = "-" + res;
            return res;
        }
    }
}
