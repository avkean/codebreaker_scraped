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

struct DSU {
  vector<int> p, val;
  DSU(int n): p(n), val(n, -1) {
    iota(p.begin(), p.end(), 0);
  }
  int find(int x) {
    if (p[x] == x) return x;
    return p[x] = find(p[x]);
  }
  bool unite(int a, int b) {
    a = find(a);
    b = find(b);
    if (a == b) return 1;
    p[b] = a;
    if (val[a] == -1) val[a] = val[b];
    else if (val[b] != -1 && val[a] != val[b]) return 0;
    return 1;
  }
  bool assign(int x, int v) {
    x = find(x);
    if (val[x] == -1) {
      val[x] = v;
      return 1;
    }
    return val[x] == v;
  }
};

bool is_number(const string &s) {
  return isdigit(s[0]);
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N;
  cin >> N;
  vector<string> A(N), B(N);
  for (int i = 0; i < N; ++i) cin >> A[i];
  for (int i = 0; i < N; ++i) cin >> B[i];
  unordered_map<string, int> id;
  int cnt = 0;
  auto get_id = [&](const string &s) {
    if (!id.count(s)) id[s] = cnt++;
    return id[s];
  };
  for (int i = 0; i < N; ++i) {
    if (!is_number(A[i])) get_id(A[i]);
    if (!is_number(B[i])) get_id(B[i]);
  }
  DSU dsu(cnt);
  for (int i = 0; i < N; ++i) {
    bool a_num = is_number(A[i]);
    bool b_num = is_number(B[i]);
    if (a_num && b_num) {
      if (stoi(A[i]) != stoi(B[i])) {
        cout << "NE";
        return 0;
      }
    } else if (!a_num && !b_num) {
      if (!dsu.unite(get_id(A[i]), get_id(B[i]))) {
        cout << "NE";
        return 0;
      }
    } else {
      string var = a_num ? B[i] : A[i];
      int value = a_num ? stoi(A[i]) : stoi(B[i]);
      if (!dsu.assign(get_id(var), value)) {
        cout << "NE";
        return 0;
      }
    }
  }
  cout << "DA";
}