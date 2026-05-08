#include <bits/stdc++.h>
#define int long long
using namespace std;
int n, q;
vector<tuple<int, int, int>> v;

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n >> q;
    for(int i = 1;i<=q;i++){
        int l, r, x; cin >> l >> r >> x;
        v.push_back({l, x, i}); v.push_back({r + 1, -x, i});
    }
    sort(v.begin(), v.end());
    set<int> s;
    int ans = INT_MAX, sm = 0, msm = 0;
    for(auto [x, y, i] : v){
        sm += y;
        if(y < 0){
            s.erase(i);
        }else{
            s.insert(i);
        }
        if(sm == msm){
            ans = min(ans, *s.rbegin() - *s.begin() + 1);
        }else if(sm > msm){
            msm = sm;
            ans = *s.rbegin() - *s.begin() + 1;
        }
    }
    cout << msm << ' ' << ans;
}