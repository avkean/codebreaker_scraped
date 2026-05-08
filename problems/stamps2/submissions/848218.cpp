#include <bits/stdc++.h>
#define debug(x) if(dd) cout << #x << " is " << x << endl;
#define int long long
using namespace std;
const int maxN = 2e6 + 5;
const int INF = 2e18;
bool dd = 0;
struct Fenwick{
    int fw[maxN];
    Fenwick(){
        memset(fw, 0, sizeof(fw));
    }
    void upd(int k, int v){
        k++;
        for(k;k<maxN;k += (k & (-k))){
            fw[k] += v;
        }
    }
    int qry(int x){
        int vl = 0;
        x++;
        for(x;x>0;x-=(x & (-x))){
            vl += fw[x];
        }
        return vl;
    }
}*fw1, *fw2;
main(){
    fw1 = new Fenwick();
    fw2 = new Fenwick();
    int N, X;
    cin >> N >> X;
    int A[4 * N], C[2 * N];
    for(int i=0;i<2*N;i++){
        cin >> A[i];
        A[2 * N + i] = A[i];
    }
    for(int i=0;i<2*N;i++) cin >> C[i];
    bool vis[N+5];
    memset(vis, 0, sizeof(vis));
    for(int i=0;i<2*N;i++){
        if(vis[A[i]]){
            fw2->upd(i, 1);
        }
        else{
            fw1->upd(i, 1);
            vis[A[i]] = 1;
        }
    }
    int curval = 0;
    memset(vis, 0, sizeof(vis));
    for(int i=0;i<2*N;i++){
        if(!vis[A[i]]){
            vis[A[i]] = 1;
        }
        else{
            curval += fw1->qry(i);
        }
    }
    vector<pair<int, int>> V;
    V.push_back({curval, C[0]});
    deque<int> ps[N+5];
    for(int i=0;i<2*N;i++){
        ps[A[i]].push_back(i);
    }
    for(int i=0;i<2*N-1;i++){
        //move i to the back
        curval -= fw1->qry(ps[A[i]][1]);
        debug(fw1->qry(ps[A[i]][1]))
        debug(fw2->qry(ps[A[i]][0]) - fw2->qry(ps[A[i]][1]))
        curval += fw2->qry(ps[A[i]][0]) - fw2->qry(ps[A[i]][1] - 1);
        curval += N; 
        //update fw1, fw2
        fw2->upd(ps[A[i]][1], -1);
        fw2->upd(2 * N + i, 1);
        fw1->upd(ps[A[i]][0], -1);
        fw1->upd(ps[A[i]][1], 1);
        ps[A[i]].pop_front();
        ps[A[i]].push_back(2 * N + i);
        V.push_back({curval, C[i+1]});
    }
    int Q;
    cin >> Q;
    pair<int, int> K[Q];
    for(int i=0;i<Q;i++){
        cin >> K[i].first;
        K[i].second = i;
    }
    int ans[Q];
    sort(K, K + Q, greater<pair<int, int>>());
    sort(V.begin(), V.end(), greater<pair<int, int>>());
    int def = INF;
    int cidx = 0;
    int mn = INF;
    for(auto [Kq, idx]: K){
        while(cidx != V.size() && V[cidx].first >= Kq){
            mn = min(mn, V[cidx].second);
            cidx++;
        }
        ans[idx] = mn;
    }
    reverse(V.begin(), V.end());
    reverse(K, K+Q);
    def = INF;
    cidx = 0;
    for(auto [Kq, idx]: K){
        while(cidx != V.size() && V[cidx].first <= Kq){
            debug(V[cidx].first)
            debug(V[cidx].second)
            def = min(def, V[cidx].second - V[cidx].first * X);
            cidx++;
        }
        ans[idx] = min(ans[idx], def + X * Kq);
        debug(def + X * Kq);
    }
    for(int i=0;i<Q;i++) cout << ans[i] << '\n';
}   