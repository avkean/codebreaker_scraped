#include "artswap.h"
#include <vector>
#define fi first
#define se second
using namespace std;
using ll=long long;
using pii=pair<int, int>;
using pll=pair<ll, ll>;
#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
template<typename T> using pbds_set=tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

const int MN=5e4+13;
int n; ll e;
vector<pii> pre, suf;
int ans[MN];

ll dnc(int l, int r)
{
    if (l==r) return 0;
    int mid=(l+r)/2;
    vector<int> t;
    for (int i=l; i<=mid; i++) t.push_back(ans[i]);
    sort(t.begin(), t.end());
    ll z=dnc(l, mid)+dnc(mid+1, r);
    for (int i=mid+1; i<=r; i++) z+=t.end()-upper_bound(t.begin(), t.end(), ans[i]);
    return z;
}
void artswap(int N, ll E, int S, int Q)
{
    if (N==2)
    {
        if (E==0) { answer(1, 1); answer(2, 2); }
        else { answer(1, 2); answer(2, 1); }
        return;
    }
    n=N; e=E;
    for (int i=n-1; i>=2; i--)
    {
        ll ne=swap_pieces(1, i);
        if (ne<e) pre.push_back({i, (e-ne-1)/2});
        else suf.push_back({i, (ne-e-1)/2});
        assert(e==swap_pieces(1, i));
    }
    assert(pre.size()+suf.size()==n-2);
    ans[pre.size()+1]=1;
    pbds_set<int> st, rem;
    for (int i=1; i<=pre.size(); i++) rem.insert(i);
    for (auto [x, y]:pre)
    {
        int l=-1, r=rem.size()-1;
        while (l+1<r) // (l, r]
        {
            int mid=(l+r)/2, i=*rem.find_by_order(mid);
            if (i+st.size()-st.order_of_key(i)>=pre.size()-y) r=mid;
            else l=mid;
        }
        int i=*rem.find_by_order(r);
        ans[i]=x;
        st.insert(i);
        rem.erase(i);
    }
    st.clear(); rem.clear();
    for (int i=pre.size()+2; i<n; i++) rem.insert(i);
    for (auto [x, y]:suf)
    {
        int l=0, r=rem.size();
        while (l+1<r) // [l, r)
        {
            int mid=(l+r)/2, i=*rem.find_by_order(mid);
            if (i-st.order_of_key(i+1)<=y+pre.size()+2) l=mid;
            else r=mid;
        }
        int i=*rem.find_by_order(l);
        ans[i]=x;
        st.insert(i);
        rem.erase(i);
    }
    ll cur=dnc(1, n-1);
    bool f=0;
    for (int i=1; i<=n; i++)
    {
        if (cur+n-i==e) { f=1; answer(i, n); }
        else if (!f) answer(i, ans[i]);
        else answer(i, ans[i-1]);
    }
}