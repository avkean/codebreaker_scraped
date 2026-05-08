#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define rep(i,s,n) for(int i=s;i<=n;i++)
#define vi vector<int>
#define pb push_back
#define pii pair<int,int>
#define eb emplace_back
#define fi first
#define se second
#define tup pair<int, pii>
const int N = 1e6+5;
int n,q, l[1000005], r[1000005], val[1000005];
inline void read(int & v) {
    v = 0;
    int neg = 0;
    char ch = getchar_unlocked();
    while (ch < '0' || ch > '9') {
        if (ch == '-') neg = 1;
        ch = getchar_unlocked();
    }
    while (ch >= '0' && ch <= '9') {
        v = (v << 3) + (v << 1) + ch - '0';
        ch = getchar_unlocked();
    }
    if (neg) v = -v;
}

vi par(N);//par[i]=smallest idx > i that is not assigned yet

int find(int a) {
	if(par[a]==a) return par[a];
	par[a] = find(par[a]);
	return par[a];
}
	
int main() {
    read(n);
    read(q);
    for (int i = 1; i <= q; ++i) {
        read(l[i]);
        read(r[i]);
        read(val[i]);
    }
    rep(i,1,n+1) par[i] = i;
    ll mx = LLONG_MIN, cur = 0;
	for(int i = q;i>0;i--) {
		int u = find(l[i]);
		while(u<=r[i]) {
		  cur+=val[i];
		  par[u] = find(u+1);
		  u = par[u];
		}
		mx = max(mx, cur);
	}
	cout << mx;
    return 0;
}
