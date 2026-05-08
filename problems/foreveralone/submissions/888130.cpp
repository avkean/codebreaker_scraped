#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main(void) {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	int n, k; cin >> n >> k;
	set<int> st;
	for (int i=0; i<k; i++) {
		int a,b;
		cin >> a >> b;
		if (a!=b) {
			st.insert(a);
			st.insert(b);
		}
	}
	cout << n-st.size();
}
