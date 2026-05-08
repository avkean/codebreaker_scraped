#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<pair<int, int>> cards;

bool check(int mid, int n, int m, const vector<pair<int, int>>& cards) {
    // check if there exists at least m cards >= mid after flip
    int base = 0;
    int delta[n];
    for (int i = 0; i < n; i++) {
        if (cards[i].first >= mid) base++;
        // delta array: if flipping increases no of cards >= mid, put 1; else -1 or 0;
        delta[i] = (cards[i].second >= mid) - (cards[i].first >= mid);
    }
    if (base >= m) return true;
    // find max sum subarray of differences
    int curr = delta[0];
    int best = delta[0];
    for (int i = 1; i < n; i++) {
        curr = max(curr + delta[i], 0);
        best = max(curr, best);
    }
    return (base + best >= m);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    cards.resize(n);
    int mx = 0;

    for (int i = 0; i < n; i++) {
        cin >> cards[i].first >> cards[i].second;
        mx = max(max(cards[i].first, cards[i].second), mx);
    }

    int lo = 0;
    int hi = mx;
    int mid;

    while (lo <= hi) {
        mid = (lo + hi)/2;
        if (check(mid, n, m, cards)) lo = mid + 1;
        else hi = mid - 1;
    }
    cout << hi << '\n';
}
