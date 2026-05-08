#include <bits/stdc++.h>
#include <vector>

using namespace std;
#define int long long

int32_t main () {
	int N;
	cin >> N;
	
	vector<pair<int, int>> v;
	int S;
	int E;
	for (int i = 0; i < N; i++) {
		cin >> S >> E;
		v.push_back({E, S});
	}
	
	int activities = 0;
	int min_start = 0;
	sort(v.begin(), v.end());
	for (int i = 0; i < N; i++) {
		if (min_start <= v[i].second) {
			activities += 1;
			min_start = v[i].first;
		}
	}
	
	cout << activities;
    return 0;
}