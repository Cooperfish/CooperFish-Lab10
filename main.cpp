#include <iostream>
#include <fstream>
#include <string>
#include "validator.h"
#include "arithmetic.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: ./calc <filename>\n";
        return 1;
    }

    std::ifstream infile(argv[1]);
    if (!infile) {
        std::cerr << "Error: cannot open file " << argv[1] << "\n";
        return 1;
    }

    std::string num1, num2;
    while (infile >> num1 >> num2) {
        if (!isValidDouble(num1) || !isValidDouble(num2)) {
            std::cout << "Invalid number: " << num1 << " or " << num2 << "\n";
            continue;
        }
        std::string result = addStrings(num1, num2);
        std::cout << num1 << " + " << num2 << " = " << result << "\n";
    }

    return 0;
}
