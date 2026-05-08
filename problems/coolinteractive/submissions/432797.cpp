#include <bits/stdc++.h>
using namespace std;
#include "coolinteractive.h"
//#define int long long
#define pi pair<int, int>
#define pii pair<int, pi>
#define fi first
#define se second
#ifdef _WIN32
#define getchar_unlocked _getchar_nolock
#endif
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());


int ft[200005];
void upd(int p, int v){
	for(;p <= 200000; p += (p & -p))ft[p] += v;
}

int qry(int p){
	int res =0 ;
	for(;p;p-=(p & -p))res += ft[p];
	return res;
}

vector<int> guess(int n){
	for(int i = 0; i <= n + 4; i++)ft[i] = 0;
	vector <int> ans(n, 0);
	int a = query_min(0, 1), b = query_max(0, 1), c = query_min(0, 2), d = query_max(0, 2);
	if(a == c || a == d)ans[0] = a, ans[1] = b;
	else ans[0] = b, ans[1] = a;
	int cur = (ans[0] < ans[1] ? 0 : 1);
	int val = ans[cur];
	upd(1, 1);
	upd(2, 1);
	for(int i = 2; i < n; i++){
		int tmp = rng()%(n - i) + 1;
		int lo = 0, hi = n - 1, aa = n;
		while(lo <= hi){
			int mid = (lo + hi) >> 1;
			if(mid + 1 - qry(mid + 1) >= tmp)aa = mid, hi = mid - 1;
			else lo = mid + 1;
		}
		//aa--;
		upd(aa + 1, 1);
		//cerr << aa << '\n';
		int res = query_max(cur, aa);
		if(res != val)ans[aa] = res;
		else{
			val = query_min(cur, aa);
			cur = aa;
			ans[aa] = val;
		}
	}
	//for(auto i : ans)cout << i << ' ';
	//cout << '\n';
	return ans;
}
