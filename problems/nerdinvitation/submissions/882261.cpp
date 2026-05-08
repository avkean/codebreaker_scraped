#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main(){
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n,d; cin >> n >> d;
    pair<int,int> p;
    int best_diff;
    for (int i = 1; i < n+1; i++){
        int s,e; cin >> s >> e;
        int dist = e - s;
        if (abs(d-dist) < best_diff){
            best_diff = abs(d-dist);
            p.first = s;
            p.second = e;
        }
    }
    cout << p.first << " " << p.second;
}