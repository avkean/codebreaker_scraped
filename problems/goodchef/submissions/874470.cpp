#include <bits/stdc++.h>
#pragma GCC optimize("O3,unroll-loops")
using namespace std;
typedef long long ll;
#define endl '\n'
const int mxn = 3e5+2;
priority_queue<int> pq[mxn];
int arr[mxn];
int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	int n,q;
	cin >> n >> q;
	int cnt = 0;
	ll sum = 0;
	while(q--){
		int t;
		cin >> t;
		if(t == 1){
			int x,y;
			cin >> x >> y;
			if(pq[x].empty())
				cnt++;
			if(y > arr[x]){
				sum += (ll)y-arr[x];
				arr[x] = y;
			}
			pq[x].emplace(y);
		}else{
			if(cnt < n){
				cout << -1 << endl;
				continue;
			}
			cout << sum << endl;
			sum = 0;
			cnt = 0;
			for(int i=0;i<n;i++){
				pq[i].pop();
				arr[i] = 0;
				if(pq[i].empty()) continue;
				int u = pq[i].top();
				sum += (ll)u;
				arr[i] = u;
				cnt++;
			}
		}
	}
}
