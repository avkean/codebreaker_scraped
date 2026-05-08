#include <bits/stdc++.h>
using namespace std;
#define mp make_pair
#define int long long
#define pb push_back
#define f first
#define s second
#define ld long double
#define sz(x) static_cast<int>((x).size())
#define i5 tuple<int,int,int,int,int>
#define all(x) x.begin(), x.end()
#define iii tuple<int,int,int>
#define eb emplace_back
#define mt make_tuple
#define pll pair<int,int>

signed main(){
	int r,n;cin>>r>>n;
	vector<pair<int,int>> v(r); 
	vector<int> mn(r), mx(r);
	for(int i=0;i<r;i++){
		cin>>v[i].f>>v[i].s;
		mn[i]=min(v[i].f, v[i].s);
		mx[i]=max(v[i].f, v[i].s);
	}
	sort(all(mn));
	sort(all(mx));
	int hi=1e9, lo=0, ans=1, m;
	while(hi >= lo){
		m=(hi+lo)/2;
		int a=mn.end()-upper_bound(all(mn), m);
		int b=upper_bound(all(mx), m)-mx.begin();
		//printf("m %lld, a %lld, b %lld\n", m, a, b);
		if(a > b){
			ans=m+1;
			lo=m+1;
		}
		else hi=m-1;
	}
	int sum=0;
	for(int i=0;i<r;i++){
		//printf("v[i].f %lld, s %lld\n", v[i].f, v[i].s);
		sum += abs(v[i].f - ans) + abs(v[i].s - ans);
	}
	cout<<ans<<' '<<sum;
}
