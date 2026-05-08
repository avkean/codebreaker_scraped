#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int L; cin >> L;
    vector<int> a(L);
    for (int i=0;i<L;i++) cin >> a[i];
    sort(a.begin(),a.end());
    int Q; cin >> Q;
    while (Q--){
        int x; cin >> x;
        int smaller=lower_bound(a.begin(),a.end(),x)-a.begin();
        int greater=a.end()-upper_bound(a.begin(),a.end(),x);
        cout << "Smaller: " << smaller << ", Greater: " << greater << '\n';
    }
}