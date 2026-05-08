#pragma GCC optimize("O3")
#include <bits/stdc++.h>
using namespace std;
#define int long long

vector<vector<pair<int, int>>> vals(1000000, vector<pair<int, int>>());
vector<pair<pair<int, int>, pair<int, int>>> rows(1000000, { {-1, 0}, {-1, 0} });
vector<pair<int, int>> cols(1000000, { -1, -1 });

void foo(int x, int y, int dir) {
	if (rows[y].first.first == -1) {
		rows[y].first = {x, dir};
		return;
	}
	if (rows[y].second.first == -1) {
		rows[y].second = {x, dir};
		if (rows[y].first.first > rows[y].second.first) swap(rows[y].first, rows[y].second);
		return;
	}
	int cx, cd;
	if (rows[y].first.first > x) {
		cx = rows[y].first.first;
		cd = rows[y].first.second;
		rows[y].first = { x, dir };
	}
	else {
		cx = rows[y].second.first;
		cd = rows[y].second.second;
		rows[y].second = {x, dir};
	}
	if (!cd) {
		int ci = cols[cx].first + 1;
		while (ci <= cols[cx].second && rows[vals[cx][ci].first].first.first < cx && rows[vals[cx][ci].first].second.first > cx) ci++;
		if (ci < cols[cx].second) {
			cols[cx].first = ci;
			foo(cx, vals[cx][ci].first, cd);
		}
		else if (ci == cols[cx].second) cols[cx].first = cols[cx].second;
		else cols[cx].first = cols[cx].second = -1;
	}
	else {
		int ci = cols[cx].second - 1;
		while (ci >= cols[cx].first && rows[vals[cx][ci].first].first.first < cx && rows[vals[cx][ci].first].second.first > cx) ci--;
		if (ci > cols[cx].first) {
			cols[cx].second = ci;
			foo(cx, vals[cx][ci].first, cd);
		}
		else if (ci == cols[cx].first) cols[cx].second = cols[cx].first;
		else cols[cx].first = cols[cx].second = -1;
	}
}

signed main() {
	ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	int N, x, y; cin >> N;
	for (int i = 0; i < N; i++) {
		cin >> x >> y; x--, y--;
		vals[x].push_back({ y, i });
	}
	for (int i = 0; i < 1000000; i++) {
		sort(vals[i].begin(), vals[i].end());
		if (vals[i].empty()) continue;
		cols[i] = { 0, vals[i].size() - 1 };
		if (vals[i].size() == 1) {
			foo(i, vals[i][0].first, 0);
			continue;
		}
		foo(i, vals[i][0].first, 0);
		foo(i, vals[i].back().first, 1);
	}
	vector<bool> sel(N, 0);
	for (int i = 0; i < 1000000; i++) {
		if (cols[i].first != -1) sel[vals[i][cols[i].first].second] = 1;
		if (cols[i].second != -1) sel[vals[i][cols[i].second].second] = 1;
	}
	for (int i : sel) cout << i;
	cout << '\n';
}