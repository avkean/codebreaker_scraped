#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb(a) push_back(a)
#define pp pop_back
#define mp(a, b) make_pair(a, b)
struct node {
    node *left, *right;
    int S, E, M, val;
    node (int _s, int _e) : S(_s), E(_e) {
        val=0;
        if (S==E) return;
        M=(S+E)/2;
        left=new node(S, M);
        right=new node(M+1, E);
    }
    int qry (int l, int r) {
        if (l>E || r<S) return 0;
        if (l<=S && E<=r) return val;
        return left->qry(l, r)+right->qry(l, r);
    }
    void upd (int p, int v) {
        if (S==E) {
            val=v;
            return;
        }
        int M=(S+E)/2;
        if (p<=M) left->upd(p, v);
        else right->upd(p, v);
        val=left->val+right->val;
    }
} *root;
int32_t main(){
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int n, q, l, r, j;
    cin >> n >> q;
    int b[n+1], ans[q];
    for (int i=1; i<=n; i++) cin >> b[i];
    priority_queue <pair <int, pair <int, int> >, vector <pair <int, pair <int, int> > >, greater <pair <int, pair <int, int> > > > pq;
    for (int i=0; i<q; i++) {
        cin >> l >> r;
        pq.push(mp(r, mp(l, i)));
    }
    int cur=1;
    map <int, int> m1, m2, m3;
    root=new node(1, n);
    for (int i=0; i<q; i++) {
        l=pq.top().second.first;
        r=pq.top().first;
        j=pq.top().second.second;
        while (cur<=r) {
            if (m1.count(b[cur])) {
                root->upd(m1[b[cur]], 0);
            }
            if (m2.count(b[cur])) {
                root->upd(m2[b[cur]], -1);
                m1[b[cur]]=m2[b[cur]];
            }
            if (m3.count(b[cur])) {
                root->upd(m3[b[cur]], 1);
                m2[b[cur]]=m3[b[cur]];
            }
            m3[b[cur]]=cur;
            cur++;
        }
        ans[j]=root->qry(l, r);
        pq.pop();
    }
    for (int i=0; i<q; i++) cout << ans[i] << "\n";
    return 0;
}