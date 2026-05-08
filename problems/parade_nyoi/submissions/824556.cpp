#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<long long> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    vector<char> has_prev_greater(n, 0);
    vector<int> st_prev;
    vector<int> st_next;
    st_prev.reserve(n);
    st_next.reserve(n);

    long long ans = 0;

    for (int i = 0; i < n; ++i) {
        while (!st_prev.empty() && a[st_prev.back()] <= a[i]) st_prev.pop_back();
        if (!st_prev.empty()) has_prev_greater[i] = 1;
        st_prev.push_back(i);

        while (!st_next.empty() && a[st_next.back()] < a[i]) {
            int j = st_next.back();
            st_next.pop_back();
            if (has_prev_greater[j]) ++ans;
        }
        st_next.push_back(i);
    }

    cout << ans;
    return 0;
}
