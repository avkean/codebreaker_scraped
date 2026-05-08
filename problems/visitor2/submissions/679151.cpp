#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
	ios::sync_with_stdio(0); cin.tie(0);
	int n, q; cin >> n >> q;
	ll c[n + 1], o[n + 1] = {0}, e[n + 1] = {0};
	for(int i = 1; i <= n; i++){
		cin >> c[i];
		o[i] = o[i - 1] + (c[i] % 2 ? c[i] : 0);
		e[i] = e[i - 1] + (c[i] % 2 ? 0 : c[i]);
	}
	while(q--){
		int x, l, r; cin >> x >> l >> r;
		if(x == 1)cout << o[r] - o[l - 1] << '\n';
		else if(x == 2)cout << e[r] - e[l - 1] << '\n';
		else {
			for(int i = l; i <= r; i++)c[i]--;
			for(int i = 1; i <= n; i++){
				o[i] = o[i - 1] + (c[i] % 2 ? c[i] : 0);
				e[i] = e[i - 1] + (c[i] % 2 ? 0 : c[i]);
			}
		}
	}
}