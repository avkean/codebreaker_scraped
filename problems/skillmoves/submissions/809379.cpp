#include <bits/stdc++.h>
using namespace std;
using ll = long long;


int main(){
    int n, k;
    cin >> n >> k;
    vector <int> A(n), B(n);
    for (int i = 0; i < n; i++) cin >> A[i];
    for (int i = 0; i < n; i++) cin >> B[i];
    // can pq too
    vector <pair<int,int>> C(n);
    for (int i = 0; i < n; i++) C[i] = {A[i], B[i]};

    sort(C.begin(), C.end());

    priority_queue <int> pq;
    int i = 0;
    int cnt = 0;
    ll ans = 0;
    while (cnt < k){
        while (i < n && C[i].first <= ans){
            pq.push(C[i].second);
            i++;
        }
        if (pq.empty()) break;
        ans += pq.top();
        pq.pop();
        cnt++;
    }
    
    cout << ans;
    
}