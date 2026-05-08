#include <bits/stdc++.h>
using namespace std;
int main() {
	ios_base::sync_with_stdio(0); cin.tie(0);
	int n;
	cin >> n;
	if(n&1) {
		string s;
		for(int i=0;i<=n/2;i++)
			cin >> s;
		cout << s;
	} else
		cout << 0;
}