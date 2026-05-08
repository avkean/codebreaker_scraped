#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef long double ld;
const int MAXN = 1005;
const ll mod = 1e9 + 7;
constexpr ld pi = 4 * atan(1);
ll p2[MAXN];
int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	int nums; cin >> nums;
	p2[0] = 1;
	for (int i = 1; i <= nums; i++) p2[i] = p2[i - 1] * 2 % mod;
	vector<pair<int, int>> vec(nums);
	for (int i = 0; i < nums; i++){
		int x, y; cin >> x >> y;
		vec[i] = {x, y};
	}
	ll ans = 0;
	for (int i = 0; i < nums; i++){
		int x, y; tie(x, y) = vec[i];
		ans = (ans + p2[nums] - 1) % mod;
		vector<ld> av;
		for (int j = 0; j < nums; j++){
			if (j == i) continue;
			int x2, y2; tie(x2, y2) = vec[j];
			ld o = abs(y2 - y), a = abs(x2 - x), h = sqrt(o * o + a * a), alp = asin(o / h), ang;
			if (y2 >= y){
				if (x2 >= x) ang = alp;
				else ang = pi - alp;
			}
			else{
				if (x2 < x) ang = pi + alp;
				else ang = pi * 2 - alp;
			}
			av.push_back(ang);
		}
		sort(av.begin(), av.end());
		int asz = nums - 1;
		if (asz == 0) continue;
		for (int j = 0, ind = 1 % asz; j < asz; j++){
			while (ind != j && fmod(av[ind] + pi * 2 - av[j], pi * 2) < pi) ind = (ind + 1) % asz;
			int rem = (ind + asz - j - 1) % asz;
			ans = (ans + mod - p2[rem]) % mod;
		}
	}
	cout << ans;
}