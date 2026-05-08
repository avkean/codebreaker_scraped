#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	string s; cin >> s;
	int lastDigit = s.back() - '0';
	if (lastDigit % 2 == 0) cout << "Even";
	else cout << "Odd";
	
	return 0;
}