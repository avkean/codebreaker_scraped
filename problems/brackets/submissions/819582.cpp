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
	vector<i64> v(n);
	for (int i = 0; i < n; i++){
		cin >> v[i];
	}
	priority_queue<i64> open;
	priority_queue<i64, vector<i64>, greater<i64>> close;
	i64 ans = 0;
	for (int i = 0; i < n; i++){
		if (s[i] == '('){
			open.push(v[i]);
		}
		else{
			i64 best = 0;
			int opt = 0;
			if (open.size() && open.top() + v[i] > best){
				best = open.top() + v[i];
				opt = 1;
			}
			if (close.size() && v[i] - close.top() > best){
				best = v[i] - close.top();
				opt = 2;
			}
			if (opt == 1){
				open.pop();
				close.push(v[i]);
				ans += best;
			}
			else if (opt == 2){
				close.pop();
				close.push(v[i]);
				ans += best;
			}
		}
	}
	cout << ans << '\n';
}

