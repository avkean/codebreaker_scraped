#include <bits/stdc++.h>
using namespace std;

typedef pair<int, int> pii;
#define fi first
#define se second

const int MAXN = 200005, INF = 1128481603;
int tv[4*MAXN], fw[MAXN], sw[MAXN], p[MAXN];
pii t[MAXN], a[MAXN];
int n, k;

void update(int tx, int tl, int tr, int x, int v){
	if(tl == tr){
		tv[tx] = v;
		return;
	}
	int tm = (tl+tr)/2;
	if(x <= tm){
		update(tx*2, tl, tm, x, v);
	}else{
		update(tx*2+1, tm+1, tr, x, v);
	}
	tv[tx] = max(tv[tx*2], tv[tx*2+1]);
}

int bs(int tx, int tl, int tr, int l){
	// last guy such that guy >= l
	if(tl == tr){
		if(tv[tx] >= l){
			return tl;
		}else{
			return -1;
		}
	}
	int tm = (tl+tr)/2;
	if(tv[tx*2+1] >= l){
		return bs(tx*2+1, tm+1, tr, l);
	}else{
		return bs(tx*2, tl, tm, l);
	}
}

#define lsb(x) ((x) & (-x))

void update(int x, int v){
	x = k-x;
	while(x<=k){
		fw[x] += v;
		x += lsb(x);
	}
}

int query(int x){
	if(x == -1) x = 0;
	x = k-x;
	int ret = 0;
	while(x){
		ret += fw[x];
		x -= lsb(x);
	}
	return ret;
}

int main(){
	cin.tie(0); ios_base::sync_with_stdio(0);
	memset(tv, -1, sizeof(tv));
	cerr << tv[0] << '\n';
	cin >> n >> k;
	for(int i=0; i<n; i++){
		cin >> a[i].fi >> a[i].se;
	}
	sort(a, a+n, [](const pii& a, const pii& b){
		return max(a.fi, a.se) < max(b.fi, b.se);
	});
	for(int i=0; i<k; i++){
		cin >> t[i].fi;
		t[i].se = i;
	}
	sort(t, t+k);
	auto pt = t;
	for(int i=0; i<n; i++){
		if(a[i].fi > a[i].se){
			swap(a[i].fi, a[i].se);
		}
		else{
			sw[i]++;
		}
		while(pt != t+k && pt->fi < a[i].se){
			update(1, 0, k, pt->se, pt->fi);
			pt++;
		}
		p[i] = bs(1, 0, k, a[i].fi); // last j such that a[i] <= t[j] < b[i]
	}
	pt = t+k-1;
	long long ans = 0;
	for(int i=n-1; i>=0; i--){
		while(pt != t-1 && pt->fi >= a[i].se){
			update(pt->se, 1);
			pt--;
		}
		int csw = 0;
		if(p[i] == -1){
			csw = sw[i];
		}
		csw += query(p[i]);
		ans += (csw % 2) ? a[i].fi : a[i].se;
	}
	cout << ans;
	return 0;
}
