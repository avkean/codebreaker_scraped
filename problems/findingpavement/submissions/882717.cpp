#include <iostream>
#include <string>

using namespace std;

int main() {
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int h, w;
    if (!(cin >> h >> w)) return 0;

    for (int i = 1; i <= h; i++) {
        for (int j = 1; j <= w; j++) {
            string breed;
            cin >> breed;
            if (breed == "pavement") {
                cout << i << " " << j << endl;
                return 0; // Found the target, exit early
            }
        }
    }

    return 0;
}
