#include <bits/stdc++.h>
#define int long long
using namespace std;
const int maxn = 1e5 + 5;
int st[4*maxn+5];

void update(int id, int l, int r, int k, int val){
	if (l == r && l == k){
		st[id] = val;
		return;
	}
	int mid = (l + r)/2;
	if (k > mid) update(id*2+1, mid+1, r, k, val);
	else update(id*2, l, mid, k, val);
	st[id] = min(st[id*2], st[id*2+1]);
}

int get(int id, int l, int r, int ul, int ur){
	if (l > ur || r < ul) return INT_MAX;
	if (ul <= l && r <= ur) return st[id];
	int mid = (l + r)/2;
	return min(get(id*2, l, mid, ul, ur), get(id*2+1,mid+1, r, ul, ur));
}

signed main(){
	int n, q;
	cin >> n >> q;
	while(q--){
		int ti, a, b;
		cin >> ti >> a >> b;
		if (ti == 1){
			update(1, 1, n, a+1, b);
		}
		else{
			cout << get(1, 1, n, a+1, b+1) << endl;
		}
	}
}