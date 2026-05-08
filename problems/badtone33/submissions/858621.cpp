#include <bits/stdc++.h>
using namespace std;
#define int long long
#define fi first
#define se second
#define pi pair<int, int>
#define ipi pair<int, pi> //int will be cost, (node, mask)
#define mp make_pair
#define REP(i, N) for(int i = 0;i < N;i++) 
#define vi vector<int>

int N,K,arr[2'000'09];
priority_queue<pi, vector<pi>, greater<pi>> pq;
int cur = 1;

void solve() {
    cin>>N>>K; if(K==1) {cout<<"0\n"; return;}
    REP(i,N) cin>>arr[i];
    sort(arr, arr + N);
    pq.push(mp(arr[0], 0)); //last ind chosen

    while(!pq.empty()) {
        auto it = pq.top(); pq.pop();
        cur++;
        if(cur == K) {cout << it.fi << "\n"; return;}
        if(it.se + 1 < N) {
            pq.push(mp(it.fi + arr[it.se+1], it.se+1));
            pq.push(mp(it.fi - arr[it.se] + arr[it.se+1], it.se+1));
        }
    }
    cout << "-1\n";

    return;
}


int32_t main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    solve();
    return 0;
}