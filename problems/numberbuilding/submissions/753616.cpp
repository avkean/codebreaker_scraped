#include <bits/stdc++.h>//todo
using namespace std;
typedef long long ll;
#define ull unsigned long long
#define F first
#define S second
#define all(x) x.begin(),x.end()
#define MOD 1000000007
#define ss(a) a.size()
#define bp '\n'
#define MX INT_MAX
#define MN INT_MIN
#define LMX LLONG_MAX
#define LMN LLONG_MIN
#define rt return 0

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vector<ll> c(10);
    for(int i=1;i<=9;++i) cin >> c[i];
    
    ll mnCost = *min_element(c.begin() + 1, c.end());
    ll mxLen = n / mnCost, rem = n;
    string res = "";
    for(ll pos=0;pos<mxLen;++pos){
        for(int i=9;i>=1;--i){
            ll need = rem - c[i], left = mxLen - pos - 1;
            if(need >= left * mnCost){
                res += char('0' + i);
                rem = need;
                break;
            }
        }
    }
    
    cout << res;
    rt;
}