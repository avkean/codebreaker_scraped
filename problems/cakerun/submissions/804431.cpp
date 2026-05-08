//inspections?

#include <bits/stdc++.h>
using namespace std;
typedef int ll;
const ll maxn = 5e5+5;
const ll maxq = 5e5+5;

ll N,Q;
map<ll,set<pair<ll,ll>>> rng;
set<array<ll,3>> allrng;

int main() {
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N;
    for(int i=1;i<=N;i++){
        ll a;cin >> a;
        rng[a].insert({i,i});
        allrng.insert({i,i,a});
    }
    cin >> Q;
    while(Q--){
        ll t,l,r,c;cin >> t >> l >> r >> c;
        if(t==1){
            if(rng[c].empty()){
                cout << "-1\n";
                continue;
            }
            auto itr = rng[c].lower_bound({l,-1});
            if(itr==rng[c].end()){
                cout << "-1\n";
                continue;
            }
            ll rr = itr->first;
            ll rl = itr->second;
            if(rr<l || rl>r){
                cout << "-1\n";
                continue;
            }
            cout << max(rl,l) << '\n';
        }
        else{
            auto itr = allrng.lower_bound({l,-1,-1});
            vector<array<ll,3>> tmp;
            while(itr!=allrng.end()){
                if((*itr)[1]>r) break;
                tmp.push_back(*itr);
                allrng.erase(itr++);
            }
            for(auto [rr,rl,rc]:tmp){
                rng[rc].erase({rr,rl});
                if(l<=rl && rr<=r){
                    continue;
                }
                else if(rl<l && rr<=r){
                    rng[rc].insert({l-1,rl});
                    allrng.insert({l-1,rl,rc});
                }
                else if(l<=rl && r<rr){
                    rng[rc].insert({rr,r+1});
                    allrng.insert({rr,r+1,rc});
                }
                else if(rl<l && r<rr){
                    rng[rc].insert({l-1,rl});
                    rng[rc].insert({rr,r+1});
                    allrng.insert({l-1,rl,rc});
                    allrng.insert({rr,r+1,rc});
                }
                else{
                    assert(1==2);
                }
            }
            allrng.insert({r,l,c});
            rng[c].insert({r,l});
        }
    }
}