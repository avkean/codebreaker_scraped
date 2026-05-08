#include <iostream>
#include <vector>
#include <tuple>
#include <cassert>
using namespace std;
using pii=pair<int, int>;
using ti3=tuple<int, int, int>;

const int MN=2013;
int N, M;
vector<ti3> R, B;
int req, dsu[MN];

int find(int x)
{
    if (dsu[x]==x) return x;
    else return dsu[x]=find(dsu[x]);
}
bool unite(int x, int y)
{
    x=find(x); y=find(y);
    if (x==y) return 0;
    dsu[y]=x;
    return 1;
}
int get(bool f)
{
    for (int i=1; i<=N; i++) dsu[i]=i;
    int z=0;
    if (f) for (auto [u, v, t]:R) z+=unite(u, v);
    else for (auto [u, v, t]:B) z+=unite(u, v);
    return z;
}

int main()
{
    cin>>N>>M;
    for (int i=1; i<=M; i++)
    {
        int U, V, W; cin>>U>>V>>W;
        if (W) R.push_back({U, V, i});
        else B.push_back({U, V, i});
    }
    req=(N-1)/2;
    if (N%2==0 || get(0)<req || get(1)<req)
    {
        cout<<"NO"<<endl;
        return 0;
    }
    cout<<"YES"<<endl;
    for (int i=1; i<=N; i++) dsu[i]=i;
    int cnt=0;
    for (auto [u, v, t]:R) cnt+=unite(u, v);
    vector<ti3> b1, b2;
    for (auto [u, v, t]:B)
    {
        if (cnt==N-1) break;
        if (unite(u, v)) b1.push_back({u, v, t});
        else b2.push_back({u, v, t});
    }
    vector<int> z;
    for (int i=1; i<=N; i++) dsu[i]=i;
    cnt=0; int cr=0;
    for (auto [u, v, t]:b1)
    {
        assert(unite(u, v)==1);
        z.push_back(t);
        cnt++;
    }
    for (auto [u, v, t]:R)
    {
        if (cr==req) break;
        if (unite(u, v))
        {
            z.push_back(t);
            cr++;
            cnt++;
        }
    }
    for (auto [u, v, t]:b2)
    {
        if (cnt==N-1) break;
        if (unite(u, v))
        {
            z.push_back(t);
            cnt++;
        }
    }
    for (int i:z) cout<<i-1<<' '; cout<<endl;
    return 0;
}