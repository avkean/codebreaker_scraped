#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
#define endl '\n'
#define endll cout << '\n'
#define sp ' '
// const int mod = 998244353;
struct Fenwick {
    int n;
    vector<int> s;
    Fenwick(int n = 0) : n(n), s(n + 1, 0) {}
    void build(const vector<int>& a) {
        s = a;
        for (int i = 1; i <= n; i++) {
            int j = i + (i & -i);
            if (j <= n)
                s[j] += s[i];
        }
    }
    // a[pos] += dif, where pos is in [1, n]
    void update(int pos, int dif) {
        for (; pos <= n; pos += pos & -pos)
            s[pos] += dif;
    }
    // sum of a[1...pos]
    int query(int pos) {
        int res = 0;
        for (; pos > 0; pos -= pos & -pos)
            res += s[pos];
        return res;
    }
};
const int mxn = 3e5+5;
int32_t main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<pair<ll,int>> inp(n);
    for(int i=0;i<n;i++){
        cin >> inp[i].first;
        inp[i].second = i;
    }
    sort(inp.begin(),inp.end());
    vector<int> arr(n);
    int idx = 1;
    arr[inp[0].second] = idx;
    for(int i = 1; i < n; i++){
        if(inp[i].first != inp[i-1].first){
            idx++;
        }
        arr[inp[i].second] = idx;
    }
    
    inp.clear();
    inp.shrink_to_fit();
    // for(int x : arr) cout << x << sp;
    // endll;
    ll ans = 0;
    Fenwick fwl(idx+1),fwr(idx+1);
    for(int i=1;i<n;i++) fwr.update(arr[i],1);
    fwl.update(arr[0],1);
    for(int i=1;i<n-1;i++){
        fwr.update(arr[i],-1);
        int l = fwl.query(arr[i]-1);
        int r = fwr.query(arr[i]-1);
        // cout << l << sp << r << endl;
        ans += (ll)l * (ll)r;
        fwl.update(arr[i],1);
    }
    cout << ans;
}
