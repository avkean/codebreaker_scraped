#include <iostream>
#include <vector>
#include <cassert>
using namespace std;
using pii=pair<int, int>;

const int MN=5e5+13;
const int inf32=1e9;
int N, M, Q;
vector<int> rng[MN];
vector<pii> qry[MN];
string ans[MN];

namespace seg
{
    int st[MN<<2], te[MN<<2], mid[MN<<2];
    int lz[MN<<2];
    void build(int u, int l, int r)
    {
        st[u]=l; te[u]=r; mid[u]=(st[u]+te[u])>>1;
        if (st[u]<te[u])
        {
            build(u*2, st[u], mid[u]);
            build(u*2+1, mid[u]+1, te[u]);
        }
    }
    void prop(int u)
    {
        if (!lz[u]) return;
        lz[u*2]=max(lz[u*2], lz[u]);
        lz[u*2+1]=max(lz[u*2+1], lz[u]);
    }
    void upd(int u, int l, int r, int x)
    {
        if (st[u]==l && te[u]==r)
        {
            lz[u]=max(lz[u], x);
            //cerr<<st[u]<<" TO "<<te[u]<<": "<<lz[u]<<endl;
            return;
        }
        prop(u);
        if (l<=mid[u]) upd(u*2, l, min(r, mid[u]), x);
        if (r>mid[u]) upd(u*2+1, max(mid[u]+1, l), r, x);
        assert(lz[u]<=lz[u*2] && lz[u]<=lz[u*2+1]);
        lz[u]=min(lz[u*2], lz[u*2+1]);
    }
    int qry(int u, int l, int r)
    {
        if (st[u]==l && te[u]==r) return lz[u];
        prop(u);
        int z=inf32;
        if (l<=mid[u]) z=min(z, qry(u*2, l, min(r, mid[u])));
        if (r>mid[u]) z=min(z, qry(u*2+1, max(mid[u]+1, l), r));
        return z;
    }
}

int main()
{
	ios_base::sync_with_stdio(0); cin.tie(0);
    cin>>N>>M>>Q;
    while (M--)
    {
        int L, R; cin>>L>>R;
        rng[R].push_back(L);
    }
    for (int i=1; i<=Q; i++)
    {
        int L, R; cin>>L>>R;
        qry[R].push_back({L, i});
    }
    seg::build(1, 1, N);
    for (int R=1; R<=N; R++)
    {
        for (int L:rng[R])
        {
            //cerr<<"UPD "<<L<<' '<<R<<' '<<L<<endl;
            seg::upd(1, L, R, L);
        }
        for (auto [L, i]:qry[R])
        {
            int z=seg::qry(1, L, R);
            //cerr<<"QRY "<<L<<' '<<R<<": "<<z<<endl;
            if (z>=L) ans[i]="YES";
            else ans[i]="NO";
        }
    }
    for (int i=1; i<=Q; i++) cout<<ans[i]<<endl;
    return 0;
}