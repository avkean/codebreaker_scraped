#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll,ll>;
#define REP(i,a,n) for (long long i = (a); i < (n); i++)
#define REVREP(i,n,a) for (long long i = (n); i >= (a); i--)
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    ll q;
    cin >> q;
    unordered_map <ll, ll> m;
    deque<ll> dq;
    while(q--){
        ll type; cin >> type;
        if (type == 1){
                ll x; cin >> x;
                dq.push_back(x);
        }
        if (type == 2){
                ll y, z; cin >> y >> z;
                m[z] = y;
        }
        if (type == 3){
                ll justleft = dq.front();
                cout << justleft << '\n';
                dq.pop_front();
                auto it = m.find(justleft);
                
                if (it != m.end()){
                        dq.push_front(it -> second);
                }
        }
    } 
}