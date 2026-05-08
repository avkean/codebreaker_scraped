#include <bits/stdc++.h>
using namespace std;
#define int long long
const int mod = 1e9 + 7;
int val[500005], par[500005], sz[500005], lst[500005];
int n,m,h;
inline int conv(int x, int y){
	return (x-1)*m + y;
}
int getr(int x){
	if(par[x] == x)return x;
	else return par[x] = getr(par[x]);
}
void merge(int a, int b, int c){
	a = getr(a); b = getr(b);
	if(a == b)return;
	par[b] = a;
	val[a] += c - lst[a];
	val[b] += c-  lst[b];
	val[a] *= val[b];
	val[a] %= mod;
	lst[a] = c;
}
vector<pair<int, tuple<int, int, int> > > v;
main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin >> n >> m >> h;
	for(int i=1;i<=n*m;i++)lst[i] = -1, par[i] = i, sz[i] = 1, val[i] = 0;
	for(int i=1;i<=n;i++){
		for(int j=1;j<m;j++){
			int x; cin >> x;
			v.push_back({x, {0, i, j}});
		}
	}
	for(int i=1;i<n;i++){
		for(int j=1;j<=m;j++){
			int x; cin >> x;
			v.push_back({x, {1,i,j}});
		}
	}
	sort(v.begin(), v.end());
	for(auto i : v){
		int x = i.first;
		int a = get<0>(i.second), b = get<1>(i.second), c = get<2>(i.second);
		if(a)merge(conv(b, c),conv(b+1,c), x);
		else merge(conv(b,c), conv(b,c+1), x); 
	}
	cout << (val[getr(1)] + h - lst[getr(1)])%mod << '\n';
}