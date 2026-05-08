#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

typedef long long ll;
typedef long double ld;
#define ppf pop_front
#define ppb pop_back
#define pf push_front
#define pb push_back
#define fr first
#define sc second
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

template<typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

const int MAXN = 3e6+10;

int counter = 0;

vector<int> die_order;
int death_time[MAXN];

pair<int, int> path_index[MAXN];
vector<int> path[MAXN];

list<int> adj[MAXN];
int parent[MAXN], bugs[MAXN], species[MAXN], home[MAXN];
vector<int> query[MAXN];
vector<int> preorder;

pair<int, int> preorder_interval[MAXN];
pair<int, int> wavelet_interval[MAXN];
int wavelet_counter = 1;
int preorder_counter = 0;
int wavelet_query[MAXN];

void dfs(int u) {
  wavelet_interval[u].fr = wavelet_counter;
  preorder.pb(u);
  preorder_interval[u].fr = preorder_counter;
  preorder_counter++;
  for (int v : query[u]) {
    wavelet_query[wavelet_counter] = v;
    wavelet_counter++;
  }
  for (int v : adj[u]) if (v != parent[u]) {
    parent[v] = u;
    dfs(v);
  }
  preorder_interval[u].sc = preorder_counter;
  wavelet_interval[u].sc = wavelet_counter;
}

int b_base[MAXN*23];
int* b_ptr = b_base;

int* b[1<<22];

void build_node(int idx, int *from, int *to, int x, int y) {
  if (x == y || from >= to) return;
  int mid = (x+y) >> 1;
  auto f = [mid](int x) {
    return x <= mid;
  };
  b[idx] = b_ptr;
  b_ptr += (to-from+1);
  int* pt = b[idx];
  *pt = 0;
  for (auto it = from; it != to; ++it) {
    *(pt+1) = (*pt) + f(*it);
    pt++;
  }
  auto pivot = stable_partition(from, to, f);
  build_node(idx<<1, from, pivot, x, mid);
  build_node(idx<<1|1, pivot, to, mid+1, y);
}

int kth(int idx, int l, int r, int k, int lo, int hi) {
  if (lo == hi) return lo;
  int inleft = b[idx][r] - b[idx][l-1];
  int lb = b[idx][l-1];
  int rb = b[idx][r];
  int mid = (lo+hi) >> 1;
  if (k <= inleft) return kth(idx<<1, lb+1, rb, k, lo, mid);
  else return kth(idx<<1|1, l-lb, r-rb, k-inleft, mid+1, hi);
}

struct FT {
  vector<int> bit;
  int n;
  FT(int n) {
    this->n = n;
    bit.assign(n, 0);
  }
  int sum(int r) {
    int ret = 0;
    for (; r >= 0; r = (r & (r + 1)) - 1) ret += bit[r];
    return ret;
  }
  void add(int idx, int delta) {
    for (; idx < n; idx = idx | (idx + 1)) bit[idx] += delta;
  }
};

FT fw(MAXN);

void calculate_death_time(int d, int n) {
  build_node(1, wavelet_query+1, wavelet_query+d+1, 1, d+1);
  for (int i = 1; i <= n; ++i) {
    if (bugs[i] == 0) death_time[i] = 0;
    else if (wavelet_interval[i].sc - wavelet_interval[i].fr >= bugs[i]) death_time[i] = kth(1, wavelet_interval[i].fr, wavelet_interval[i].sc-1, bugs[i], 1, d+1);
    else death_time[i] = d+1;
  }
}

bool species_root[MAXN];
list<int> species_child[MAXN];
int species_parent[MAXN];
int dfs_stack[MAXN];

void get_species_child(int u) {
  int t = species[u];
  if (dfs_stack[t] != -1) {
    species_child[dfs_stack[t]].pb(u);
    species_parent[u] = dfs_stack[t];
    species_root[u] = 0;
  }
  int prev = dfs_stack[t];
  dfs_stack[t] = u;
  for (int v : adj[u]) if (v != parent[u]) {
    get_species_child(v);
  }
  dfs_stack[t] = prev;
}

int time_global = 0;

bool is_active[MAXN];

void activate(int u) {
  if (death_time[u] > time_global) {
    fw.add(preorder_interval[u].fr, 1);
    fw.add(preorder_interval[u].sc, -1);
    is_active[u] = 1;
  } else {
    for (int v : species_child[u]) if (v != parent[u]) {
      activate(v);
    }
  }
}

void deactivate(int u) {
  if (!is_active[u]) return;
  fw.add(preorder_interval[u].fr, -1);
  fw.add(preorder_interval[u].sc, 1);
  for (int v : species_child[u]) if (v != parent[u]) {
    activate(v);
  }
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, d;
  scanf("%d", &n);
  scanf("%d", &d);
  for (int i = 1; i <= n; ++i) {
    scanf("%d", &bugs[i]);
    if (bugs[i] > d) bugs[i] = d;
    death_time[i] = d+1;
  }
  for (int i = 1; i <= n; ++i) scanf("%d", &species[i]);
  for (int i = 1; i <= d; ++i) {
    scanf("%d", &home[i]);
    query[home[i]].pb(i);
  }
  for (int i = 1; i < n; ++i) {
    int u, v;
    scanf("%d", &u);
    scanf("%d", &v);
    adj[u].pb(v);
    adj[v].pb(u);
  }
  dfs(1);
  calculate_death_time(d, n);
  for (int i = 1; i <= n; ++i) species_root[i] = 1;
  for (int i = 1; i <= n; ++i) dfs_stack[i] = -1;
  get_species_child(1);
  for (int i = 1; i <= n; ++i) if (species_root[i]) activate(i);
  die_order = vector<int>(n);
  for (int i = 0; i < n; ++i) die_order[i] = i+1;
  sort(die_order.begin(), die_order.end(), [](int a, int b) {
    return death_time[a] < death_time[b];
  });
  auto pt = die_order.begin();
  while (pt != die_order.end() && death_time[*pt] == 0) {
    deactivate(*pt);
    is_active[*pt] = 0;
    pt++;
  }
  for (int i = 1; i <= d; ++i) {
    int z = preorder_interval[home[i]].fr;
    printf("%d ", fw.sum(z));
    time_global++;
    while (pt != die_order.end() && death_time[*pt] == i) {
      deactivate(*pt);
      is_active[*pt] = 0;
      pt++;
    }
  }
}