#include <iostream>
#include <tuple>
#include <vector>
#include <cassert>
using namespace std;
using ll=long long;
using pil=pair<int, ll>;
using ti2l=tuple<int, int, ll>;

const int MN=2013;
const ll inf64=1e18;
int N, M, mx; ll K;
ll dp[MN][2][2];
vector<ti2l> vec;
vector<pil> rgt[MN];

namespace seg0
{
    int st[MN<<2], te[MN<<2], mid[MN<<2];
    ll mx[MN<<2], lz[MN<<2];
    void build(int u, int l, int r)
    {
        st[u]=l; te[u]=r; mid[u]=(st[u]+te[u])>>1;
        mx[u]=lz[u]=0;
        if (l<r)
        {
            build(u*2, st[u], mid[u]);
            build(u*2+1, mid[u]+1, te[u]);
        }
    }
    void prop(int u)
    {
        if (!lz[u]) return;
        mx[u*2]+=lz[u];
        lz[u*2]+=lz[u];
        mx[u*2+1]+=lz[u];
        lz[u*2+1]+=lz[u];
        lz[u]=0;
    }
    void set(int u, int p, ll x)
    {
        if (st[u]==te[u])
        {
            mx[u]=x;
            return;
        }
        prop(u);
        if (p<=mid[u]) set(u*2, p, x);
        else set(u*2+1, p, x);
        mx[u]=max(mx[u*2], mx[u*2+1]);
    }
    void upd(int u, int l, int r, ll x)
    {
        if (st[u]==l && te[u]==r)
        {
            mx[u]+=x;
            lz[u]+=x;
            return;
        }
        prop(u);
        if (l<=mid[u]) upd(u*2, l, min(r, mid[u]), x);
        if (r>mid[u]) upd(u*2+1, max(mid[u]+1, l), r, x);
        mx[u]=max(mx[u*2], mx[u*2+1]);
    }
    ll qry(int u, int l, int r)
    {
        if (st[u]==l && te[u]==r) return mx[u];
        prop(u);
        ll z=-inf64;
        if (l<=mid[u]) z=max(z, qry(u*2, l, min(r, mid[u])));
        if (r>mid[u]) z=max(z, qry(u*2+1, max(l, mid[u]+1), r));
        return z;
    }
}
namespace seg1
{
    int st[MN<<2], te[MN<<2], mid[MN<<2];
    ll mx[MN<<2], lz[MN<<2];
    void build(int u, int l, int r)
    {
        st[u]=l; te[u]=r; mid[u]=(st[u]+te[u])>>1;
        mx[u]=lz[u]=0;
        if (l<r)
        {
            build(u*2, st[u], mid[u]);
            build(u*2+1, mid[u]+1, te[u]);
        }
    }
    void prop(int u)
    {
        if (!lz[u]) return;
        mx[u*2]+=lz[u];
        lz[u*2]+=lz[u];
        mx[u*2+1]+=lz[u];
        lz[u*2+1]+=lz[u];
        lz[u]=0;
    }
    void set(int u, int p, ll x)
    {
        if (st[u]==te[u])
        {
            mx[u]=x;
            return;
        }
        prop(u);
        if (p<=mid[u]) set(u*2, p, x);
        else set(u*2+1, p, x);
        mx[u]=max(mx[u*2], mx[u*2+1]);
    }
    void upd(int u, int l, int r, ll x)
    {
        if (st[u]==l && te[u]==r)
        {
            mx[u]+=x;
            lz[u]+=x;
            return;
        }
        prop(u);
        if (l<=mid[u]) upd(u*2, l, min(r, mid[u]), x);
        if (r>mid[u]) upd(u*2+1, max(mid[u]+1, l), r, x);
        mx[u]=max(mx[u*2], mx[u*2+1]);
    }
    ll qry(int u, int l, int r)
    {
        if (st[u]==l && te[u]==r) return mx[u];
        prop(u);
        ll z=-inf64;
        if (l<=mid[u]) z=max(z, qry(u*2, l, min(r, mid[u])));
        if (r>mid[u]) z=max(z, qry(u*2+1, max(l, mid[u]+1), r));
        return z;
    }
}

ll f(int l, int r)
{
    ll z=0;
    for (auto [L, R, C]:vec) if (l<=L && R<=r) z+=C;
    return z;
}

int main()
{
    cin>>M>>N>>K; K*=-1;
    while (M--)
    {
        int L, R; ll C; cin>>L>>R>>C; K+=C;
        vec.push_back({L, R, C});
        rgt[R].push_back({L, C});
        mx=max(mx, R-L+1);
    }
    dp[0][0][0]=0; dp[0][0][1]=-inf64;
    for (int i=1; i<=N; i++)
    {
        dp[i][0][0]=f(1, i);
        if (i>=mx) dp[i][0][1]=dp[i][0][0];
        else dp[i][0][1]=-inf64;
    }
    for (int j=1; j<=N; j++)
    {
        seg0::build(1, 1, N);
        seg1::build(1, 1, N);
        for (int i=max(j, 1); i<=N; i++)
        {
            for (auto [L, C]:rgt[i])
            {
                if (j<L)
                {
                    seg0::upd(1, j, L-1, C);
                    seg1::upd(1, j, L-1, C);
                }
            }
            dp[i][j&1][0]=dp[i-1][(j-1)&1][0];
            dp[i][j&1][1]=dp[i-1][(j-1)&1][1];
            if (j<i)
            {
                dp[i][j&1][0]=max(dp[i][j&1][0], seg0::qry(1, j, i-1));
                dp[i][j&1][1]=max(dp[i][j&1][1], seg1::qry(1, j, i-1));
                if (j<=i-mx)
                {
                    dp[i][j&1][1]=max(dp[i][j&1][1], seg0::qry(1, j, i-mx));
                }
            }
            seg0::set(1, i, dp[i][j&1][0]);
            seg1::set(1, i, dp[i][j&1][1]);
        }
        if (dp[N][j&1][1]<K)
        {
            cout<<j-1<<endl;
            return 0;
        }
    }
    cout<<N<<endl;
    return 0;
}