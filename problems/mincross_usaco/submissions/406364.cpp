#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MAXN = 100005;
int nums, vec[2][MAXN], mp[2][MAXN], rv[2][MAXN];
ll fw[MAXN];
void update(int p, ll v){
	while (p <= nums){
		fw[p] += v;
		p += (p & (-p));
	}
}
ll query(int p){
	ll ans = 0;
	while (p){
		ans += fw[p];
		p -= (p & (-p));
	}
	return ans;
}
int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	cin >> nums;
	for (int k = 0; k < 2; k++){
		for (int i = 1; i <= nums; i++){
			cin >> vec[k][i];
			mp[k][vec[k][i]] = i;
		}
	}
	ll ans, init = 0, curr;
	for (int k = 0; k < 2; k++)
		for (int i = 1; i <= nums; i++)
			rv[k][i] = mp[1 - k][vec[k][i]];
	for (int i = nums; i >= 1; i--){
		init += query(rv[0][i] - 1);
		update(rv[0][i], 1);
	}
	ans = curr = init;
	for (int k = 0; k < 2; k++){
		curr = init;
		for (int i = nums; i >= 1; i--){
			curr -= nums - rv[k][i];
			curr += rv[k][i] - 1;
			ans = min(ans, curr);
		}
	}
	cout << ans;
}