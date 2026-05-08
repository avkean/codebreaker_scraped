#include <bits/stdc++.h>
using namespace std;
#define int long long 

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	int N,K;
	cin >> N >> K;
	
	priority_queue<int, vector<int>, greater<int>> pq;
	
	for(int i=0;i<N;i++){
		int x;
		cin >> x;
		
		pq.push(x);
		if(pq.size() > K)
			pq.pop();
		
		if(i >= K - 1)
		cout << pq.top() << "\n";
		
	}
	
	
	return 0;
}
