#include "epicinteractive.h"

#include <bits/stdc++.h>
using namespace std;

vector <int> guess(int n) {
	mt19937 mt(19937);
	uniform_int_distribution <int> dist(1, 14);
	
	int ans = n, x = 1, y = 2;
	set < vector <int> > rec;
	for (int t = 1; t <= 364; ) {
		vector <int> s = {dist(mt), dist(mt), dist(mt)};
		sort(s.begin(), s.end());
		if (rec.count(s) || s[0] == s[1] || s[1] == s[2]) {
			continue ;
		}
		rec.insert(s);
		int res = query(s[0], s[1], s[2]);
		if (ans > res) ans = res, x = s[0], y = s[1];
		t++;
	}
	
	vector < pair <int, int> > a;
	for (int i = 1; i <= n; i++) {
		if (x == i || y == i) {
			continue ;
		}
		a.push_back(make_pair(query(x, y, i), i));
	}
	sort(a.begin(), a.end());
	reverse(a.begin(), a.end());
	
	int u = a[0].second, v = -1;
	for (int i = 1; i < (int)a.size(); i++) {
		if (a[i].first == a[0].first - 1 &&
			(v == -1 || query(u, x, v) > query(u, x, a[i].second))) {
			v = a[i].second;
		}
	}
	
	vector <int> ret;
	for (int i = 1; i <= n; i++) {
		if (i == u) {
			ret.push_back(1);
		} else if (i == v) {
			ret.push_back(2);
		} else {
			ret.push_back(query(u, v, i) + 2);
		}
	}
	
	if (ret[0] > ret[1]) {
		for (int i = 0; i < n; i++) {
			ret[i] = n + 1 - ret[i];
		}
	}
	
	return ret;
}