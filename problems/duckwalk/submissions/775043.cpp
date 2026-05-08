#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pll pair<int, int>
#define mp make_pair
#define pb push_back
#define f first
#define s second
#define endl '\n'
#define ld long double
#define sz(x) static_cast<int>((x).size())
#define i5 tuple<int,int,int,int,int>
#define all(x) x.begin(), x.end()
#define iii tuple<int,int,int>

signed main(){
	int n, v;cin>>n>>v;
	vector<pll> a(n), p(n);
	vector<int> lis;
	for(int i=0;i<n;i++){
		cin>>a[i].f>>a[i].s;
		p[i].f=-a[i].f+v*a[i].s;
		p[i].s=+a[i].f+v*a[i].s;
	}
	sort(p.begin(),p.end());
	lis.pb(0);
	for(int i=0;i<n;i++){
		if(p[i].f < 0 or p[i].s < 0) continue;
		int ind=upper_bound(all(lis), p[i].s)-lis.begin();
		if(ind >= sz(lis))lis.pb(p[i].s);
		else lis[ind]=p[i].s;
	}
	cout<<sz(lis)-1<<" ";
	lis.clear();
	for(int i=0;i<n;i++){
		int ind=upper_bound(all(lis), p[i].s)-lis.begin();
		if(ind >= sz(lis))lis.pb(p[i].s);
		else lis[ind]=p[i].s;
	}
	cout<<sz(lis);
}
