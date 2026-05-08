#include <bits/stdc++.h>
#define pii pair<int, int>
using namespace std;
// No no no, you’re not cool, on any day; sound smart, only in words, you’re so good; you got some nerve, like J J; bang bang (bang bang bang bang bang~)  ~ Park Sieun, Teddy Bear
const int INF = 1e6;
struct node{
    int s, e, m, lazy;
    pii val;
    node *l, *r;
    node(int s, int e): s(s), e(e), m((s+e)/2), val({0, s}), lazy(0){
        if (s != e){
            l = new node(s, m);
            r = new node(m+1, e);
        }
    }
    void prop(){
        if (lazy == 0) return;
        val.first += lazy;
        if (s != e){
            l->lazy += lazy;
            r->lazy += lazy;
        }
        lazy = 0;
    }
    void update(int x, int y, int v){
        if (s==x && e==y){
            lazy += v;
            return;
        }
        if (y <= m) l->update(x, y, v);
        else if (x > m) r->update(x, y, v);
        else l->update(x, m, v), r->update(m+1, y, v);
        l->prop(); r->prop();
        val = min(l->val, r->val);
    }
    pii getMin(){
        prop();
        return val;
    }
} *root;
vector<vector<int>> ST;
inline int MSB(unsigned int x) { return 32-__builtin_clz(x); }
void constructST(int N, int a[]){
    int K = MSB(N);
    ST.resize(K);
    ST[0] = vector<int>(a, a+N);
    for (int k = 1; k < K; ++k) 
        for (int i = 0; i+(1<<k) <= N; ++i) 
            ST[k].push_back(min(ST[k-1][i], ST[k-1][i+(1<<(k-1))]));
}
int rmq(int x, int y) {
    int k = MSB(y-x+1) - 1;
    return min(ST[k][x], ST[k][y-(1<<k)+1]);
}
const int N = 500010;
int fw[N];
void update(int x, int v) {
    for (; x<=N; x+=x&(-x)) fw[x] += v; 
}
int sum(int x) {
    int res = 0;
    for(; x; x-=x&(-x)) res += fw[x];
    return res;
}
int A[500001];
vector<pii> queries;
vector<pii> rlist[500001];
int ptr[500001];
int earliest[1000001]; // 0 means before any change
int changePointsY[500001];
pii ans[500001];
main(){
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n; cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> A[i];
        update(A[i], 1);
        changePointsY[A[i]-1] = A[i]-1-sum(A[i]-1);
    }
    int q; cin >> q;
    for (int i = 0; i < q; i++){
        int a, b, c, d; cin >> a >> b >> c >> d;
        queries.push_back({a, b});
        rlist[a].push_back({b, queries.size()-1});
        queries.push_back({c, d});
        rlist[c].push_back({d, queries.size()-1});
    }
    root = new node(0, n);
    for (int i = 0; i <= n; i++) {
        sort(rlist[i].begin(), rlist[i].end());
        ptr[i] = rlist[i].size() - 1;
        if (ptr[i] == -1) root->update(i, i, INF);
        else root->update(i, i, i-rlist[i].rbegin()->first);
    }
    for (int i = 0; i <= n; i++){
        if (i != 0) root->update(A[i], n, -1);
        while (root->getMin().first == 0){
            int r = root->getMin().second;
            earliest[rlist[r][ptr[r]].second] = i;
            ptr[r]--;
            if (ptr[r] == -1) root->update(r, r, INF);
            else root->update(r, r, rlist[r][ptr[r]+1].first - rlist[r][ptr[r]].first);
        }
    }
    constructST(n+1, A);
    for (int i = 0; i < queries.size(); i+=2){
        int x = earliest[i], y = earliest[i+1];
        pii & tans = ans[i/2];
        if (x > y) swap(x, y);
        if (x == y) tans = min(queries[i], queries[i+1]);
        else {
            tans.first = rmq(x+1, y)-1;
            if (tans.first == 0) tans.second = 0;
            else tans.second = changePointsY[tans.first];
            tans = min({tans, queries[i], queries[i+1]});
        }
    }
    for (int i = 0; i < q; i++){
        cout << ans[i].first << ' ' << ans[i].second << '\n';
    }
}