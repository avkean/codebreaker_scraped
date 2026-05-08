#include <bits/stdc++.h>
using namespace std;
#define int long long
#define double long double
#define INF 1000000000000000000
#define MOD 998244353

struct line {
    int m, c;
    line(int _m, int _c) {
        m = _m; c = _c;
    }
    double isect(line l) {
        return (l.c-c)*1.0/(m-l.m);
    }
    int get(int x) {
        return m*x+c;
    }
};

struct ch {
    deque<line> dq;
    void insert(line l) {
        while(dq.size() > 1) {
            int s = dq.size();
            if(dq[s-1].isect(l) < dq[s-2].isect(l)) dq.pop_back();
            else break;
        }
        dq.push_back(l);
    }
    int query(int x) {
        while(dq.size() > 1) {
            if(dq[0].get(x) >= dq[1].get(x)) dq.pop_front();
            else break;
        }
        return dq[0].get(x);
    }
} ch;

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int n, k;
    cin >> n >> k;
    pair<int, int> a[n+1];
    for(int i = 1; i <= n; i++) cin >> a[i].first >> a[i].second;
    sort(a+1, a+n+1);
    a[0] = {0, 0};
    int pc[n+1], pch[n+1], dp[n+1];
    dp[0] = pc[0] = pch[0] = 0;
    for(int i = 1; i <= n; i++) {
        pc[i] = pc[i-1] + a[i].second;
        pch[i] = pch[i-1] + a[i].first*a[i].second;
    }
    ch.insert(line(0, 0));
    for(int i = 1; i <= n; i++) {
        dp[i] = a[i].first*pc[i]-pch[i]+k + ch.query(a[i].first);
        ch.insert(line(-pc[i], pch[i]+dp[i]));
    }
    cout << dp[n] << '\n';
}
