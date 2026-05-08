#include <bits/stdc++.h>
using namespace std;

int main () {
	int n, i, cnt;
	string s;
	cin >> n;
	cin >> s;
	cnt = 0;
	for (i = 0; i < n - 2; i++) {
		if (s[i] == '#' && s[i + 1] == '.' && s[i + 2] == '#') cnt++;
	}
	cout << cnt;
	return 0;
}