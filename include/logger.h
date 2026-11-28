#ifndef LOGGER_H
#define LOGGER_H
#include <string>
using namespace std;

// this part is for game logs and summary of your run
void initLogger();
void logEvent(const string& message);
bool writeGameSummary(const string& filepath);

#endif