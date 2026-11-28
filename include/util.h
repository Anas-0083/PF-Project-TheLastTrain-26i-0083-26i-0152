#ifndef UTIL_H
#define UTIL_H
#include <string>
using namespace std;

// this part has the basic utilities such as converting inputs to lowercase, storing energy and time and printing a divider line
string toLowerCase(const string& str);
int clampInt(int value, int minVal, int maxVal);
int parsePositiveInt(const string& str);
void printDivider(char symbol, int length);

#endif