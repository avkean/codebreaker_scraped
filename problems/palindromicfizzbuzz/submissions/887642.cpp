#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main(void) {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	int a, b;
	cin >> a >> b;
	for (int i = a; i < b+1; i++) {
		if (i<10) cout << "Palindrome!" << "\n";
		else {
			int t=i, rev=0;
			while (t > 0) {
				rev = rev * 10 + t%10;
				t /= 10;
			}
			if (i==rev) cout << "Palindrome!" << "\n";
			else cout << i << "\n";
		}
	}
}
