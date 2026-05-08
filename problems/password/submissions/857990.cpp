#include <bits/stdc++.h>

using namespace std;

#define int long long

int n,k;

inline int ball(int c, int a){

	if(c >= a) return c-a;	else return c+k+1-a;

	

}

inline int dall(int a, int b) {

  if(b>=a) return b-a;

  return b - a + k + 1;

  

}

int32_t main(){

	ios_base::sync_with_stdio(0);cin.tie(0);

	

	cin>>n>>k;

	int m = k+1;

	vector<pair<int,int>> v(n);

	for(auto& c : v)cin>>c.first;

	int abcdefg = 1;

	for(auto& c : v){

		int a; cin>>a;

		c.first = ball(a,c.first);

		c.second = abcdefg++;

	}

	

	vector<int> diff(n+1);

	diff[0] = v[0].first;

	for(int x = 1; x < n ; ++x){

	  diff[x] = dall(v[x-1].first,v[x].first);

	}

	diff[n] = dall(v[n-1].first,0);

	int curh = 0;

	priority_queue<int, vector<int>, greater<int>> pq; 

	for(int x = 0; x <= n; ++x){ 

	    curh += diff[x];

	    pq.push(diff[x]); 

	    if(pq.size() > curh/m){

	        pq.pop();

	    }

	}

	int saved = 0;

	while(!pq.empty()){

	    saved += pq.top();

	    pq.pop();

	}

	

	int ans = curh - saved;

	cout<<ans;

	

	return 0;

}