#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Sword {
    int a, b;
};

// Sort descending by attack, then descending by defence
bool compareSwords(const Sword& s1, const Sword& s2) {
    if (s1.a != s2.a) return s1.a > s2.a;
    return s1.b > s2.b;
}

int main() {
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    vector<Sword> swords(n);
    for (int i = 0; i < n; i++) {
        cin >> swords[i].a >> swords[i].b;
    }

    sort(swords.begin(), swords.end(), compareSwords);

    int usefulCount = 0;
    int max_b = -1;

    for (int i = 0; i < n; i++) {
        // Since attack is decreasing, we only need to check if 
        // this sword's defence is better than all previous swords' defence.
        if (swords[i].b > max_b) {
            usefulCount++;
            max_b = swords[i].b;
        }
    }

    cout << usefulCount << endl;

    return 0;
}
