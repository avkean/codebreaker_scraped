#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    int n;
    vector<long long> bit;
    Fenwick(int n): n(n), bit(n+1,0) {}
    void add(int idx, long long val){
        for(; idx<=n; idx += idx & -idx) bit[idx] += val;
    }
    long long sum(int idx){
        long long s = 0;
        for(; idx>0; idx -= idx & -idx) s += bit[idx];
        return s;
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if(!(cin >> N)) return 0;
    vector<string> a(N);
    for(int i=0;i<N;i++) cin >> a[i];
    vector<string> uniq = a;
    sort(uniq.begin(), uniq.end());
    uniq.erase(unique(uniq.begin(), uniq.end()), uniq.end());
    Fenwick fw((int)uniq.size());
    long long ans = 0;
    for(int i=0;i<N;i++){
        int r = int(lower_bound(uniq.begin(), uniq.end(), a[i]) - uniq.begin()) + 1; // 1-based
        ans += fw.sum(r-1);
        fw.add(r, 1);
    }
    cout << ans << '\n';
    return 0;
}
