#include "aquaguard.h"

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
