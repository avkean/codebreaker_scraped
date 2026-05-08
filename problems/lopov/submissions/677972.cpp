#include <iostream>
#include <algorithm>
#include <set>

using namespace std;

typedef long long ll;

const int MAXN = 300100;

int N, K;
pair<int, int> nakit[MAXN];
multiset<int> M;

bool cmp(const pair<int, int> &A, const pair<int, int> &B) {
	if (A.second != B.second) return A.second > B.second;
	return A.first < B.first;
}

int main(void) {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	cin >> N >> K;
	
	for (int i = 0; i < N; ++i)
		cin >> nakit[i].first >> nakit[i].second;
		
	sort(nakit, nakit + N, cmp);
		
	for (int i = 0; i < K; ++i) {
		int x; cin >> x;
		M.insert(x);
	}
	
	ll ans = 0;
	
	for (int i = 0; i < N; ++i) {
		if (M.empty()) break;
		auto it = M.lower_bound(nakit[i].first);
		if (it != M.end()) {
			ans += nakit[i].second;
			M.erase(it);
		}
	}
	
	cout << ans << '\n';
	
	return 0;
}
