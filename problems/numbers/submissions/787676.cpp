#include<bits/stdc++.h>
using namespace std;

using ll = long long;

constexpr int MAXL = 18;

map<array<int, 6>, ll> memo_dp;

// how many are in LB..UB, note LB,UB need to be padded with leading 0s
ll dp(vector<int> &LB, vector<int> &UB, int pos, int last1, int last2, bool tightLow, bool tightHigh, bool started) {
    if (pos == UB.size()) {
        // started==0 (all 0 -> x=0) is also valid
        return 1;
    }

    auto ptr = memo_dp.find({pos, last1, last2, tightLow, tightHigh, started});
    if (ptr != memo_dp.end()) return ptr->second;

    int lb = (tightLow ? LB[pos] : 0), ub = (tightHigh ? UB[pos] : 9);
    ll res = 0;
    for (int d = lb; d <= ub; d++) {
        // invalid, if d == last1 (aa) or d==last2 (aba)
        if (d == last1 || d == last2) continue;
        // new state
        bool newStarted = (started || d != 0);
        int newLast1 = newStarted ? d : -1, newLast2 = newStarted ? last1 : -1;
        bool newTightLow = (tightLow && d == lb);
        bool newTightHigh = (tightHigh && d == ub);
        res += dp(LB, UB, pos+1, newLast1, newLast2, newTightLow, newTightHigh, newStarted);
    }

    memo_dp.insert({{pos, last1, last2, tightLow, tightHigh, started}, res});
    return res;
}

vector<int> toVectorPadded(string &x, int L = MAXL) {
    vector<int> v(L,0);
    for (int i = 0; i <= x.size()-1; i++) {
        v[L-1-i] = x[x.size()-1-i] - '0';
    }
    return v;
}

int main() {
    string a,b;cin>>a>>b;
    auto lb = toVectorPadded(a), ub = toVectorPadded(b);
    ll ans = dp(lb, ub, 0, -1, -1, true, true, false);
    cout<<ans<<endl;
}