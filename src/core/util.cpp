#include <iostream>
#include <string>
#include <cctype>
#include "../../include/util.h"
using namespace std;

// this function converts a string to lowercase and removes whitespace from both ends.
string toLowerCase(const string& input) {
    string result = "";
    int start = 0;
    int end = static_cast<int>(input.length()) - 1;
    while (start <= end && isspace(static_cast<unsigned char>(input[start]))) {
        start++;
    }
    while (end >= start && isspace(static_cast<unsigned char>(input[end]))) {
        end--;
    }
    for (int i = start; i <= end; i++) {
        result += static_cast<char>(tolower(static_cast<unsigned char>(input[i])));
    }
    return result;
}

// this function clamps a value between a minimum and maximum value.
int clampInt(int value, int minVal, int maxVal) {
    if (value < minVal) {
        return minVal;
    }
    if (value > maxVal) {
        return maxVal;
    }
    return value;
}

// this function parses a string to a positive integer, returning -1 for invalid input.
int parsePositiveInt(const string& str) {
    string cleaned = toLowerCase(str);
    if (cleaned.empty()) {
        return -1;
    }
    int value = 0;
    for (size_t i = 0; i < cleaned.length(); i++) {
        if (!isdigit(static_cast<unsigned char>(cleaned[i]))) {
            return -1;
        }
        value = value * 10 + (cleaned[i] - '0');
    }
    return value;
}

// this function simply prints a divider line.
void printDivider(char symbol, int length) {
    for (int i = 0; i < length; i++) {
        cout << symbol;
    }
    cout << endl;
}

