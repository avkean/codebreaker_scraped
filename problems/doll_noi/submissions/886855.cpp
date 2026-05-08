#include <bits/stdc++.h>
using namespace std;

#define int long long
const int MAXA = 5e5+5;
struct ufds {
    vector<int> rep, sz;
    int ans;
    ufds(int n) {
        rep.resize(n);
        sz.resize(n,1);
        for (int i = 0; i < n; i++) rep[i] = i;
        ans = 0;
    }
    int calc(int n) {
        return ((n+1)/2);
    }
    int find(int a) {
        if (a == rep[a]) return a;
        return rep[a] = find(rep[a]);
    }
    void merge(int a, int b) {
        a = find(a); b = find(b);  //find representative
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a,b);
        ans -= calc(sz[a]);
        ans -= calc(sz[b]);
        sz[a] += sz[b];
        ans += calc(sz[a]);
        rep[b] = a;
    }
};

int32_t main() {
	// your code goes here
    int n; cin >> n;
    vector<bool> doll(MAXA, false);
    ufds dsu(MAXA);
    while (n--) {
        int a; cin >> a;
        if (doll[a]) {cout << dsu.ans << ' '; continue;}
        doll[a] = true;
        dsu.ans++;
        if (a and doll[a-1]) dsu.merge(a, a-1);
        if (doll[a+1]) dsu.merge(a,a+1);
        cout << dsu.ans << ' ';
    }
    cout << endl;
}
