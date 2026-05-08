#include <iostream>
#include <vector>
#include <cassert>
#include <set>
#include <tuple>
#include <algorithm>
using namespace std;
using pii=pair<int, int>;
using ti3=tuple<int, int, int>;

const int MN=2e6+13;
int n, m, sz[MN];
vector<int> st[MN], te[MN], t;
vector<ti3> q;
int v[MN];
bool f[MN]; int c=0;
set<int> s;

void discretize()
{
    sort(t.begin(), t.end());
    t.erase(unique(t.begin(), t.end()), t.end());
    //for (int i:t) cerr<<i<<' '; cerr<<endl;
    for (int i=1; i<t.size(); i++) sz[i]=t[i]-t[i-1];
    //for (int i=1; i<t.size(); i++) cerr<<sz[i]<<' '; cerr<<endl;
    n=t.size()-1;
    for (auto &[l, r, x]:q)
    {
        l=lower_bound(t.begin(), t.end(), l)-t.begin()+1;
        r=lower_bound(t.begin(), t.end(), r)-t.begin()+1;
    }
}
void upd(int id, int x)
{
    if (id==0) return;
    //cerr<<id<<" SET TO "<<x<<endl;
    c+=x-f[id];
    f[id]=x;
}
void add(int id)
{
    //cerr<<"ADDING "<<id<<endl;
    assert(s.find(id)==s.end());
    auto it=s.lower_bound(id);
    int r=*it, l=*(--it);
    upd(l, bool(v[l]<=v[id])); upd(id, bool(v[id]<=v[r]));
    s.insert(id);
}
void del(int id)
{
    //cerr<<"DELING "<<id<<endl;
    assert(s.find(id)!=s.end());
    s.erase(id);
    auto it=s.lower_bound(id);
    int r=*it, l=*(--it);
    upd(l, bool(v[l]<=v[r])); upd(id, 0);
}

int main()
{
    cin>>n>>m;
    for (int i=0; i<m; i++)
    {
        int l, r; cin>>l>>r>>v[i+1]; r++;
        q.push_back({l, r, v[i+1]});
        t.push_back(l);
        t.push_back(r);
    }
    discretize();
    for (int i=0; i<m; i++)
    {
        auto [l, r, x]=q[i];
        //cerr<<l<<' '<<r<<endl;
        st[l].push_back(i+1);
        te[r].push_back(i+1);
    }
    s.insert(0); s.insert(n+1);
    int z=0;
    for (int i=1; i<=n; i++)
    {
        for (int id:st[i]) add(id);
        for (int id:te[i]) del(id);
        if (s.size()>2 && c==0)
        {
            //cerr<<i<<": ";
            //for (int j:s) cerr<<j<<' '; cerr<<endl;
            z+=sz[i];
        }
    }
    cout<<z<<endl;
    return 0;
}