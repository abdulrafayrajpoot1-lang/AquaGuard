#include "aquaguard.h"

int main() {
    Tank tank = {1000, 300, 150};
    bool waterOn[HOURS] = {false};
    bool powerOn[HOURS];
    for (int h = 0; h < HOURS; h++) powerOn[h] = true;

    for (int h = 6; h < 9; h++)   waterOn[h] = true;   // water 06:00-09:00
    for (int h = 18; h < 20; h++) waterOn[h] = true;   // water 18:00-20:00
    for (int h = 14; h < 17; h++) powerOn[h] = false;  // power cut 14:00-17:00
    for (int h = 21; h < 23; h++) powerOn[h] = false;  // power cut 21:00-23:00

    Activity acts[6] = {
        {"Bathing", 120, 7, 2}, {"Cooking", 60, 8, 1}, {"Laundry", 200, 14, 3},
        {"Dishes", 150, 15, 2}, {"Cleaning", 120, 16, 3}, {"Washroom", 230, 17, 1}
    };

    double lvl[HOURS], used[HOURS];
    Summary s = simulate(&tank, waterOn, powerOn, acts, 6, lvl, used);

    return 0;
}
