#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main(){
	ios::sync_with_stdio(0); cin.tie(0);
	
	int n; cin>>n;
	priority_queue<int, vector<int>, greater<int>> pq;
	
	int sum = 0;
	for(int i=0; i<n; i++){
		int x; cin>>x;
		sum += x;
		pq.push(x);
		if(sum < 0) sum -= pq.top(), pq.pop();
	}
	cout<<pq.size();
	
	return 0;
}