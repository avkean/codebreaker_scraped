#include <bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i,s,n) for(int i=s;i<=n;i++)
#define vi vector<int>
#define pb push_back
#define pii pair<int,int>
#define eb emplace_back
#define fi first
#define se second
#define tup pair<int, pii>
#ifdef _WIN32
#define getchar_unlocked getchar
#endif
inline int read() {
    int v = 0;
    char ch = getchar_unlocked();
    while ((ch & 16) == 0) ch = getchar_unlocked();
    while (ch & 16){
        v = (v * 10) + (ch & 15);
        ch = getchar_unlocked();
    }
    return v;
}

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n=read(), k=read();
    vector<vi> v(k+5);
    rep(i,0,n-1) {
		int a=read();
		v[a].pb(i);
	}
	vi mx(k+5,-1), mn(k+5,LLONG_MAX);
	rep(i,1,k) {
		if(v[i].empty()) {
			mx[i]=mx[i-1];
		} else mx[i] = max(mx[i-1],v[i].back());
	}
	for(int i=k;i>0;i--) {
		if(v[i].empty()) {
			mn[i]=mn[i+1];
		} else mn[i]=min(mn[i+1],v[i].front());
	}
	int idx1=1, idx2=k;
	rep(i,1,k) {
		if(v[i].empty() || v[i].front()>mx[i-1]) idx1=i;
		else break;
	}
	for(int i=k;i>0;i--) {
		if(v[i].empty()||v[i].back()<mn[i+1]) idx2=i;
		else break;
	}	
	int l = min(k,idx1+1), r=max(1LL,idx2-1);
	int ans=0;
	for(int i=l;i>=1;i--) {
		int le = max(i,r), ri=k;
		int u = ri;
		while(le <= ri) {
			int mi = (le+ri)>>1;
			if(mx[i-1]<=mn[mi+1])u=mi,ri=mi-1;
			else le=mi+1;
		}
		ans += k+1-u;
	}	
	cout << ans;
    return 0;
}
