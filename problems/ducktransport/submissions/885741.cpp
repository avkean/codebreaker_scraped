#include <bits/stdc++.h>
using namespace std;

bool check(int mid, int N, int D) {
    int walk = N - D; // the number of ducks that need to walk
    int hours_needed = 0;

    for (int cur_house = 1; cur_house <= walk; cur_house++) {
        hours_needed += (cur_house + mid - 1) / mid;
    }

    return hours_needed <= D;
}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);

    int N, D; cin >> N >> D;

    int walk = N - D; // the number of ducks that need to walk

    if (walk <= 0) {
        cout << 0;
        return 0;
    }

    int low = 1, mid, high = 1000000, result = -1;

    while (low <= high) {
        mid = (low + high) / 2;

        if (check(mid, N, D)) {
            result = mid;
            high = mid - 1;
        }

        else {
            low = mid + 1;
        }
    }

    cout << result;
}