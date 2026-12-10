#include "aquaguard.h"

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
