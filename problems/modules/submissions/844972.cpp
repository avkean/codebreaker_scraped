#include <bits/stdc++.h>
using namespace std;

#define int long long
#define pi pair<int, int>
#define mp make_pair

#define fir first
#define sec second

const int inf = 1e18;
const int MAX = 1e6 + 3;

bool DEBUG = 1; 

struct Info {
	int s, e, c; 
};

bool comp(Info a, Info b) {
	if(a.e == b.e) return a.s > b.s;
	
	return a.e < b.e; 
}

int32_t main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	
	int n, k;
	cin >> n >> k;
	
	Info arr[n];
	for(int i = 0; i < n; i++) cin >> arr[i].s >> arr[i].e >> arr[i].c; 
	
	sort(arr, arr + n, comp); 
	
	pi end[n]; 
	for(int i = 0; i < n; i++) end[i] = mp(arr[i].e, i); 
	
	vector<array<int, 3>> start(n);
	for(int i = 0; i < n; i++) start[i] = {arr[i].s, arr[i].c, i}; 
	
	sort(start.begin(), start.end()); 
	
	//solve
	int dp[n];
	
	int l = 0, r = 1e9, ans = -1; 
	while(l <= r) {
		int mid = (l + r) / 2; 
	
		int ptr = 0, cost = 0, mx = -1; 
		for(int i = 0; i < n; i++) {
			while(end[ptr].fir <= start[i][0] - mid) {
				cost = max(cost, dp[end[ptr].sec]); 
				ptr++; 
			}
			
			dp[start[i][2]] = cost + start[i][1]; 
			mx = max(mx, dp[start[i][2]]); 
			
			if(mx >= k) break; 
		}
		
		if(mx >= k) {	
			ans = mid; 
			l = mid + 1; 
		}

		else r = mid - 1; 
	}
	
	cout << ans << '\n';
	
}