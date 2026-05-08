#include <bits/stdc++.h>
using namespace std;
#define int long long

// ─── Lazy segment tree: range add, range sum ───────────────────────────────
struct Node {
    int start, end, m;
    int val = 0, lazy = 0;
    Node *l, *r;

    Node(int _s, int _e) : start(_s), end(_e), m((_s+_e)/2), val(0), lazy(0) {
        if (start != end) {
            l = new Node(start, m);
            r = new Node(m+1, end);
        }
    }

    void prop() {
        if (!lazy) return;
        val += lazy * (end - start + 1);
        if (start != end) { l->lazy += lazy; r->lazy += lazy; }
        lazy = 0;
    }

    void update(int i, int j, int k) {
        prop();
        if (i > j) return;
        if (start == i && end == j) { lazy += k; return; }
        if (j <= m)       l->update(i, j, k);
        else if (i > m)   r->update(i, j, k);
        else { l->update(i, m, k); r->update(m+1, j, k); }
        l->prop(); r->prop();
        val = l->val + r->val;
    }

    int query(int i, int j) {
        prop();
        if (i > j) return 0;
        if (start == i && end == j) return val;
        if (j <= m)     return l->query(i, j);
        if (i > m)      return r->query(i, j);
        return l->query(i, m) + r->query(m+1, j);
    }
};

// ─── Tree globals ──────────────────────────────────────────────────────────
const int MAXN = 100005;
const int LOG  = 17;

int n, m;
int a[MAXN];
vector<int> adj[MAXN];

int depth[MAXN];
int subtreesize[MAXN];
int directpar[MAXN];
int heavypar[MAXN];   // head of heavy chain
int pre[MAXN];        // DFS entry (1-indexed counter)
int post[MAXN];       // DFS exit
int up[MAXN][LOG];    // binary lifting table
int counter_dfs = 0;

int currentRoot = 1;
Node *seg;

// ─── DFS 1: subtree sizes, heavy child ordering ───────────────────────────
void dfs_ss(int node, int par) {
    if (adj[node].size() >= 2 && adj[node][0] == par)
        swap(adj[node][0], adj[node][1]);
    subtreesize[node] = 1;
    for (auto &child : adj[node]) {
        if (child == par) continue;
        depth[child] = depth[node] + 1;
        directpar[child] = node;
        dfs_ss(child, node);
        subtreesize[node] += subtreesize[child];
        if (subtreesize[child] > subtreesize[adj[node][0]])
            swap(adj[node][0], child);
    }
}

// ─── DFS 2: HLD preorder labels ───────────────────────────────────────────
void dfs_hld(int node, int par) {
    pre[node] = ++counter_dfs;
    for (auto child : adj[node]) {
        if (child == par) continue;
        heavypar[child] = (child == adj[node][0]) ? heavypar[node] : child;
        dfs_hld(child, node);
    }
    post[node] = counter_dfs;
}

// ─── Binary lifting setup ─────────────────────────────────────────────────
void build_lifting() {
    up[1][0] = 1;
    for (int v = 2; v <= n; v++) up[v][0] = directpar[v];
    for (int j = 1; j < LOG; j++)
        for (int v = 1; v <= n; v++)
            up[v][j] = up[up[v][j-1]][j-1];
}

// ─── LCA in the ORIGINAL rooted tree (root=1) ────────────────────────────
int lca(int u, int v) {
    if (depth[u] < depth[v]) swap(u, v);
    int diff = depth[u] - depth[v];
    for (int j = 0; j < LOG; j++)
        if ((diff >> j) & 1) u = up[u][j];
    if (u == v) return u;
    for (int j = LOG-1; j >= 0; j--)
        if (up[u][j] != up[v][j]) { u = up[u][j]; v = up[v][j]; }
    return up[u][0];
}

// ─── Ancestor check (O(1)) ───────────────────────────────────────────────
bool isAncestor(int u, int v) {
    // Is u an ancestor of v in the ORIGINAL tree?
    return pre[u] <= pre[v] && post[v] <= post[u];
}

// ─── Lift k steps from v ─────────────────────────────────────────────────
int kthAncestor(int v, int k) {
    for (int j = 0; j < LOG; j++)
        if ((k >> j) & 1) v = up[v][j];
    return v;
}

// ─── LCA in the VIRTUAL rerooted tree ─────────────────────────────────────
// The virtual LCA of u,v when root = r is:
//   one of: lca(u,v), lca(u,r), lca(v,r)  — whichever is deepest
int virtualLCA(int u, int v) {
    int r = currentRoot;
    int l1 = lca(u, v);
    int l2 = lca(u, r);
    int l3 = lca(v, r);
    // pick the deepest one
    int ans = l1;
    if (depth[l2] > depth[ans]) ans = l2;
    if (depth[l3] > depth[ans]) ans = l3;
    return ans;
}

// ─── HLD path update / query in original tree ────────────────────────────
// Operates on NODE values (nodes, not edges)
// Includes both endpoints.
void hldUpdate(int u, int v, int k) {
    while (heavypar[u] != heavypar[v]) {
        if (depth[heavypar[u]] < depth[heavypar[v]]) swap(u, v);
        seg->update(pre[heavypar[u]], pre[u], k);
        u = directpar[heavypar[u]];
    }
    if (depth[u] > depth[v]) swap(u, v);
    seg->update(pre[u], pre[v], k);   // include both endpoints
}

