//link cut tree
//1. line sweep
//2. handle cycle
//3. track which part to edit
//4. knapsack based greedy
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int MAXN = 150005;

int fa[MAXN], ch[MAXN][2], sz[MAXN], vsz[MAXN], back_target[MAXN], birth[MAXN];
bool has_back[MAXN];
ll items1[MAXN], items2[MAXN], U0 = 0;

struct E {
  int u, v;
};

vector<E> add_events[MAXN+2], rem_events[MAXN+2];

void update(int x) {
  sz[x] = sz[ch[x][0]]+sz[ch[x][1]]+1+vsz[x];
}

bool is_root(int x) {
  return !fa[x] || (ch[fa[x]][0] != x && ch[fa[x]][1] != x);
}

void rotate(int x) {
  int y = fa[x], z = fa[y], k = (ch[y][1] == x);
  if (!is_root(y)) ch[z][ch[z][1] == y] = x;
  fa[x] = z;
  ch[y][k] = ch[x][k^1];
  if (ch[x][k^1]) fa[ch[x][k^1]] = y;
  ch[x][k^1] = y;
  fa[y] = x;
  update(y);
  update(x);
}

void splay(int x) {
  while (!is_root(x)) {
    int y = fa[x], z = fa[y];
    if (!is_root(y)) {
      if ((ch[y][1] == x) ^ (ch[z][1] == y)) rotate(x);
      else rotate(y);
    }
    rotate(x);
  }
}

void access(int x) {
  for (int y = 0; x; y = x, x = fa[x]) {
    splay(x);
    if (ch[x][1]) vsz[x] += sz[ch[x][1]];
    if (y) vsz[x] -= sz[y];
    ch[x][1] = y;
    update(x);
  }
}

int find_root(int x) {
  access(x);
  splay(x);
  while (ch[x][0]) x = ch[x][0];
  splay(x);
  return x;
}

void destroy(int r, int d) {
  splay(r);
  int S = sz[r], T = has_back[r] ? 2 : 1;
  if (T == 1) items1[S] += d-birth[r];
  else items2[S] += d-birth[r];
}

void create(int r, int d) {
  splay(r);
  birth[r] = d;
}

void add_edge(int u, int v, int d) {
  int ru = find_root(u), rv = find_root(v);
  if (ru == rv) {
    destroy(ru, d);
    has_back[ru] = 1;
    back_target[ru] = v;
    create(ru, d);
  } else {
    destroy(ru, d);
    destroy(rv, d);
    access(u);
    splay(u);
    access(v);
    splay(v);
    fa[u] = v;
    vsz[v] += sz[u];
    update(v);
    create(rv, d);
  }
}

void remove_edge(int u, int v, int d) {
  if (has_back[u] && back_target[u] == v) {
    destroy(u, d);
    has_back[u] = 0;
    create(u, d);
  } else {
    int ru = find_root(u);
    destroy(ru, d);
    access(u);
    splay(u);
    int left = ch[u][0];
    fa[left] = ch[u][0] = 0;
    update(u);
    if (has_back[ru]) {
      int w = back_target[ru];
      if (find_root(w) == u) {
        has_back[ru] = 0;
        access(ru);
        splay(ru);
        access(w);
        splay(w);
        fa[ru] = w;
        vsz[w] += sz[ru];
        update(w);
        create(u, d);
      } else {
        create(u, d);
        create(ru, d);
      }
    } else {
      create(u, d);
      create(ru, d);
    }
  }
}

vector<ll> C1_arr, V1_arr, C2_arr, V2_arr;
vector<pair<ll, ll>> vec1, vec2;

ll get_val1(ll cnt) {
  if (cnt <= 0) return 0;
  if (cnt >= C1_arr.back()) return V1_arr.back();
  int idx = upper_bound(C1_arr.begin(), C1_arr.end(), cnt)-C1_arr.begin()-1;
  ll res = V1_arr[idx], rem = cnt-C1_arr[idx];
  if (rem > 0) res += rem*vec1[idx].second;
  return res;
}

ll get_val2(ll cnt) {
  if (cnt <= 0) return 0;
  if (cnt >= C2_arr.back()) return V2_arr.back();
  int idx = upper_bound(C2_arr.begin(), C2_arr.end(), cnt)-C2_arr.begin()-1;
  ll res = V2_arr[idx], rem = cnt-C2_arr[idx];
  if (rem > 0) res += rem*vec2[idx].second;
  return res;
}

ll K;

ll eval_f(ll j) {
  if (K-2*j < 0) return -1;
  return get_val1(min(C1_arr.back(), K-2*j))+get_val2(j);
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0);
  int N, M;
  cin >> N >> M >> K;
  for (int i = 0, u, v, a, b; i < M; ++i) {
    cin >> u >> v >> a >> b;
    add_events[a].push_back({u, v});
    rem_events[b].push_back({u, v});
  }
  for (int i = 1; i <= N; ++i) {
    sz[i] = birth[i] = 1;
    ch[i][0] = ch[i][1] = has_back[i] = vsz[i] = fa[i] = 0;
  }
  for (int d = 1; d <= N; ++d) {
    for (auto &ev : rem_events[d-1]) remove_edge(ev.u, ev.v, d);
    for (auto &ev : add_events[d]) add_edge(ev.u, ev.v, d);
    int r_d = find_root(d);
    splay(d);
    ll S = sz[d];
    U0 += S;
    items1[S]--;
  }
  for (int i = 1; i <= N; ++i) if (find_root(i) == i) destroy(i, N+1);
  for (int i = N; i > 0; --i) {
    if (items1[i] > 0) vec1.push_back({items1[i], i});
    if (items2[i] > 0) vec2.push_back({items2[i], i});
  }
  int n1 = vec1.size();
  C1_arr.assign(n1+1, 0);
  V1_arr.assign(n1+1, 0);
  for (int i = 0; i < n1; ++i) {
    C1_arr[i+1] = C1_arr[i]+vec1[i].first;
    V1_arr[i+1] = V1_arr[i]+vec1[i].first*vec1[i].second;
  }
  int n2 = vec2.size();
  C2_arr.assign(n2+1, 0);
  V2_arr.assign(n2+1, 0);
  for (int i = 0; i < n2; ++i) {
    C2_arr[i+1] = C2_arr[i]+vec2[i].first;
    V2_arr[i+1] = V2_arr[i]+vec2[i].first*vec2[i].second;
  }
  ll maxj = min(C2_arr.back(), K/2), L = 0, R = maxj, bestj = 0;
  while (L <= R) {
    ll mid = L+(R-L)/2;
    if (mid == 0) {
      bestj = mid;
      L = mid+1;
    } else {
      ll diff = eval_f(mid)-eval_f(mid-1);
      if (diff >= 0) {
        bestj = mid;
        L = mid+1;
      } else R = mid-1;
    }
  }
  ll maxadd = 0;
  for (ll j = max(0ll, bestj-100); j <= min(maxj, bestj+100); ++j) maxadd = max(maxadd, eval_f(j));
  maxadd = max(maxadd, eval_f(0ll));
  if (maxj >= 0) maxadd = max(maxadd, eval_f(maxj));
  cout << U0+maxadd;
}