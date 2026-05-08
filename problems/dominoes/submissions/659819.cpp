#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int B = 450;

int main() {
    cin.tie(0);
    ios::sync_with_stdio(0);
    int n, q;
    cin >> n >> q;
    vector<int> p(n), h(n), r(n), o(n);
    for (int i = 0; i < n; i++) {
		cin >> p[i] >> h[i];
	}
	for (int i = 0; i * B < n; i++) {
		r[i * B] = prev(upper_bound(p.begin(), p.end(), p[i * B] + h[i * B])) - p.begin();
		o[i * B] = r[i * B];
		for (int j = i * B + 1; j < min(n, (i + 1) * B); j++) {
			o[j] = prev(upper_bound(p.begin(), p.end(), p[j] + h[j])) - p.begin();
			r[j] = max(r[j - 1], o[j]);
		}
		for (int j = min(n - 1, (i + 1) * B - 1); j >= i * B; j--) {
			if (r[j] < (i + 1) * B) {
				r[j] = r[r[j]];
			}
		}
	}
	while (q--) {
		int t;
		cin >> t;
		if (t == 1) {
			int pos, y;
			cin >> pos >> y;
			pos--;
			h[pos] = y;
			int i = pos / B;
			o[pos] = prev(upper_bound(p.begin(), p.end(), p[pos] + h[pos])) - p.begin();
			r[i * B] = o[i * B];
			for (int j = i * B + 1; j < min(n, (i + 1) * B); j++) {
				r[j] = max(r[j - 1], o[j]);
			}
			for (int j = min(n - 1, (i + 1) * B - 1); j >= i * B; j--) {
				if (r[j] < (i + 1) * B) {
					r[j] = r[r[j]];
				}
			}
		}
		else {
			int pos;
			cin >> pos;
			pos--;
			int b = pos / B, m = p[pos];
			for (int i = pos; i < min(n, (b + 1) * B); i++) {
				if (p[i] <= m) {
					m = max(m, p[i] + h[i]);
				}
			}
			int cur = prev(upper_bound(p.begin(), p.end(), m)) - p.begin();
			for (int i = b + 1; i * B < n; i++) {
				if (cur / B < i) {
					break;
				}
				if (cur / B > i) {
					cur = max(cur, r[(i + 1) * B - 1]);
				}
				else {
					if (r[cur] >= (i + 1) * B) {
						cur = max(cur, r[(i + 1) * B - 1]);
					}
					else {
						cur = max(cur, r[cur]);
					}
				}
			}
			cout << cur + 1 << "\n";
		}
	}

    return 0;
}
