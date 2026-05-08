#include <bits/stdc++.h>
using namespace std;
#define int long long
#define vi vector<long long>
#define vvi vector<vector<long long>>
#define loop(i, a, b) for(long long i = (a); i<(b); i++)
#define pb push_back
typedef pair<long long,long long> pii;
#define fi first
#define se second

bool funisort(pii a, pii b){
	return a.fi + a.se < b.fi + b.se;
}
int32_t main(){
	int n; cin>>n;
	int tempx[n];
	loop(i, 0, n) cin>>tempx[i];
	vector<pii> gyms;
	loop(i, 0, n){
		int l; cin>>l;
		gyms.pb({tempx[i], l});
	}
	sort(gyms.begin(), gyms.end(), funisort);
	
	priority_queue<int> pq;
	int level = 0;
	loop(i, 0, n){
		if (level <= gyms[i].se){
			level+=gyms[i].fi;
			pq.push(gyms[i].fi);
		}
		else if(!pq.empty() && pq.top()>gyms[i].fi){
			level -= pq.top();pq.pop();
			level+=gyms[i].fi;
			pq.push(gyms[i].fi);
		}
	}
	cout<<pq.size();
}
	
