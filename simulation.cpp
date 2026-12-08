#include "aquaguard.h"

// Core simulation: runs 24 hours and returns a summary
Summary simulate(const Tank* tank, const bool* waterOn, const bool* powerOn,
                 const Activity* acts, int count,
                 double* hourlyLevel, double* hourlyUsed) {
    double level = tank->level;
    Summary s = {0, 0, level, 0, -1};

    for (int h = 0; h < HOURS; h++) {
        // Pump works only when water supply AND power are both available
        if (waterOn[h] && powerOn[h]) {
            double before = level;
            level += tank->pumpRate;
            if (level > tank->capacity) level = tank->capacity;
            s.pumpedIn += level - before;
        }

        double used = 0;
        for (int i = 0; i < count; i++) {
            if ((acts + i)->hour == h) used += (acts + i)->liters;
        }
        hourlyUsed[h] = used;
        s.totalUsed += used;
        level -= used;

        if (level < 0) {
            level = 0;
            s.shortageHours++;
            if (s.runOutHour == -1) s.runOutHour = h;
        }
        hourlyLevel[h] = level;
        if (level < s.minLevel) s.minLevel = level;
    }
    return s;
}

// Smart suggestions: tries moving non-essential activities to pump hours
void suggestImprovements(const Tank* tank, const bool* waterOn, const bool* powerOn,
                         Activity* acts, int count) {
    double lvl[HOURS], used[HOURS];
    Summary base = simulate(tank, waterOn, powerOn, acts, count, lvl, used);

    cout << "\n------------- SMART SUGGESTIONS -------------\n";
    if (base.shortageHours == 0) {
        cout << "No shortage found. No changes needed.\n";
        return;
    }

    bool found = false;
    for (int i = 0; i < count; i++) {
        Activity* a = acts + i;
        if (a->priority == 1) continue;        // never move essential activities

        int originalHour = a->hour;
        int bestHour = originalHour;
        int bestShort = base.shortageHours;

        for (int h = 0; h < HOURS; h++) {
            if (!(waterOn[h] && powerOn[h])) continue;   // only hours when pump runs
            a->hour = h;
            Summary t = simulate(tank, waterOn, powerOn, acts, count, lvl, used);
            if (t.shortageHours < bestShort) {
                bestShort = t.shortageHours;
                bestHour = h;
            }
        }
        a->hour = originalHour;                // restore original hour

        if (bestHour != originalHour) {
            cout << "- Move \"" << a->name << "\" (" << a->liters << " L) from "
                 << originalHour << ":00 to " << bestHour << ":00 (pump is running)."
                 << " Shortage hours drop from " << base.shortageHours
                 << " to " << bestShort << ".\n";
            found = true;
        }
    }

    for (int i = 0; i < count; i++) {
        if ((acts + i)->priority == 3) {
            cout << "- Consider reducing or postponing optional: "
                 << (acts + i)->name << " (" << (acts + i)->liters << " L).\n";
            found = true;
        }
    }
    if (!found) cout << "No simple fix found. Try a bigger tank or less usage.\n";
}