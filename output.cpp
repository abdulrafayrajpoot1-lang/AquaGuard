#include "aquaguard.h"

void printReport(const bool* waterOn, const bool* powerOn,
                 const double* hourlyLevel, const double* hourlyUsed) {
    cout << fixed << setprecision(1);
    cout << "\nHour   Water  Power  Used(L)  Level(L)\n";
    cout << "----------------------------------------\n";
    for (int h = 0; h < HOURS; h++) {
        cout << setw(2) << h << ":00  "
             << setw(5) << (waterOn[h] ? "ON" : "OFF") << "  "
             << setw(5) << (powerOn[h] ? "ON" : "CUT") << "  "
             << setw(7) << hourlyUsed[h] << "  "
             << setw(8) << hourlyLevel[h] << "\n";
    }
}

void printSummary(const Summary& s) {
    cout << "\n-------------- DAILY SUMMARY ---------------\n";
    cout << "Total water pumped in : " << s.pumpedIn << " L\n";
    cout << "Total water needed    : " << s.totalUsed << " L\n";
    cout << "Minimum tank level    : " << s.minLevel << " L\n";
    cout << "Shortage hours        : " << s.shortageHours << "\n";
    if (s.runOutHour != -1) {
        cout << "*** WARNING: Tank runs EMPTY at " << s.runOutHour << ":00 ***\n";
        cout << "Status                : AT RISK\n";
    } else {
        cout << "Status                : SAFE (tank lasts the whole day)\n";
    }
}