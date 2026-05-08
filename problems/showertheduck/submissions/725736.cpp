#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
	int N, x, crntmax = 0;
	cin >> N;
	set<int> X;
	vector<int> C;
	for (int i = 0; i < N; i++) {
		cin >> x;
		if (x != 1) X.insert(x);
	}
	for (int i : X) C.push_back(i);
	vector<int> dp(400001, 0), starts(601, 0);
	dp[1] = 1;
	for (int i = 0; i < C.size(); i++) {
		for (int j = 1; j <= 600; j++)
			for (; starts[j] * j < C[i]; starts[j]++)
				if (dp[starts[j]] && starts[j] * (j + 1) >= C[i])
					dp[starts[j] * (j + 1)] = 1;
		for (int j = 1; j <= 700; j++)
			if (dp[j])
				dp[C[i] + j - 1 - (C[i] - 1) % j] = 1;
	}
	for (int i = 1; i <= 400000; i++)
		if (dp[i])
			crntmax = max(crntmax, i);
	cout << crntmax << '\n';
}