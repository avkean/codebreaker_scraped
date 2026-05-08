#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define pll pair<ll,ll>
#define all(a) (a).begin(),(a).end()
#define rall(a) (a).rbegin(),(a).rend()
#define db(a) for(auto c:(a))cout<<c<<' ';cout<<'\n';
#define dbp(a) for(auto c:(a))cout<<c.first<<' '<<c.second<<endl;
#define FORi(a,b) for(ll i{a}; i<b; i++)
#define FORj(a,b) for(ll j{a}; j<b; j++)


int main(){
    cin.tie(nullptr);
    cout.tie(nullptr);
    ios::sync_with_stdio(0);

    ll n;
    cin>>n;
    priority_queue<pll, vector<pll>, greater<pll>> pq;
    FORi(0,n){
        string op; cin>>op;
        if(op=="join"){
            ll a,b;
            cin>>a>>b;
            pq.push({b,a});
        }else{
            cout<<pq.top().second<<endl;
            pq.pop();
        }
    }
    

}

/*
Edge cases:

*/



