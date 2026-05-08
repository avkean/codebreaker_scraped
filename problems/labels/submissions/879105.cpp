/*******************
* what  the  sigma *
********************/
#include <iostream>
#include <vector>
#include <map>
#include <chrono>
#include <set>
#include <queue>
#include <algorithm>
#include <stack>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
#define ordered_set(x) tree<x, null_type, less<x>, rb_tree_tag, tree_order_statistics_node_update>
using namespace std;
#define lgm cin.tie(0)->sync_with_stdio(0);
#define be(x) x.begin(),x.end()
#define ve vector
#define ll long long
#define ld long double
bool enabledb=0;
#define DB(CODE) cout<<'\t'<<CODE<<endl;
#define SP <<' '<<
#define ull unsigned ll
#define f first
#define s second
#define pii pair<int, int>
#define tii tuple<int,int,int>
#define pll pair<ll,ll>
#define tll tuple<ll,ll,ll>
#define sz(x) ((int)x.size())
#define pb push_back
const ll mod = 1e9+7,maxn=200005;
const ll INF=(ll)9e18;
signed main() {
    lgm;
    int n;
    cin >> n;
    ve<int> a(n-1);
    int cur=0;
    int mn=0;
    for (int i=0;i<n-1;i++) {
        cin >> a[i];
        cur+=a[i];
        mn=min(mn,cur);
    }
    mn=-mn+1;
    cur=0;
    ve<int> b(n);
    b[0]=mn;
    for (int i=0;i<n-1;i++) {
        cur+=a[i];
        b[i+1]=mn+cur;
    }
    int mx=0;
    for (int i=0;i<n;i++) {
        mx=max(mx,b[i]);
    }
    if (mx!=n) {
        cout << "-1";
    } else {
        for (auto i:b) {
            cout << i << ' ';
        }
    }
}