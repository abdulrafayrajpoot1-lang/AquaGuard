#ifndef AQUAGUARD_H
#define AQUAGUARD_H

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

const int HOURS = 24;
const int MAX_ACTIVITIES = 15;

struct Tank {
    double capacity;   // liters
    double level;      // current liters
    double pumpRate;   // liters filled per hour
};

struct Activity {
    string name;
    double liters;
    int hour;          // 0-23
    int priority;      // 1 = essential, 2 = important, 3 = optional
};

struct Summary {
    double pumpedIn;
    double totalUsed;
    double minLevel;
    int shortageHours;
    int runOutHour;    // -1 if the tank never runs empty
};

// ----- input.cpp (Member 2) -----
int readInt(const string& msg, int minV, int maxV);
double readDouble(const string& msg, double minV, double maxV);
void setWindow(bool* arr, int start, int end, bool value);
void inputWindows(bool* arr, const string& label, bool value);
void inputTank(Tank* t);
void inputActivities(Activity* acts, int* count);
void loadDemo(Tank* t, bool* waterOn, bool* powerOn, Activity* acts, int* count);

// ----- simulation.cpp (Member 1) -----
Summary simulate(const Tank* tank, const bool* waterOn, const bool* powerOn,
                 const Activity* acts, int count,
                 double* hourlyLevel, double* hourlyUsed);
void suggestImprovements(const Tank* tank, const bool* waterOn, const bool* powerOn,
                         Activity* acts, int count);

// ----- output.cpp (Member 2) -----
void printReport(const bool* waterOn, const bool* powerOn,
                 const double* hourlyLevel, const double* hourlyUsed);
void printSummary(const Summary& s);

#endif