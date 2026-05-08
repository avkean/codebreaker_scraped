#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
#ifdef LOCAL
#include <debug.hpp>
#else
#define dbg(...) false
#endif

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

	int n;
	cin >> n;
	string s;
	cin >> s;
	s += '0';
	vector<int> last(n+1, -1);
	i64 ans = 0;
	i64 cur = 0;
	int l = -1;
	for (int i = 0; i <= n; i++){
		if (s[i] == '1'){
			if (l == -1){
				l = i;
			}
		}
		else{
			if (l != -1){
				for (int j = l, len = 1; j < i; j++, len++){
					ans += (cur += j - last[len]);
					last[len] = i  - len;
				}
			}
			l = -1;
			ans += cur * (i < n);
		}
	}
	cout << ans << '\n';
}