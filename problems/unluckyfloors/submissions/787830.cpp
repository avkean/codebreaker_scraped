#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
#ifdef LOCAL
#include <debug.hpp>
#else
#define dbg(...) false
#endif

const int MAX_L = 20;

const auto dp = [](){
	vector<vector<i64>> res(MAX_L + 1, vector<i64>(10, 0));
	for (int i = 0; i < 10; i++){
		res[1][i] = (i != 4);
	}
	for (int i = 2; i <= MAX_L; i++){
		for (int j = 0; j < 10; j++){
			if (j == 4){
				continue;
			}
			for (int k = 0; k < 10; k++){
				if (k == 4){
					continue;
				}
				if (j == 1 && k == 3){
					continue;
				}
				res[i][j] += res[i - 1][k];
			}
		}
	}
	for (int i = 0; i <= MAX_L; i++){
		dbg("dp[{}] = {}", i, res[i]);
	}
	return res;
}();

const auto pref = [](){
	vector<vector<i64>> res(MAX_L + 1, vector<i64>(10, 0));
	for (int i = 1; i <= MAX_L; i++){
		res[i][0] = dp[i][0];
		for (int j = 1; j < 10; j++){
			res[i][j] = dp[i][j] + res[i][j - 1];
		}
	}
	return res;
}();

bool valid(string s){
	for (int i = 0; i < s.size(); i++){
		if (s[i] == '4'){
			return false;
		}
		if (i + 1 < s.size() && s[i] == '1' && s[i + 1] == '3'){
			return false;
		}
	}
	return true;
}

void query1(string x){
	if (!valid(x)){
		cout << -1 << '\n';
		return;
	}
	x += '$';
	reverse(x.begin(), x.end());
	i64 res = 0;
	for (int i = 1; i < x.size(); i++){
		if (x[i] - '0'){
			res += pref[i][x[i] - '0' - 1];
		}
		if (x[i] - '0' >= 3 && i + 1 < x.size() && x[i + 1] == '1'){
			res -= dp[i][3];
		}
	}
	cout << res << '\n';
}

void query2(i64 x){
	string res;
	bool nonzero = false;
	bool one = false;
	for (int i = MAX_L; i >= 1; i--){
		for (int j = 9; j >= 0; j--){
			if (j == 0){
				if (nonzero){
					res += '0';
				}
				one = false;
				break;
			}
			if (one && j == 3){
				continue;
			}
			i64 cur = pref[i][j - 1] + nonzero - (j - 1 >= 3 && one ? dp[i][3] : 0) - 1;
			if (cur <= x){
				x -= cur;
				nonzero = true;
				res += char('0' + j);
				one = (j == 1);
				break;
			}
		}
	}
	while (!valid(to_string(stoll(res) - 1))){
		res = to_string(stoll(res) - 1);
	}
	cout << stoll(res) - 1 << '\n';
}

void solve(){
	int t;
	i64 x;
	cin >> t >> x;
	if (t == 1){
		query1(to_string(x));
	}
	else{
		query2(x);
	}
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tt;
    cin >> tt;
    while (tt--){
        solve();
    }
}

