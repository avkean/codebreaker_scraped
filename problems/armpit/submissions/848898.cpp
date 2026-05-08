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
map<int,int>mp;int n;
vector<pii> v;
bool check(int p) {
	int i=0;
	while(i<n) {
		int l=i++;
		while(i<n && v[i].fi-v[i-1].fi<=p) i++;
		int r=i-1;
		rep(j,l,r) {
			if(!(l<=v[j].se && v[j].se <=r)) return 0;
		}
	}
	return 1;
}

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>n; v.resize(n);
    rep(i,0,n-1) {
		cin>>v[i].fi;
		v[i].se = i;
	}
    sort(v.begin(), v.end());
    int lo=0,hi=1e9; 
    int ans=0;
    while(lo<=hi) {
		int mi=(lo+hi)>>1;
		if(check(mi)) { ans=mi; hi=mi-1; }
		else lo = mi+1;
	}
	cout << ans;
    return 0;
}



