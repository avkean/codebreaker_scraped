#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    ll X;
    cin >> n >> X;

    vector<ll> d(n), w(n);
    for (int i = 0; i < n; i++) cin >> d[i];
    for (int i = 0; i < n; i++) cin >> w[i];

    vector<ll> P(n+1, 0), Q(n+1, 0);

    for (int i = 1; i <= n; i++){
        P[i] = P[i-1] + d[i-1];
        Q[i] = Q[i-1] + w[i-1];
    }

    deque<int> dq;
    dq.push_back(0);

    ll ans = 0;

    for (int i = 1; i <= n; i++){
        // Remove invalid (too heavy)
        while (!dq.empty() && Q[i] - Q[dq.front()] > X)
            dq.pop_front();

        // Update answer
        if (!dq.empty())
            ans = max(ans, P[i] - P[dq.front()]);

        // Maintain monotonic increasing P[]
        while (!dq.empty() && P[dq.back()] >= P[i])
            dq.pop_back();

        dq.push_back(i);
    }

    cout << ans << "\n";
}