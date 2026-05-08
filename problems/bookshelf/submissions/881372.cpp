#include <cstdio>
#include <algorithm>

using namespace std;

// Simple hash table to save memory over unordered_map
const int TABLE_SIZE = 2000003; // Prime number > 1M
int keys[TABLE_SIZE];
int values[TABLE_SIZE];
bool occupied[TABLE_SIZE];

int get_pos(int id) {
    int h = (1LL * id * 13331) % TABLE_SIZE;
    while (occupied[h]) {
        if (keys[h] == id) return values[h];
        h = (h + 1) % TABLE_SIZE;
    }
    return -1;
}

void set_pos(int id, int pos) {
    int h = (1LL * id * 13331) % TABLE_SIZE;
    while (occupied[h]) {
        if (keys[h] == id) { values[h] = pos; return; }
        h = (h + 1) % TABLE_SIZE;
    }
    keys[h] = id;
    values[h] = pos;
    occupied[h] = true;
}

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;

    int L = 1000005, R = 1000004; // Start in the middle of a virtual range
    bool empty = true;

    while (t--) {
        int type, k;
        scanf("%d", &type);
        if (type == 1 || type == 2 || type == 5 || type == 6) scanf("%d", &k);

        if (type == 1) { // Left
            if (empty) { L = R = 1000000; empty = false; }
            else { L--; }
            set_pos(k, L);
        } else if (type == 2) { // Right
            if (empty) { L = R = 1000000; empty = false; }
            else { R++; }
            set_pos(k, R);
        } else if (type == 3) { // Pop Left
            L++; if (L > R) empty = true;
        } else if (type == 4) { // Pop Right
            R--; if (L > R) empty = true;
        } else if (type == 5) { // Dist from Left
            printf("%d\n", get_pos(k) - L + 1);
        } else if (type == 6) { // Dist from Right
            printf("%d\n", R - get_pos(k) + 1);
        }
    }
    return 0;
}
