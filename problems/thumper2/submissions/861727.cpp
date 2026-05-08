#include <bits/stdc++.h>
using namespace std;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    cin >> n >> m;

    vector<long long> r(n), c(n), u(n), v(n);
    for(int i = 0; i < n; i++){
        cin >> r[i] >> c[i];
        u[i] = r[i] + c[i];
        v[i] = r[i] - c[i];
    }

    vector<long long> pu, pv;
    pu.reserve(m); pv.reserve(m);

    for(int j = 0; j < m; j++){
        int t; cin >> t; t--;
        pu.push_back(u[t]);
        pv.push_back(v[t]);
    }

    sort(pu.begin(), pu.end());
    sort(pv.begin(), pv.end());

    long long T = m;

    for(int i = 0; i < n; i++){
        long long a = lower_bound(pu.begin(), pu.end(), u[i]) - pu.begin();
        long long b = T - (upper_bound(pu.begin(), pu.end(), u[i]) - pu.begin());
        long long p = lower_bound(pv.begin(), pv.end(), v[i]) - pv.begin();
        long long q = T - (upper_bound(pv.begin(), pv.end(), v[i]) - pv.begin());
        long long nu = u[i] + 2*(a - b);
        long long nv = v[i] + 2*(p - q);
        cout << (nu + nv) / 2 << " " << (nu - nv) / 2 << "\n";
    }

    return 0;
}