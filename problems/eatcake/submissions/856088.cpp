#include <bits/stdc++.h>
using namespace std;

#define int long long
const int MAXN=5005;
int a[MAXN];
int x, y;
int solve(int s, int e, int h) {
	if (s==e) return 0;
	int m = (s+e)/2;
	int small = 2e9;
    int idx = s;
	for (int i = s; i < e; i++) {
        if (a[i]-h < small) {
            small = a[i]-h;
            idx = i;
        }
	}
	//case 1: you take small numbwer
	int ans1 = small*x+solve(s,idx,h+small)+solve(idx+1,e,h+small);
	int ans2 = (e-s)*y;
	return min(ans1, ans2);
}

signed main() {
	int n; cin >> n;
	cin >> x >> y;
	for (int i = 0; i < n; i++) cin >> a[i];
	cout << solve(0,n,0);
}