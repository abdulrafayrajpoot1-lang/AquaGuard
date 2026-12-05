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

// ---------- Safe input helpers ----------
int readInt(const string& msg, int minV, int maxV) {
    int v;
    while (true) {
        cout << msg;
        if (cin >> v && v >= minV && v <= maxV) return v;
        cout << "Invalid input. Enter a number between " << minV << " and " << maxV << ".\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

double readDouble(const string& msg, double minV, double maxV) {
    double v;
    while (true) {
        cout << msg;
        if (cin >> v && v >= minV && v <= maxV) return v;
        cout << "Invalid input. Enter a number between " << minV << " and " << maxV << ".\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

// ---------- Array helpers (pointers) ----------
void setWindow(bool* arr, int start, int end, bool value) {
    for (int h = start; h < end; h++) {
        *(arr + h) = value;
    }
}

void inputWindows(bool* arr, const string& label, bool value) {
    int n = readInt("How many " + label + " windows? (0-5): ", 0, 5);
    for (int h = 0; h < HOURS; h++) arr[h] = !value;   // reset first
    for (int i = 0; i < n; i++) {
        cout << label << " window " << i + 1 << ":\n";
        int s = readInt("  Start hour (0-23): ", 0, 23);
        int e = readInt("  End hour (" + to_string(s + 1) + "-24): ", s + 1, 24);
        setWindow(arr, s, e, value);
    }
    cout << "Saved.\n";
}

// ---------- Input functions ----------
void inputTank(Tank* t) {
    t->capacity = readDouble("Tank capacity in liters (1-100000): ", 1, 100000);
    t->level    = readDouble("Current water level in liters (0-" + to_string((int)t->capacity) + "): ", 0, t->capacity);
    t->pumpRate = readDouble("Pump fill rate in liters/hour (1-10000): ", 1, 10000);
    cout << "Tank details saved.\n";
}

void inputActivities(Activity* acts, int* count) {
    *count = readInt("How many activities? (1-" + to_string(MAX_ACTIVITIES) + "): ", 1, MAX_ACTIVITIES);
    for (int i = 0; i < *count; i++) {
        Activity* a = acts + i;
        cout << "\nActivity " << i + 1 << ":\n";
        cout << "  Name (one word, e.g. Laundry): ";
        cin >> a->name;
        a->liters   = readDouble("  Liters used (1-5000): ", 1, 5000);
        a->hour     = readInt("  Hour of day (0-23): ", 0, 23);
        a->priority = readInt("  Priority (1=essential, 2=important, 3=optional): ", 1, 3);
    }
    cout << "Activities saved.\n";
}

void loadDemo(Tank* t, bool* waterOn, bool* powerOn, Activity* acts, int* count) {
    *t = {1000, 300, 150};
    setWindow(waterOn, 0, HOURS, false);
    setWindow(powerOn, 0, HOURS, true);
    setWindow(waterOn, 6, 9, true);
    setWindow(waterOn, 18, 20, true);
    setWindow(powerOn, 14, 17, false);
    setWindow(powerOn, 21, 23, false);
    Activity demo[6] = {
        {"Bathing", 120, 7, 2}, {"Cooking", 60, 8, 1}, {"Laundry", 200, 14, 3},
        {"Dishes", 150, 15, 2}, {"Cleaning", 120, 16, 3}, {"Washroom", 230, 17, 1}
    };
    for (int i = 0; i < 6; i++) acts[i] = demo[i];
    *count = 6;
    cout << "Demo data loaded.\n";
}

// ---------- Core simulation ----------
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

// ---------- Output ----------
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

// ---------- Smart suggestions (pointers) ----------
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
            if (!(waterOn[h] && powerOn[h])) continue;   // try only hours when pump runs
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

// ---------- Main menu ----------
int main() {
    Tank tank = {1000, 600, 150};
    bool waterOn[HOURS];
    bool powerOn[HOURS];
    setWindow(waterOn, 0, HOURS, false);
    setWindow(powerOn, 0, HOURS, true);
    Activity acts[MAX_ACTIVITIES];
    int actCount = 0;
    double hourlyLevel[HOURS], hourlyUsed[HOURS];

    int choice;
    do {
        cout << "\n=========== AquaGuard ===========\n";
        cout << " Smart Water Tank Survival Planner\n";
        cout << "=================================\n";
        cout << "1. Enter tank details\n";
        cout << "2. Enter water supply hours\n";
        cout << "3. Enter power cut (load-shedding) hours\n";
        cout << "4. Enter daily activities\n";
        cout << "5. Run 24-hour simulation\n";
        cout << "6. Show smart suggestions\n";
        cout << "7. Load demo data\n";
        cout << "8. Exit\n";
        choice = readInt("Enter choice: ", 1, 8);

        switch (choice) {
            case 1: inputTank(&tank); break;
            case 2: inputWindows(waterOn, "water supply", true); break;
            case 3: inputWindows(powerOn, "power cut", false); break;
            case 4: inputActivities(acts, &actCount); break;
            case 5: {
                Summary s = simulate(&tank, waterOn, powerOn, acts, actCount,
                                     hourlyLevel, hourlyUsed);
                printReport(waterOn, powerOn, hourlyLevel, hourlyUsed);
                printSummary(s);
                break;
            }
            case 6: suggestImprovements(&tank, waterOn, powerOn, acts, actCount); break;
            case 7: loadDemo(&tank, waterOn, powerOn, acts, &actCount); break;
            case 8: cout << "Goodbye! Stay hydrated.\n"; break;
        }
    } while (choice != 8);

    return 0;
}