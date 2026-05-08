#include <iostream>
#include <algorithm>
#include <tuple>
#include <vector>
#define C(n, k) ((((fact[n]*invfact[n-k])%mod)*invfact[k])%mod)
using namespace std;
using ll=long long;
using TIII=tuple<ll, ll, ll>;

const int N=100013, B=316;
const ll mod=1e9+7;
int n, m, k, q;
int s[N];
vector<TIII> qry;
ll sum[N], inv[N];
int cnt[N]={0}; ll ans[N];
int l=0, r=-1; ll cur=1;

ll pow(ll x, ll y)
{
    ll ans=1;
    x%=mod;
    while (y)
    {
        if (y&1) ans=(ans*x)%mod;
        x=(x*x)%mod;
        y>>=1;
    }
    return ans;
}
void init()
{
    ll fact[N], invfact[N];
    
    fact[0]=1; for (int i=1; i<=n; i++) fact[i]=(fact[i-1]*i)%mod;
    for (int i=0; i<=n; i++) invfact[i]=pow(fact[i], mod-2);
    
    sum[0]=1;
    for (int i=1; i<=k; i++) sum[i]=(sum[i-1]*2)%mod;
    for (int i=k+1; i<=n; i++) sum[i]=((sum[i-1]*2-C(i-1, k))%mod+mod)%mod;
    for (int i=0; i<=n; i++) inv[i]=pow(sum[i], mod-2);
}
void add(int pos)
{
    cur=(cur*inv[cnt[s[pos]]])%mod;
    cnt[s[pos]]++;
    cur=(cur*sum[cnt[s[pos]]])%mod;
}
void del(int pos)
{
    cur=(cur*inv[cnt[s[pos]]])%mod;
    cnt[s[pos]]--;
    cur=(cur*sum[cnt[s[pos]]])%mod;
}

int main()
{
    cin>>n>>m>>k;
    for (int i=0; i<n; i++)
    {
        cin>>s[i];
        s[i]--;
    }
    cin>>q;
    for (int i=0; i<q; i++)
    {
        int l, r; cin>>l>>r; l--; r--;
        qry.push_back({l, r, i});
    }
    sort(qry.begin(), qry.end(), [](TIII x, TIII y)
    {
        auto [xl, xr, xioi]=x;
        auto [yl, yr, yioi]=y;
        if (xl/B!=yl/B) return xl<yl;
        else if ((xl/B)&1) return xr<yr;
        else return xr>yr;
    });
    
    init();
    for (auto [il, ir, id]:qry)
    {
        while (l>il) add(--l);
        while (r<ir) add(++r);
        while (l<il) del(l++);
        while (r>ir) del(r--);
        ans[id]=cur;
    }
    for (int i=0; i<q; i++) cout<<ans[i]<<endl;
    return 0;
}