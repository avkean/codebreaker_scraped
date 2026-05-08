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

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n,k,cur=0,pos=0,neg=0;
    cin>>n>>k;
    vi v; v.pb(0);
    rep(i,0,n-1) {
		int u; cin>>u;
		if(u!=0) v.pb(u);
		if(u<0) neg++;
		else if(u>0) pos++;
		cur += u;
	}
	v.pb(k);
	sort(v.begin(), v.end(), [](int a, int b) {
		return abs(a) < abs(b);
	});
	
	int mx = cur;
	rep(i,1,(int)v.size()-1) {
		if(abs(v[i]) > k) break;
		cur += (abs(v[i]) - abs(v[i-1]))*(neg-pos);
		if(v[i]<0) neg--;
		else pos--;
		
		mx = max(mx, cur);
	}
	cout << mx;
    return 0;
}


