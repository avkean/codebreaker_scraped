#include <bits/stdc++.h>
using namespace std;
using ii = pair<int,int>;
using ll = long long;
signed main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	int t;
	cin >> t;
	while(t--) {
		int n, k, l, bottom;
		ll ans = 0;
		cin >> n >> k >> l;
		bottom = k - l;
		int a[n], b[n];
		priority_queue<ii> A0, B0, A0B0, A0B1, A1B0;
		bool tookA[n], tookB[n];
		memset(tookA,0,sizeof(tookA));
		memset(tookB,0,sizeof(tookB));
		for(int i=0;i<n;i++) {
			cin >> a[i];
			A0.push({a[i],i});
		}
		for(int i=0;i<n;i++) {
			cin >> b[i];
			B0.push({b[i],i});
			A0B0.push({a[i]+b[i],i});
		}
		for(int i=0;i<k;i++) {
			pair<int,int> curMax = {-1,0};
			while(A0B0.size()&&(tookA[A0B0.top().second]||tookB[A0B0.top().second]))
				A0B0.pop();
			while(A0.size()&&tookA[A0.top().second])
				A0.pop();
			while(B0.size()&&tookB[B0.top().second])
				B0.pop();
			while(A1B0.size()&&(tookB[A1B0.top().second]||!tookA[A1B0.top().second]))
				A1B0.pop();
			while(A0B1.size()&&(tookA[A0B1.top().second]||!tookB[A0B1.top().second]))
				A0B1.pop();
			if(bottom)
				curMax = max(curMax,(A0.size()&&B0.size()?ii(A0.top().first+B0.top().first,0):ii(-1,-1)));
			curMax = max(curMax,(A0B0.size()?ii(A0B0.top().first,1):ii(-1,-1)));
			curMax = max(curMax,(A0.size()&&A1B0.size()?ii(A0.top().first+A1B0.top().first,2):ii(-1,-1)));
			curMax = max(curMax,(B0.size()&&A0B1.size()?ii(B0.top().first+A0B1.top().first,3):ii(-1,-1)));
			if(curMax.second == 1) {
				tookA[A0B0.top().second] = tookB[A0B0.top().second] = 1;
				ans += A0B0.top().first;
			} else if(curMax.second == 2) {
				bottom += tookB[A0.top().second];
				tookA[A0.top().second] = tookB[A1B0.top().second] = 1;
				ans += A0.top().first + A1B0.top().first;
				A1B0.push({b[A0.top().second],A0.top().second});
			} else if(curMax.second == 3) {
				bottom += tookA[B0.top().second];
				tookA[A0B1.top().second] = tookB[B0.top().second] = 1;
				ans += A0B1.top().first + B0.top().first;
				A0B1.push({a[B0.top().second],B0.top().second});
			} else {
				tookA[A0.top().second] = tookB[B0.top().second] = 1;
				ans += A0.top().first + B0.top().first;
				A1B0.push({b[A0.top().second],A0.top().second});
				A0B1.push({a[B0.top().second],B0.top().second});
				bottom--;
			}
		}
		cout << ans << "\n";
	}
}