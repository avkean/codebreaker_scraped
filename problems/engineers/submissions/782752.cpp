#include "bits/stdc++.h"
#include "engineers.h"
using namespace std;

vector<int> adj[200000], child[200000];
int pre[200000], post[200000], cnt, leaves;
set<int> s;

void dfs(int x, int p) {
    pre[x] = cnt++;
    for(int i : adj[x]) if(i != p) {
        dfs(i, x);
        child[pre[x]].push_back(pre[i]);
    }
    post[pre[x]] = cnt-1;
}

void add(int x) { // x is preorder value
    auto it = s.lower_bound(x);
    int prv = -1, nxt = -1;
    if(it != s.end()) nxt = *it;
    if(it != s.begin()) prv = *prev(it);
    if(nxt != -1 && prv != -1) leaves -= nxt > post[prv];
    if(prv != -1) leaves += x > post[prv];
    if(nxt != -1) leaves += nxt > post[x];
    s.insert(x);
}

void rem(int x) { // x is preorder value
    s.erase(x);
    auto it = s.lower_bound(x);
    int prv = -1, nxt = -1;
    if(it != s.end()) nxt = *it;
    if(it != s.begin()) prv = *prev(it);
    if(nxt != -1 && prv != -1) leaves += nxt > post[prv];
    if(prv != -1) leaves -= x > post[prv];
    if(nxt != -1) leaves -= nxt > post[x];
}

int calc() {
    if(s.size() <= 2) return s.size();
    int tmp = leaves+1; // add rightmost
    int u1 = *s.begin(), u2 = *++s.begin(), uk = *s.rbegin();
    if(uk <= post[u1]) {
        int pos = *--upper_bound(child[u1].begin(), child[u1].end(), u2);
        if(uk <= post[pos]) tmp++;
    }
    return (tmp+1)/2;
}

int solve(int n, int d, std::vector<int> c, std::vector<int> p, std::vector<int> q) {
    for(int i = 0; i < n-1; i++) {
        adj[p[i]].push_back(q[i]);
        adj[q[i]].push_back(p[i]);
    }
    pair<int, int> a[n];
    for(int i = 0; i < n; i++) a[i] = {c[i], i};
    sort(a, a+n);
    dfs(0, -1);
    int ans = n, idx = 0;
    for(int i = n-1; i >= 0; i--) if(a[i].first > a[0].first + d) {
        add(pre[a[i].second]); idx = i;
    }
    ans = calc();
    for(int i = 1; i < n; i++) {
        add(pre[a[i-1].second]);
        while(idx < n && a[idx].first <= a[i].first + d) {
            rem(pre[a[idx].second]); idx++;
        }
        ans = min(ans, calc());
    }
    return ans;
}