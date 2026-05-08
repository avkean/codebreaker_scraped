#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, h;
    cin >> n >> h;

    vector<int> cnt(h, 0);
    vector<int> freq(n + 2, 0);

    freq[0] = h; // initially all holes empty

    int current_max = 0;

    while (n--) {
        int type;
        long long p;
        cin >> type >> p;

        int hole = p % h;

        if (type == 1) { // enter
            int old = cnt[hole];
            cnt[hole]++;

            freq[old]--;
            freq[old + 1]++;

            current_max = max(current_max, old + 1);
        } else { // leave
            int old = cnt[hole];
            cnt[hole]--;

            freq[old]--;
            freq[old - 1]++;

            while (current_max > 0 && freq[current_max] == 0) {
                current_max--;
            }
        }

        cout << current_max << '\n';
    }

    return 0;
}