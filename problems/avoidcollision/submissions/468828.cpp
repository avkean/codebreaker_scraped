#include <bits/stdc++.h>
using namespace std;
#define int long long
const long long mod=1000000007;
int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int n,m,s,t;
	cin >> n >> m >> s >> t;
	vector<pair<int,long long> > adj[n+1];
	for(int i=0; i<m; i++){
		int a,b;
		long long c;
		cin >> a >> b >> c;
		adj[a].push_back({b,c});
		adj[b].push_back({a,c});
	}
	pair<long long,long long> d1[n+1],d2[n+1];
	for(int i=0; i<=n; i++){
		d1[i]=d2[i]={-1,0};
	}
	d1[0].second=d2[0].second=1;
	priority_queue<pair<long long,pair<int,int> >,vector<pair<long long,pair<int,int> > >,greater<pair<long long,pair<int,int> > > > pq;
	pq.push({0,{s,0}});
	while(!pq.empty()){
		long long a=pq.top().first;
		int b=pq.top().second.first,c=pq.top().second.second;
		pq.pop();
		if(d1[b].first!=-1){
			if(d1[b].first==a){
				d1[b].second+=d1[c].second;
				d1[b].second%=mod;
			}
			continue;
		}
		d1[b].first=a;
		d1[b].second=d1[c].second;
		for(pair<int,long long> i:adj[b]){
			if(d1[i.first].first==-1){
				pq.push({a+i.second,{i.first,b}});
			}
		}
	}
	pq.push({0,{t,0}});
	while(!pq.empty()){
		long long a=pq.top().first;
		int b=pq.top().second.first,c=pq.top().second.second;
		pq.pop();
		if(d2[b].first!=-1){
			if(d2[b].first==a){
				d2[b].second+=d2[c].second;
				d2[b].second%=mod;
			}
			continue;
		}
		d2[b].first=a;
		d2[b].second=d2[c].second;
		for(pair<int,long long> i:adj[b]){
			if(d2[i.first].first==-1){
				pq.push({a+i.second,{i.first,b}});
			}
		}
	}
	assert(d1[t].first==d2[s].first);
	//for(int i=1; i<=n; i++) cout << d1[i].first << ' ' << d1[i].second << '\n';
	long long ans=d1[t].second*d1[t].second%mod,td=d1[t].first;
	for(int i=1; i<=n; i++){
		if(d1[i].first*2ll==td&&d2[i].first*2ll==td){
			ans-=d1[i].second*d2[i].second%mod*d1[i].second%mod*d2[i].second%mod;
			if(ans<0) ans+=mod;
		}
		else{
			for(pair<int,long long> j:adj[i]){
				if(d1[i].first+j.second+d2[j.first].first!=td) continue;
				if(d1[i].first*2ll<td&&d2[j.first].first*2ll<td){
					ans-=d1[i].second*d2[j.first].second%mod*d1[i].second%mod*d2[j.first].second%mod;
					if(ans<0) ans+=mod;
				}
			}
		}
	}
	cout << ans;
}
