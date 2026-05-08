#include <bits/stdc++.h>
using namespace std;

int main(){
    int n, k;
    cin >> n >> k;
    vector<long long> a(n);
    for(int i = 0; i < n; i++) cin >> a[i];
    sort(a.begin(), a.end());

    int sz = n - k;
    vector<long long> d(n-1);
    for(int i = 0; i < n-1; i++) d[i] = a[i+1] - a[i];

    deque<int> dq;
    long long ans = LLONG_MAX;
    int win = sz - 1;

    for(int i = 0; i < n-1; i++){
        while(!dq.empty() && d[dq.back()] >= d[i]) dq.pop_back();
        dq.push_back(i);
        if(i >= win - 1){
            int l = i - win + 1;
            while(dq.front() < l) dq.pop_front();
            long long m = d[dq.front()];
            long long M = a[l + sz - 1] - a[l];
            ans = min(ans, M + m);
        }
    }
    cout << ans << "\n";
}