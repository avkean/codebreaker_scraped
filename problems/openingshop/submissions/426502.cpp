#include <bits/stdc++.h>
using namespace std;

#define int long long
#define pii pair<int, int>
#define fi first
#define se second

int32_t main(){
	int n, q, r, a, res=0, p=0;
	cin>>n>>q>>r;
	vector<pii> vect(n);
	vector<int> ans(n+1, 0);
	for (int i=0; i<n; ++i)cin>>vect[i].se>>vect[i].fi;
	sort(vect.begin(), vect.end(), greater<pii>());
	priority_queue<int> pq;
	priority_queue<int, vector<int>, greater<int> > take;
	for (int i=n-1; i>=0; --i){
		while (p<n&&vect[p].fi>=i)pq.push(vect[p++].se);
		if (!pq.empty()){
			res+=pq.top();
			take.push(pq.top());
			pq.pop();
		}
		else take.push(0);
	}
	ans[n]=res;
	for (int i=n-1; i>=0; --i){
		res-=take.top();
		take.pop();
		ans[i]=res;
	}
	while (q--){
		cin>>a;
		cout<<ans[min(a, n)]-a*r<<"\n";
	}
}