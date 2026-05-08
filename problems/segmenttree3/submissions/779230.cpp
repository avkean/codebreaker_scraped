#include <iostream>
#include <map>
#include <vector>
#include <tuple>
#include <cstring>
using namespace std;
using ll=long long;
using ti4=tuple<int, int, int, int>;
using pii=pair<int, ll>;
using ti3=tuple<int, int, int>;

const int MN=1e5+13;
int N, U, Q;
vector<ti4> QRY;
vector<pii> upd1[MN], upd2[MN], upd3[MN], upd4[MN];
vector<int> qry[MN];
map<pii, ll> ans;

namespace fwt1
{
    ll s[MN];
    void init() { memset(s, 0, sizeof(s)); }
    void upd(int p, ll x) { for (; p<=N; p+=(p&-p)) s[p]+=x; }
    ll qry(int p)
    {
        ll z=0;
        for (; p>0; p-=(p&-p)) z+=s[p];
        return z;
    }
}
namespace fwt2
{
    ll s[MN];
    void init() { memset(s, 0, sizeof(s)); }
    void upd(int p, ll x) { for (; p<=N; p+=(p&-p)) s[p]+=x; }
    ll qry(int p)
    {
        ll z=0;
        for (; p>0; p-=(p&-p)) z+=s[p];
        return z;
    }
}
namespace fwt3
{
    ll s[MN];
    void init() { memset(s, 0, sizeof(s)); }
    void upd(int p, ll x) { for (; p<=N; p+=(p&-p)) s[p]+=x; }
    ll qry(int p)
    {
        ll z=0;
        for (; p>0; p-=(p&-p)) z+=s[p];
        return z;
    }
}
namespace fwt4
{
    ll s[MN];
    void init() { memset(s, 0, sizeof(s)); }
    void upd(int p, ll x) { for (; p<=N; p+=(p&-p)) s[p]+=x; }
    ll qry(int p)
    {
        ll z=0;
        for (; p>0; p-=(p&-p)) z+=s[p];
        return z;
    }
}

int main()
{
    ios_base::sync_with_stdio(0); cin.tie(0);
    cin>>N>>U>>Q;
    for (int i=1; i<=U; i++)
    {
        int x1, x2, y1, y2; ll z; cin>>x1>>x2>>y1>>y2>>z;
        
        upd1[x1].push_back({y1, z});
        upd1[x1].push_back({y2+1, -z});
        upd1[x2+1].push_back({y1, -z});
        upd1[x2+1].push_back({y2+1, z});
        
        upd2[x1].push_back({y1,  z*ll(x1)});
        upd2[x1].push_back({y2+1, -z*ll(x1)});
        upd2[x2+1].push_back({y1, -z*ll(x2+1)});
        upd2[x2+1].push_back({y2+1, z*ll(x2+1)});
        
        upd3[x1].push_back({y1,  z*ll(y1)});
        upd3[x1].push_back({y2+1, -z*ll(y2+1)});
        upd3[x2+1].push_back({y1, -z*ll(y1)});
        upd3[x2+1].push_back({y2+1, z*ll(y2+1)});
        
        upd4[x1].push_back({y1,  z*x1*ll(y1)});
        upd4[x1].push_back({y2+1, -z*x1*ll(y2+1)});
        upd4[x2+1].push_back({y1, -z*(x2+1)*ll(y1)});
        upd4[x2+1].push_back({y2+1, z*(x2+1)*ll(y2+1)});
    }
    for (int i=1; i<=Q; i++)
    {
        int x1, x2, y1, y2; cin>>x1>>x2>>y1>>y2;
        QRY.push_back({x1, x2, y1, y2});
        qry[x1-1].push_back(y1-1);
        qry[x1-1].push_back(y2);
        qry[x2].push_back(y1-1);
        qry[x2].push_back(y2);
    }
    
    for (int X=1; X<=N; X++)
    {
        for (auto [p, x]:upd1[X])
        {
            fwt1::upd(p, x);
            //cerr<<"UPD: "<<X<<' '<<p<<": "<<x<<endl;
        }
        for (auto [p, x]:upd2[X]) fwt2::upd(p, x);
        for (auto [p, x]:upd3[X]) fwt3::upd(p, x);
        for (auto [p, x]:upd4[X]) fwt4::upd(p, x);
        for (int Y:qry[X])
        {
            ll z1=fwt1::qry(Y);
            ll z2=fwt2::qry(Y);
            ll z3=fwt3::qry(Y);
            ll z4=fwt4::qry(Y);
            ans[{X, Y}]=z1*ll(X+1)*ll(Y+1)-z2*ll(Y+1)-z3*ll(X+1)+z4;
            //cerr<<"QRY: "<<X<<' '<<Y<<": "<<ans[{X, Y}]<<endl;
            //cerr<<z1<<' '<<z2<<' '<<z3<<' '<<z4<<endl;
        }
    }
    
    for (auto [x1, x2, y1, y2]:QRY)
    {
        ll z=ans[{x2, y2}]-ans[{x1-1, y2}]-ans[{x2, y1-1}]+ans[{x1-1, y1-1}];
        cout<<z<<endl;
    }
    return 0;
}