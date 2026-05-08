#include <bits/stdc++.h>
using namespace std;

int main() {
	int n,q; cin >> n >> q;
	int curpos = 0;
	for (int i = 0; i < q; i++) {
		int x; cin >> x;
		x--;
		if (curpos <= x) curpos = x-curpos;
		else curpos = n+x-curpos;
	}
	int ans[n]; ans[curpos] = 1;
	int d = 1; if (q%2==1) d=-1;
	for (int i = 1; i < n; i++) {
		ans[(curpos+i*d+n)%n]=i+1;
	}
	for (int i = 0; i < n; i++) cout << ans[i] << endl;
}
//some funny