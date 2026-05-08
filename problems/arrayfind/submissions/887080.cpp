#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int L; cin >> L;
    vector <int> arr(L);
    for (int i = 0; i < L; i++) {
        cin >> arr[i];
    }
    int Q; cin >> Q;
    auto begin = arr.begin(); 
    auto end = arr.end();
    sort(begin, end);
    for (int i = 0; i < Q; i++) {
        int x; cin >> x;
        auto lb = lower_bound(begin, end, x); // first >=
        auto ub = upper_bound(begin, end, x); // first >
        auto smaller = lb - begin; // aka index
        auto greater = end - ub;
        cout << "Smaller: " << smaller << ", Greater: " << greater << "\n";
    }
    return 0;
}