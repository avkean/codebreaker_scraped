#include <bits/stdc++.h>
#include <bits/stdc++.h>
using namespace std;
#define f first
#define s second
#define pb push_back
#define ld long double
#define pll pair<int, int>
#define iii tuple<int,int,int>
#define int long long 

signed main(){
	int n,m;cin>>n>>m;
	vector<int> a(n+1, 0), b(n+1, 0), c(n+1, 0);
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=n;i++){
		cin>>b[i];
		c[i]=c[i-1]+a[i]-b[i];
	}
	set<int> s;
	for(int i=1;i<=n;i++)s.insert(i);
	vector<vector<int>> en(n+1);
	queue<pair<int,int>> q;
	for(int i=0;i<m;i++){
		int a,b;cin>>a>>b;
		a--;
		if(c[a] == 0 and c[b]==0){
			q.push({a, b});
		}
		en[b].pb(a);
		en[a].pb(b);
	}
	while(!q.empty()){
		auto [a, b] = q.front(); q.pop();
		assert(c[a] == 0 and c[b]==0);
		auto it = s.lower_bound(a);
		while(it!=s.end() and *it <= b){
			int l=*it;
			c[l]=0;
			for(auto r : en[l]){
				if(c[r]==0 and c[l]==0){
					q.push({min(l, r), max(l, r)});
				}
			}
			s.erase(it);
			it = s.lower_bound(a);
		}
	}
	for(int i=0;i<=n;i++){
		if(c[i]!=0){
			cout<<"NO";
			return 0;
		}
	}
	cout<<"YES";
}
