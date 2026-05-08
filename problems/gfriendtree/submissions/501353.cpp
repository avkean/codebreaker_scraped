#include <iostream>
#include <vector>
#define int long long
using namespace std;

const int N=1000013, M=200013;
int n, m;
vector<int> s[N];
int a[N], b[N];
int seq[N], pre[N], post[N], idx=0;

struct SEG
{
	int l, r, mid;
    int vsum, vmax;
    SEG *lptr, *rptr;
    
    SEG(int L, int R)
    {
        l=L; r=R; mid=(l+r)>>1;
        vsum=vmax=0;
        lptr=rptr=nullptr;
    }
    void build()
    {
        if (lptr==nullptr) lptr=new SEG(l, mid);
        if (rptr==nullptr) rptr=new SEG(mid+1, r);
    }
    void update(int pos, int val)
    {
        if (l==r)
        {
            vsum=vmax=val;
            return;
        }
        build();
        if (pos<=mid) lptr->update(pos, val);
        else rptr->update(pos, val);
        vsum=lptr->vsum+rptr->vsum;
        vmax=max(lptr->vmax, rptr->vmax);
    }
    int query_sum(int x, int y)
    {
        if (l==x && r==y) return vsum;
        build();
        if (y<=mid) return lptr->query_sum(x, y);
        else if (x>mid) return rptr->query_sum(x, y);
        else return lptr->query_sum(x, mid)+rptr->query_sum(mid+1, y);
    }
    int query_max(int x, int y)
    {
        if (l==x && r==y) return vmax;
        build();
        if (y<=mid) return lptr->query_max(x, y);
        else if (x>mid) return rptr->query_max(x, y);
        else return max(lptr->query_max(x, mid), rptr->query_max(mid+1, y));
    }
} *seg[M];
struct HLD
{
    int dep[N], p[N], sz[N];
    int heavy[N], head[N];
    
    HLD()
    {
        for (int i=0; i<n; i++) heavy[i]=-1;
        p[0]=0; dfs_sz(0);
        dfs_hl(0, 0);
    }
    void dfs_sz(int u)
    {
        sz[u]=1;
        for (auto v:s[u]) if (v!=p[u])
        {
            dep[v]=dep[u]+1; p[v]=u;
            dfs_sz(v);
            if (heavy[u]==-1 || sz[heavy[u]]<sz[v]) heavy[u]=v;
            sz[u]+=sz[v];
        }
    }
    void dfs_hl(int u, int H)
    {
        seq[idx]=u; pre[u]=idx++;
        head[u]=H;
        if (heavy[u]!=-1) dfs_hl(heavy[u], H);
        for (auto v:s[u]) if (v!=p[u] && v!=heavy[u]) dfs_hl(v, v);
        post[u]=idx-1;
    }
    int query_sum(int x, int y)
    {
        int t=a[x];
        int fx=head[x], fy=head[y]; int ans=0;
        while (fx!=fy)
        {
            if (dep[fx]<dep[fy])
            {
                swap(x, y);
                swap(fx, fy);
            }
            ans+=seg[t]->query_sum(pre[fx], pre[x]);
            x=p[fx]; fx=head[x];
        }
        if (dep[x]>dep[y]) swap(x, y);
        return ans+seg[t]->query_sum(pre[x], pre[y]);
    }
    int query_max(int x, int y)
    {
        int t=a[x];
        int fx=head[x], fy=head[y]; int ans=0;
        while (fx!=fy)
        {
            if (dep[fx]<dep[fy])
            {
                swap(x, y);
                swap(fx, fy);
            }
            ans=max(ans, seg[t]->query_max(pre[fx], pre[x]));
            x=p[fx]; fx=head[x];
        }
        if (dep[x]>dep[y]) swap(x, y);
        return max(ans, seg[t]->query_max(pre[x], pre[y]));
    }
} *hld;

main()
{
	ios_base::sync_with_stdio(0); cin.tie(0);
    cin>>n>>m;
    for (int i=0; i<n-1; i++)
    {
        int u, v; cin>>u>>v; u--; v--;
        s[u].push_back(v);
        s[v].push_back(u);
    }
    for (int i=0; i<n; i++) cin>>b[i]>>a[i];
    
    hld=new HLD();
    for (int i=0; i<M; i++) seg[i]=nullptr;
    for (int i=0; i<n; i++)
	{
		if (seg[a[i]]==nullptr) seg[a[i]]=new SEG(0, n-1);
		seg[a[i]]->update(pre[i], b[i]);
	}
    while (m--)
    {
        int t, x, y; cin>>t>>x>>y; x--;
        if (t==1)
        {
            seg[a[x]]->update(pre[x], 0);
            a[x]=y;
			if (seg[a[x]]==nullptr) seg[a[x]]=new SEG(0, n-1);
            seg[a[x]]->update(pre[x], b[x]);
        }
        else if (t==2)
        {
            b[x]=y;
            seg[a[x]]->update(pre[x], b[x]);
        }
        else if (t==3)
        {
            y--;
            cout<<hld->query_sum(x, y)<<endl;
        }
        else
        {
            y--;
            cout<<hld->query_max(x, y)<<endl;
        }
    }
    return 0;
}