int hldQuery(int u, int v) {
    int sum = 0;
    while (heavypar[u] != heavypar[v]) {
        if (depth[heavypar[u]] < depth[heavypar[v]]) swap(u, v);
        sum += seg->query(pre[heavypar[u]], pre[u]);
        u = directpar[heavypar[u]];
    }
    if (depth[u] > depth[v]) swap(u, v);
    sum += seg->query(pre[u], pre[v]);
    return sum;
}

// ─── Subtree update/query with virtual rerooting ─────────────────────────
// "Subtree of u" in the rerooted tree = all nodes of the rerooted tree
// whose path to the virtual root passes through u after leaving u.
//
// Case A: u is NOT an ancestor of currentRoot in original tree
//         → subtree(u) = original subtree = [pre[u], post[u]]
//
// Case B: u IS an ancestor of currentRoot (or u == currentRoot)
//         → subtree(u) = entire tree MINUS the original subtree of
//           the child of u that contains currentRoot
//           child c = kthAncestor(currentRoot, depth[currentRoot]-depth[u]-1)

// Returns the "child of u toward currentRoot" — the node just below u
// on the path from u to currentRoot in original tree.
int childTowardRoot(int u) {
    // lift currentRoot up by (depth[currentRoot] - depth[u] - 1) steps
    return kthAncestor(currentRoot, depth[currentRoot] - depth[u] - 1);
}

void subtreeUpdate(int u, int k) {
    if (!isAncestor(u, currentRoot)) {
        // Case A: normal subtree
        seg->update(pre[u], post[u], k);
    } else {
        // Case B: whole tree minus the child-subtree containing currentRoot
        // whole tree = [pre[1], post[1]] = [1, n]  (always true for root=1 original)
        seg->update(1, n, k);
        if (u != currentRoot) {
            int c = childTowardRoot(u);
            seg->update(pre[c], post[c], -k);
        }
    }
}

int subtreeQuery(int u) {
    if (!isAncestor(u, currentRoot)) {
        return seg->query(pre[u], post[u]);
    } else {
        int total = seg->query(1, n);
        if (u == currentRoot) return total;
        int c = childTowardRoot(u);
        return total - seg->query(pre[c], post[c]);
    }
}

// ─── Path update/query with virtual rerooting ─────────────────────────────
// Path u→v passes through virtualLCA(u,v) = l.
// We decompose into original-tree paths: u→l and v→l.
// IMPORTANT: hldUpdate/hldQuery climb from a node UP toward the original root.
// They work correctly when both endpoints are in an ancestor-descendant relationship
// OR when the HLD chain-climbing naturally handles arbitrary pairs.
// The existing hldUpdate/hldQuery already handles arbitrary u,v by climbing
// until same chain — this works as long as we pass the ORIGINAL-tree LCA, not virtual.
//
// For virtual rerooting: we split the path at virtualLCA l.
// To query u→l in original tree: l must be original ancestor of u.
// If l = virtualLCA(u,v,r) and l is NOT original ancestor of u, we need to rethink.
//
// Actually the correct decomposition:
// The path u→v in the virtual tree = u→l + l→v (l = virtualLCA).
// In original tree terms:
//   if l is original ancestor of u: path u→l goes "up" in original tree ✓
//   if l is NOT original ancestor of u (impossible! virtualLCA is always original ancestor
//      of at least one endpoint, and IS the deepest node on path u→v)
// 
// Wait: virtualLCA(u,v,r) is one of lca(u,v), lca(u,r), lca(v,r).
// It IS always an original-tree ancestor of both u and v? NO.
// e.g. lca(u,r) is original ancestor of u but not necessarily v.
// So we cannot just do hldPath(u,l) + hldPath(v,l).
//
// CORRECT approach: just do a plain path u→v in the virtual tree by finding
// virtual LCA l, then:
//   path(u→v) = path(u → original_lca(u,v)) UNION adjusted segments.
//
// SIMPLEST correct approach: use the fact that the path u→v in ANY rooting
// of the same tree has the same NODE SET. The nodes on path u→v are fixed
// regardless of root. Only the direction/root changes.
// So: just use the original hldUpdate/hldQuery directly on u and v!
// The original hld functions already find the path between ANY two nodes.

void pathUpdate(int u, int v, int k) {
    hldUpdate(u, v, k);
}

int pathQuery(int u, int v) {
    return hldQuery(u, v);
}

// ─── Main ─────────────────────────────────────────────────────────────────
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];

    for (int i = 2; i <= n; i++) {
        int p; cin >> p;
        adj[p].push_back(i);
        adj[i].push_back(p);
    }

    depth[1] = 0;
    directpar[1] = 1;
    dfs_ss(1, -1);
    heavypar[1] = 1;
    dfs_hld(1, -1);
    build_lifting();

    seg = new Node(1, n);

    // Load initial weights
    for (int i = 1; i <= n; i++)
        seg->update(pre[i], pre[i], a[i]);

    cin >> m;
    while (m--) {
        int type; cin >> type;
        if (type == 1) {
            int u; cin >> u;
            currentRoot = u;
        } else if (type == 2) {
            int u, v, k; cin >> u >> v >> k;
            pathUpdate(u, v, k);
        } else if (type == 3) {
            int u, k; cin >> u >> k;
            subtreeUpdate(u, k);
        } else if (type == 4) {
            int u, v; cin >> u >> v;
            cout << pathQuery(u, v) << '\n';
        } else {
            int u; cin >> u;
            cout << subtreeQuery(u) << '\n';
        }
    }
}