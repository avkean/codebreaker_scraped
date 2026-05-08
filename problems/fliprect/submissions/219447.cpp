/*
#pragma GCC optimize("Ofast")
#pragma GCC target("avx2")
#pragma GCC optimize("unroll-loops")
*/
#include <bits/stdc++.h>
#define taskname "bai3"
#define int long long
#define all(x) x.begin(), x.end()
#define ll long long
#define ld long double
#define pb push_back
#define ff first
#define ss second
#define pii pair<int, int>
#define pll pair<ll, ll>
#define vi vector<int>
using namespace std;

const int mxN = 2e5 + 5;
const int base = 1e9 + 1;
const int mod = 1e9 + 7;
const ll oo = 1e18;

int w, h, a[2005][2005];
int b[2005][2005];

int calc(int idx) {
    stack<int> res;
    int top_val, maxx = 0, area = 0;
    int i = 1;
    while(i < h) {
        if(res.empty() || b[idx][res.top()] <= b[idx][i]) {
            res.push(i++);
        }
        else {
            top_val = b[idx][res.top()];
            res.pop(); area = (top_val + 1) * i;

            if(!res.empty()) {
                area = (top_val + 1) * (i - res.top());
            }

            maxx = max(maxx, area);
        }
    }

    while(!res.empty()) {
        top_val = b[idx][res.top()];
        res.pop(); area = (top_val + 1) * i;

        if(!res.empty()) {
            area = (top_val + 1) * (i - res.top());
        }

        maxx = max(maxx, area);
    }
    return maxx;
}

void solve() {
    cin >> w >> h;
    for(int i = 1; i <= w; ++i) {
        for(int j = 1; j <= h; ++j) {
            char c; cin >> c;
            if(c == '.') a[i][j] = 1;
            else a[i][j] = 0;
        }
    }

    for(int i = 1; i < w; ++i) {
        for(int j = 1; j < h; ++j) {
            int tmp = 0;
            tmp ^= a[i][j];
            tmp ^= a[i][j + 1];
            tmp ^= a[i + 1][j];
            tmp ^= a[i + 1][j + 1];
            b[i][j] = tmp ^ 1;
        }
    }

    int maxx = max({w, h, calc(1)});
    for(int i = 2; i < w; ++i) {
        for(int j = 1; j < h; ++j) {
            if(b[i][j]) b[i][j] += b[i - 1][j];
        }
        maxx = max(maxx, calc(i));
    }
    cout << maxx << endl;
}

signed main() {
#ifdef CDuongg
    freopen("bai3.inp", "r", stdin);
    freopen("bai3.out", "w", stdout);
    auto start = chrono::high_resolution_clock::now();
#endif

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1; //cin >> t;
    while(t--) solve();

#ifdef CDuongg
    auto end = chrono::high_resolution_clock::now();
    cout << "\n"; for(int i = 1; i <= 100; ++i) cout << '=';
    cout << "\nExecution time: " << chrono::duration_cast<chrono::milliseconds> (end - start).count() << "[ms]" << endl;
#endif

}