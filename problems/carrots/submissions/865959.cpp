#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll,ll>;
using vll = vector<ll>;
using tll = tuple<ll, ll, ll>;
#define REP(i,a,n) for (long long i = (a); i <= (n); i++)
#define REVREP(i,n,a) for (long long i = (n); i >= (a); i--)
#define MASK(i) (1LL << (i))
#define INF LLONG_MAX/4
#define MOD 998244353LL

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    ll n, k; cin >> n >> k;
    ll cuts = k-n;
    vector<ll> v(n);
    ll ans = 0;
    REP(i, 0, n-1){
        cin >> v[i];
        ans += v[i]*v[i];
    }
    priority_queue<pll> pq;
    vector<ll> pieces(n, 1);
    vector<ll> currval(n, 0);
    REP(i, 0, n-1){
        currval[i] = v[i]*v[i];
        ll numfloor = 2 - (v[i] % 2);
        ll floor= v[i]/2;
        pq.emplace(currval[i] - (numfloor*floor*floor + (2-numfloor)*(floor+1)*(floor+1)), i);
    }

    while(cuts--){
        auto [val, idx] = pq.top();
        pq.pop();
        ans -= val;
        pieces[idx]++;

        ll currpiece = pieces[idx];
        ll numfloor = currpiece - (v[idx] % currpiece);
        ll floor = (v[idx])/currpiece;
        currval[idx] = numfloor*floor*floor + (currpiece-numfloor)*(floor+1)*(floor+1);

        ll numfloornext = (currpiece + 1) - (v[idx] % (currpiece + 1));
        ll floornext = v[idx]/ (currpiece + 1);
        //cout << "ncnext: " << numfloornext << "  cnext: " << floornext << endl;
        pq.emplace(currval[idx] - (numfloornext*floornext*floornext + (currpiece + 1 - numfloornext)*(floornext+1)*(floornext+1)), idx);
        //cout << "idx: " << idx << "  val: " << currval[idx] - (numfloor*floor*floor + (currpiece-numfloor)*(floor-1)*(floor-1)) << endl;
    }
    cout <<  ans;

}