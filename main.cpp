#include <iostream>
#include <string>
#include <fstream>
#include <algorithm>
#include <stdexcept>
#include "json.hpp"

// Use the nlohmann namespace for JSON parsing
using json = nlohmann::json;

// --- Big Number Arithmetic Functions ---

int compareBigInt(const std::string &num1, const std::string &num2) {
    if (num1.length() > num2.length()) return 1;
    if (num1.length() < num2.length()) return -1;
    if (num1 == num2) return 0;
    return num1 > num2 ? 1 : -1;
}

std::string bigIntAdd(const std::string &num1, const std::string &num2) {
    std::string sum = "";
    int i = num1.size() - 1, j = num2.size() - 1, carry = 0;

    while (i >= 0 || j >= 0 || carry) {
        int d1 = (i >= 0) ? num1[i--] - '0' : 0;
        int d2 = (j >= 0) ? num2[j--] - '0' : 0;
        int s = d1 + d2 + carry;
        sum += std::to_string(s % 10);
        carry = s / 10;
    }

    std::reverse(sum.begin(), sum.end());
    return sum;
}

std::string bigIntSubtract(const std::string &num1, const std::string &num2) {
    std::string diff = "";
    int i = num1.size() - 1, j = num2.size() - 1, borrow = 0;

    while (i >= 0) {
        int d1 = num1[i--] - '0';
        int d2 = (j >= 0) ? num2[j--] - '0' : 0;
        int sub = d1 - d2 - borrow;
        if (sub < 0) { sub += 10; borrow = 1; }
        else borrow = 0;
        diff += std::to_string(sub);
    }

    std::reverse(diff.begin(), diff.end());
    size_t pos = diff.find_first_not_of('0');
    return (pos != std::string::npos) ? diff.substr(pos) : "0";
}

std::string bigIntMultiplyByInt(const std::string &num, int multiplier) {
    if (multiplier == 0) return "0";
    if (multiplier == 1) return num;

    std::string result = "";
    int carry = 0;
    for (int i = num.size() - 1; i >= 0; --i) {
        int prod = (num[i] - '0') * multiplier + carry;
        result += (prod % 10 + '0');
        carry = prod / 10;
    }
    while (carry) {
        result += (carry % 10 + '0');
        carry /= 10;
    }
    std::reverse(result.begin(), result.end());
    return result;
}

// --- Value Decoding Function ---

int charToValue(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    throw std::invalid_argument("Invalid character in number value");
}

std::string convertBaseToDecimal(const std::string &value, int base) {
    std::string decimal = "0";
    for (char c : value) {
        int digit = charToValue(c);
        decimal = bigIntMultiplyByInt(decimal, base);
        decimal = bigIntAdd(decimal, std::to_string(digit));
    }
    return decimal;
}

// --- Main Logic ---

int main() {
    std::ifstream file("data.json");  // Read directly in OnlineGDB
    if (!file.is_open()) {
        std::cerr << "Cannot open data.json" << std::endl;
        return 1;
    }

    json data;
    try {
        file >> data;
    } catch (json::parse_error& e) {
        std::cerr << "JSON parse error: " << e.what() << std::endl;
        return 1;
    }

    try {
        // Decode first two points (x1=1, x2=2)
        int base1 = std::stoi(data["1"]["base"].get<std::string>());
        std::string value1 = data["1"]["value"].get<std::string>();
        std::string y1 = convertBaseToDecimal(value1, base1);

        int base2 = std::stoi(data["2"]["base"].get<std::string>());
        std::string value2 = data["2"]["value"].get<std::string>();
        std::string y2 = convertBaseToDecimal(value2, base2);

        std::cout << "Decoded y1: " << y1 << "\n";
        std::cout << "Decoded y2: " << y2 << "\n";

        // c = 2*y1 - y2
        std::string two_y1 = bigIntMultiplyByInt(y1, 2);
        std::string constant_c;
        if (compareBigInt(two_y1, y2) >= 0)
            constant_c = bigIntSubtract(two_y1, y2);
        else
            constant_c = "-" + bigIntSubtract(y2, two_y1);

        std::cout << "\n----------------------------------------\n";
        std::cout << "The calculated constant c is:\n" << constant_c << "\n";
        std::cout << "----------------------------------------\n";
    } catch (const std::exception &e) {
        std::cerr << "Error during calculation: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
