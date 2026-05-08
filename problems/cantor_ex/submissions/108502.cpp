#include <bits/stdc++.h>
#include "cantor_ex.h"
using namespace std;

int op;

int Q(int l, int d, int r, int u) {
	if (op == 0) {
		return count(l, r, d, u);
	} else {
		return count(d, u, l, r);
	}
}

map < pair <int, int>, int > res;

int check(int n, int mid) { // <= mid
	if (res.count(make_pair(op, mid))) {
		return res[make_pair(op, mid)];
	}
	if (mid <= 0) {
		return false;
	}
	if (mid >= n) {
		return true;
	}
	int cntl = Q(1, 1, mid, n);
	int cntr = Q(mid + 1, 1, n, n);
	int tot = n * n - 1;
	int shared = cntl + cntr - tot;
	int expectedl = mid * n + shared / 2;
	int ans = cntl != expectedl;
	return res[make_pair(op, mid)] = ans;
}

pair <int, int> solve(int N) {
	op = 0;
	
	int l = 1, r = N, X = -1;
	while (l <= r) {
		int mid = (l + r) / 2;
		if (check(N, mid)) {X = mid; r = mid - 1;}
		else {l = mid + 1;}
	}
	
	op = 1;
	
	int L = 1, R = N, Y = -1;
	while (L <= R) {
		vector <int> V;
		for (int i = L; i <= R; i++) {
			if ((X + i) % 2 == 0) V.push_back(i);
		}
		if ((int)V.size() == 0) {
			return make_pair(X, Y);
		}
		if ((int)V.size() == 1) {
			if (count(X, X, V[0], V[0]) == 0) {
				return make_pair(X, V[0]);
			} else {
				return make_pair(X, Y);
			}
		}
		int mid = V[(int)V.size() / 2];
		if (check(N, mid)) {Y = mid; R = mid - 2;}
		else {L = mid + 2;}
	}
	
	return make_pair(X, Y);
}
