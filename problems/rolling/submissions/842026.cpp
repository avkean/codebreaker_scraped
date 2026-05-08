#include <bits/stdc++.h>
using namespace std;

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

const int MAXN = 1e5+5;
const int LOG = 20;

vector<int> children[MAXN];

int subtreemin[MAXN], parentup[MAXN][LOG], posinorder[MAXN], nodeatpos[MAXN];
bool activenode[MAXN];

int timerpos = 0, root;

void dfscompute(int u) {
  for (int j = 1; j < LOG; ++j) {
    if (parentup[u][j-1] == -1) break;
    parentup[u][j] = parentup[parentup[u][j-1]][j-1];
  }
  subtreemin[u] = u;
  for (int v : children[u]) {
    parentup[v][0] = u;
    dfscompute(v);
    mnto(subtreemin[u], subtreemin[v]);
  }
}

void dfsorder(int u) {
  vector<pair<int, int>> ch;
  for (int v : children[u]) ch.pb({subtreemin[v], v});
  sort(ch.begin(), ch.end());
  for (auto &p : ch) dfsorder(p.sc);
  posinorder[u] = timerpos;
  nodeatpos[timerpos] = u;
  timerpos++;
}

pair<int, int> climbactive(int u) {
  int moves = 0;
  for (int j = LOG-1; j >= 0; --j) {
    int p = parentup[u][j];
    if (p != -1 && activenode[p]) {
      u = p;
      moves += (1<<j);
    }
  }
  return {u, moves};
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  setval(parentup, -1);
  int n, q;
  cin >> n >> q;
  for (int i = 0; i < n; ++i) {
    int p;
    cin >> p;
    if (p == 0) root = i;
    else {
      --p;
      children[p].pb(i);
    }
  }
  dfscompute(root);
  dfsorder(root);
  set<int> freepositions;
  for (int i = 0; i < n; ++i) freepositions.insert(i);
  while (q--) {
    int type, x;
    cin >> type >> x;
    if (type == 1) {
      int lastnode = -1;
      while (x--) {
        int p = *freepositions.begin();
        freepositions.erase(freepositions.begin());
        lastnode = nodeatpos[p];
        activenode[lastnode] = 1;
      }
      cout << lastnode + 1 << '\n';
    } else {
      --x;
      auto [top, moves] = climbactive(x);
      cout << moves << '\n';
      activenode[top] = 0;
      freepositions.insert(posinorder[top]);
    }
  }
}