#include <bits/stdc++.h>
using namespace std;

int main() {
	int a;
	string s;
	cin >> a >> s;
	int k = 0, res = 0;
	for (int i = 0; i < a; i++) {
		if (s[i] == '(') {
			k++;
		} else {
			k--;
		}
		if (k == 0) res++;
		if (k < 0) break;
	}
	cout << res;
}