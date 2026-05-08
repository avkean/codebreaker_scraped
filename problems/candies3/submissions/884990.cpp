#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        long long n, c, w;
        cin >> n >> c >> w;

        // Initial candies bought
        long long candies = n / c;
        long long wrappers = candies;

        // Exchange wrappers for more candies
        while (wrappers >= w) {
            long long newCandies = wrappers / w;
            candies += newCandies;
            wrappers = newCandies + (wrappers % w);
        }

        cout << candies << '\n';
    }

    return 0;
}