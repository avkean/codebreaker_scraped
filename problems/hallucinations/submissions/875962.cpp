#include <bits/stdc++.h>
using namespace std;
#define int long long
#define elif else if

signed main() {
	int n, q, t, temp, sum=0, l, r;
    cin >> n;

    deque <int> Deq, Sum;
    for (int i=0; i<n; i++){
        cin >> temp;
        sum += temp;
        Deq.push_back(temp);
        Sum.push_back(sum);
    }

    cin >> q;
    for (int i=0; i<q; i++){
        cin >> l >> r;
        cout << Sum[r-1] - Sum[l-1] + Deq[l-1] << "\n";
    }

    int x = Deq.front(); Deq.pop_front(); Sum.pop_front();
    for (int i=0; i<Deq.size(); i++){
        Sum[i] -= x;
        // cout << Deq[i] << " ";
    }
    // cout << "\n";

    cin >> t;
    for (int i=0; i<t; i++){
        cin >> l >> r;
        cout << Sum[r-1] - Sum[l-1] + Deq[l-1] << "\n";
    }
}