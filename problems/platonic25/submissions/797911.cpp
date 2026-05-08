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
#define i3 tuple<int,int,int>
#define all(x) x.begin(), x.end()
signed main(){
	int n,k;cin>>n>>k;
	int hi=1e12, lo=-1, m;
	vector<pll> v(n);
	for(int i=0;i<n;i++)cin>>v[i].f;
	for(int i=0;i<n;i++)cin>>v[i].s;
	auto cdiv=[&](int a, int b)->int{
		return a/b + (a%b==0?0:1);
	};
	while(hi > lo+1){
		m=(hi+lo)/2;
		vector<vector<pll>> todo(k+1);
		//printf("\nm is %lld\n", m);
		for(int i=0;i<n;i++){
			int req=cdiv(v[i].f+1, v[i].s);
			int neg=v[i].f - req * v[i].s;
			if(req + 1 <= k)todo[req+1].pb({neg, v[i].s});
			//printf("req+1 %lld, neg %lld\n", req+1, neg);
		}
		bool ok=true;
		int emp=2;
		for(int i=2;i<=k;i++){
			//printf("i is %lld\n", i);
			if(sz(todo[i]) > (i-emp+1)){
				ok=false;
				break;
			}
			while(!todo[i].empty() and emp <= i){
				auto [neg, minus] = todo[i].back();
				todo[i].pop_back();
				int cur=neg+(i-emp)*minus+m;
				if(cur < 0){
					ok=false;
					break;
				}
				int req=cdiv(cur+1, minus);
				//printf("req is %lld\n", req);
				neg=cur - req * minus;
				if(emp + req <= k)todo[emp+req].pb({neg, minus});
				emp++;
			}
			if(!todo[i].empty())ok=false;
			if(!ok)break;
		}
		if(ok)hi=m;
		else lo=m;
	}
	if(hi==1e12){
		cout<<-1;
	}
	else cout<<hi;
}
