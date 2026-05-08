#include <bits/stdc++.h>
using namespace std;

int main () {
	ios::sync_with_stdio(0);
	cin.tie(0);
	int n, c;
	cin >> n >> c;
	set<pair<int, int>> s;
	for (int a = 0, inp; a < n; a++) {
		cin >> inp;
		s.insert(make_pair(inp, a + 1));
	}
	for (int a = 0, inp; a < c; a++) {
		cin >> inp;
		auto it = s.lower_bound(make_pair(inp, 0));
		if (it == s.begin()) {
			cout << (*it).second << '\n';
			s.erase(*it);
		}
		else if (it == s.end()) {
			it--;
			cout << (*it).second << '\n';
			s.erase(*it);
		}
		else {
			int ldiff, sdiff;
			ldiff = (*it).first - inp;
			it--;
			sdiff = inp - (*it).first;
			if (sdiff <= ldiff) {
				cout << (*it).second << '\n';
			}
			else {
				it++;
				cout << (*it).second << '\n';
			}
			s.erase(it);
		}
	}
	return 0;
}