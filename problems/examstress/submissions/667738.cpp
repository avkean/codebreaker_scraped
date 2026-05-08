//for every character count occurences omg im so bad

#include <bits/stdc++.h>
using namespace std;

int main() {
	ios_base::sync_with_stdio(0);
cin.tie(0); cout.tie(0);
	int counts[1000][18]; for (int i = 0; i < 1000; i++) for (int j = 0; j < 18; j++) counts[i][j] = 0;
	int n; cin >> n;
	while (n--) {
		string s; cin >> s;
		for (int i = 0; i < s.size(); i++) counts[(int)(s[i])][i]++;
	}
	for (int i = 0; i < 18; i++) {
		for (int j = 0; j < 1000; j++) if (counts[j][i]%2 != 0) cout << (char)(j);
	}
}