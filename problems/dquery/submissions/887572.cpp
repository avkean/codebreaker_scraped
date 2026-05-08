#pragma GCC optimize("O3,inline")
#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
	ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	int N, Q, sqrtN, a, b, crnt = 0; cin >> N;
	sqrtN = pow(N, 0.5);
	vector<int> A, ans, freq(1000001, 0);
	for (int i = 0; i < N; i++) {
		cin >> a;
		A.push_back(a);
	}
	cin >> Q;
	vector<pair<pair<int, int>, int>> quers;
	ans.resize(Q, 0);
	for (int i = 0; i < Q; i++) {
		cin >> a >> b; a--;
		quers.push_back({ { a, b }, i });
	}
	sort(quers.begin(), quers.end(), [sqrtN](auto a, auto b) {
		if (a.first.first / sqrtN == b.first.first / sqrtN) return a.first.second < b.first.second;
		return a.first.first / sqrtN < b.first.first / sqrtN;
	});
	pair<int, int> cr = { 0, 0 };
	for (int i = 0; i < Q; i++) {
		while (cr.second < quers[i].first.second) crnt += !freq[A[cr.second++]]++;
		while (cr.first > quers[i].first.first) crnt += !freq[A[--cr.first]]++;
		while (cr.second > quers[i].first.second) crnt -= !--freq[A[--cr.second]];
		while (cr.first < quers[i].first.first) crnt -= !--freq[A[cr.first++]];
		ans[quers[i].second] = crnt;
	}
	for (int i : ans) cout << i << '\n';
}