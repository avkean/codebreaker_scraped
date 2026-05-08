#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int s, n, m;
    cin >> s >> n >> m;
    vector<long long> A(s);
    for (int i = 0; i < s; i++) cin >> A[i];

    vector<int> incLeft(s,1), decLeft(s,1), incRight(s,1), decRight(s,1);

    // compute runs ending at i
    for (int i = 1; i < s; i++) {
        if (A[i] > A[i-1]) incLeft[i] = incLeft[i-1] + 1;
        if (A[i] < A[i-1]) decLeft[i] = decLeft[i-1] + 1;
    }

    // compute runs starting at i
    for (int i = s-2; i >= 0; i--) {
        if (A[i] < A[i+1]) incRight[i] = incRight[i+1] + 1;
        if (A[i] > A[i+1]) decRight[i] = decRight[i+1] + 1;
    }

    int peaks = 0, valleys = 0;
    for (int i = 0; i < s; i++) {
        if (incLeft[i] >= n && decRight[i] >= n) peaks++;
        if (decLeft[i] >= m && incRight[i] >= m) valleys++;
    }

    cout << peaks << " " << valleys << "\n";
    return 0;
}
