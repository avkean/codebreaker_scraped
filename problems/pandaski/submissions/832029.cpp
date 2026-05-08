#include <iostream>
#include <algorithm>
#include <tuple>
#include <set>
#include <cassert>
#include <vector>
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#define fi first
#define se second
using namespace std;
using ll=long long;
using ti4=tuple<int, int, int, int>;
using ti3=tuple<int, int, int>;
using pil=pair<int, ll>;

namespace sub1256
{
    const int MN=2e5+13, MX=5e4+13;
    int N, H, E;
    ti3 A[MN];
    ll dp[MN];
    
    namespace seg
    {
        int st[MX<<3], te[MX<<3], mid[MX<<3];
        multiset<ll> ms[MX<<3]; ll mx[MX<<3];
        void build(int u, int l, int r)
        {
            st[u]=l; te[u]=r; mid[u]=(st[u]+te[u])>>1;
            //cerr<<u<<": "<<st[u]<<" TO "<<te[u]<<endl;
            if (st[u]<te[u])
            {
                build(u*2, st[u], mid[u]);
                build(u*2+1, mid[u]+1, te[u]);
            }
        }
        void add(int u, int p, ll x)
        {
            if (st[u]==te[u])
            {
                ms[u].insert(x);
                mx[u]=*ms[u].rbegin();
                return;
            }
            if (p<=mid[u]) add(u*2, p, x);
            else add(u*2+1, p, x);
            mx[u]=max(mx[u*2], mx[u*2+1]);
        }
        void del(int u, int p, ll x)
        {
            if (st[u]==te[u])
            {
                ms[u].erase(ms[u].find(x));
                if (!ms[u].size()) mx[u]=0;
                else mx[u]=*ms[u].rbegin();
                return;
            }
            if (p<=mid[u]) del(u*2, p, x);
            else del(u*2+1, p, x);
            mx[u]=max(mx[u*2], mx[u*2+1]);
        }
        ll qry(int u, int l, int r)
        {
            if (st[u]==l && te[u]==r) return mx[u];
            ll z=0;
            if (l<=mid[u]) z=max(z, qry(u*2, l, min(r, mid[u])));
            if (r>mid[u]) z=max(z, qry(u*2+1, max(mid[u]+1, l), r));
            return z;
        }
    }
    
    ll main(int n, int h, vector<ti4> a)
    {
        N=n; H=h; E=get<3>(a[0]);
        for (int i=1; i<=N; i++)
        {
            int X=get<0>(a[i-1]), Y=get<1>(a[i-1]), S=get<2>(a[i-1]);
            assert(E==get<3>(a[i-1]));
            A[i]={Y, X, S};
        }
        sort(A+1, A+1+N);
        seg::build(1, -MX, MX);
        int ptr=1;
        ll ans=0;
        for (int i=1; i<=N; i++)
        {
            int Y=get<0>(A[i]), j=i;
            while (j<N && get<0>(A[j+1])==Y && get<1>(A[j+1])-get<1>(A[j])<=E) j++;
            while (get<0>(A[ptr])<Y-E)
            {
                seg::del(1, get<1>(A[ptr]), dp[ptr]);
                ptr++;
            }
            ll z=0, sum=0;
            for (int k=i; k<=j; k++)
            {
                auto [y, X, S]=A[k];
                z=max(z, seg::qry(1, max(-MX, X-E), min(MX, X+E)));
                sum+=S;
            }
            z+=sum;
            for (int k=i; k<=j; k++)
            {
                auto [y, X, S]=A[k];
                dp[k]=z;
                seg::add(1, X, dp[k]);
            }
            ans=max(ans, z);
            i=j;
        }
        return ans;
    }
}
namespace sub3478
{
    const int MN=2e5+13, MX=5e4+13;
    const int inf32=1e9;
    int N, H;
    ti4 A[MN];
    ll dp[MN];
    
    namespace seg
    {
        int st[MX<<3], te[MX<<3], mid[MX<<3];
        set<pil> mx[MX<<3];
        void build(int u, int l, int r)
        {
            st[u]=l; te[u]=r; mid[u]=(st[u]+te[u])>>1;
            if (st[u]<te[u])
            {
                build(u*2, st[u], mid[u]);
                build(u*2+1, mid[u]+1, te[u]);
            }
        }
        void upd(int u, int p, pil x)
        {
            while (mx[u].size() && mx[u].rbegin()->se<=x.se) mx[u].erase(prev(mx[u].end()));
            mx[u].insert(x);
            if (st[u]==te[u]) return;
            else if (p<=mid[u]) upd(u*2, p, x);
            else upd(u*2+1, p, x);
        }
        ll qry(int u, int l, int r, int k)
        {
            if (st[u]==l && te[u]==r)
            {
                auto it=mx[u].lower_bound({k, -inf32});
                if (it==mx[u].end()) return 0;
                else return it->se;
            }
            ll z=0;
            if (l<=mid[u]) z=max(z, qry(u*2, l, min(r, mid[u]), k));
            if (r>mid[u]) z=max(z, qry(u*2+1, max(mid[u]+1, l), r, k));
            return z;
        }
    }
    
    ll main(int n, int h, vector<ti4> a)
    {
        N=n; H=h;
        for (int i=1; i<=N; i++)
        {
            auto [X, Y, S, E]=a[i-1];
            A[i]={Y, X, S, E};
        }
        sort(A+1, A+1+N);
        seg::build(1, -MX, MX);
        ll ans=0;
        A[0]={-inf32, -inf32, -inf32, -inf32};
        for (int i=1; i<=N; i++)
        {
            auto [Y, X, S, E]=A[i];
            //cerr<<i<<": "<<Y<<' '<<X<<' '<<S<<' '<<E<<endl;
            int ptr=lower_bound(A+1, A+1+N, ti4(Y-E, -inf32, -inf32, -inf32))-A;
            //cerr<<"PTR: "<<ptr<<endl;
            dp[i]=seg::qry(1, max(-MX, X-E), min(MX, X+E), ptr)+S;
            seg::upd(1, X, {i, dp[i]});
            ans=max(ans, dp[i]);
            //cerr<<"DP: "<<dp[i]<<endl;
        }
        return ans;
    }
}

int main()
{
    ios_base::sync_with_stdio(0); cin.tie(0);
    int N, H; cin>>N>>H;
    vector<ti4> A(N);
    int e=0; bool f=1;
    for (auto &[X, Y, S, E]:A)
    {
        cin>>X>>Y>>S>>E;
        if (e!=0 && e!=E) f=0;
        e=E;
    }
    if (f) cout<<sub1256::main(N, H, A)<<endl;
    else cout<<sub3478::main(N, H, A)<<endl;
    return 0;
}