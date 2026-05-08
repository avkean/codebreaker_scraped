#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <climits>
using namespace std;

typedef long long ll;
typedef pair<ll, int> iPair;

int n; ll m;
vector<ll> vel, starting_point, starting_time, curr;
vector<iPair> velPair;

ll find_curr(ll idx) {
	if (idx >= n || idx == -1) return -1;
	if (curr[idx] == idx) return idx;
	return curr[idx] = find_curr(curr[idx]);
}

bool find_combi(ll endpt) {
	for (int i = 0; i < n; i++) {
		// starting_point[i] + vel[j](m - starting_time[i]) >= endpt
		// vel[j] = (endpt - starting_point[i])/(m - starting[i])

		if (m - starting_time[i] == 0) {
			if (starting_point[i] < endpt) return false;
			continue;
		}

		ll suitable_vel = (endpt - starting_point[i])/(m - starting_time[i]);
		if ((endpt - starting_point[i]) % (m - starting_time[i]) != 0) suitable_vel++;

		auto it = lower_bound(velPair.begin(), velPair.end(), make_pair(suitable_vel, 0));
		if (it == velPair.end()) return false;

		int j = find_curr(it->second);
		if (j == -1) return false;

		curr[j] = find_curr(j + 1);
	}

	return true;
}

int main() {

	cin >> n >> m;

	vel.resize(n);
	velPair.resize(n);
	starting_point.resize(n);
	starting_time.resize(n);
	curr.resize(n);

	for (int i = 0; i < n; i++) {
		cin >> vel[i];
	}

	for (int i = 0; i < n; i++) {
		cin >> starting_point[i];
	}

	for (int i = 0; i < n; i++) {
		cin >> starting_time[i];
	}

	sort(vel.begin(), vel.end());

	for (int i = 0; i < n; i++) {
		velPair[i].first = vel[i];
		velPair[i].second = i;
	}

	ll low = 0; ll high = 1e18; ll mid;
	ll ans;

	while (low <= high) {
		mid = (low + high) / 2;
		//cout << "Endpt: " << mid << "\n";

		for (int i = 0; i < n; i++) {
			curr[i] = i;
		}

		if (find_combi(mid)) {
			ans = mid;
			low = mid + 1;
		}
		else {
			high = mid - 1;
		}
	}

	cout << ans << "\n";

	return 0;
}