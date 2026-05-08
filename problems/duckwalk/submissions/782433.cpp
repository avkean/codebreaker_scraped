//https://codeforces.com/blog/entry/1712
#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 1e6+5;
ll N,V,x[maxn],t[maxn];
pair<ll,ll> pq[maxn];
vector<ll> lis;

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> V;
    for(int i=0;i<N;i++) cin >> x[i] >> t[i];
    
    for(int i=0;i<N;i++){
        //to be able to go from event i to event j
        //t[i]<t[j]
        //abs(x[j]-x[i]) <= (t[j]-t[i])*V
        //thus -(t[j]-t[i])*V <= x[j]-x[i] <= (t[j]-t[i])*V

        //-(t[j]-t[i])*V <= x[j]-x[i]
        //-V*t[j]+V*t[i] <= x[j]-x[i]
        // x[i]+V*t[i] <= x[j]+V*t[j]
        // q[i] <= q[j]

        // x[j]-x[i] <= (t[j]-t[i])*V
        // x[j]-x[i] <= V*t[j]-V*t[i]
        // x[i]+V*t[i] <= -x[j]+V*t[j]
        // p[i] <= p[j]

        pq[i].first = -x[i]+t[i]*V;
        pq[i].second = x[i]+t[i]*V;
    }
    sort(pq,pq+N); //ensure p[i]<p[j]
    for(int i=0;i<N;i++){// longest q[i]<q[j]
        vector<ll>::iterator itr = upper_bound(lis.begin(),lis.end(),pq[i].second);
        if(itr==lis.end()) lis.push_back(pq[i].second);
        else *itr = pq[i].second;
    }
    ll ans2 = lis.size();

    ll havorg = -1;
    ll ans = -1;
    pq[N] = {0,0};
    ++N;
    sort(pq,pq+N);
    for(int i=0;i<N;i++) if(pq[i].first==0 && pq[i].second==0) havorg = i;
    lis.clear();
    for(int i=havorg;i<N;i++){
        vector<ll>::iterator itr = upper_bound(lis.begin(),lis.end(),pq[i].second);
        if(itr==lis.end()) lis.push_back(pq[i].second);
        else if(*itr!=0) *itr = pq[i].second;
    }
    ans += lis.size();

    cout << ans << ' ' << ans2 << '\n';
}