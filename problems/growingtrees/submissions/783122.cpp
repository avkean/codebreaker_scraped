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

struct Fenwick {
  int n;
  vector<int> bit;
  Fenwick(int n): n(n), bit(n+1, 0) {}
  void add(int i, int v) {
    while (i <= n) {
      bit[i] += v;
      i += i & -i;
    }
  }
  void range_add(int l, int r, int v) {
    if (l > r) return;
    add(l, v);
    add(r+1, -v);
  }
  int query(int i) const {
    int s = 0;
    while (i > 0) {
      s += bit[i];
      i -= i & -i;
    }
    return s;
  }
};

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N, M;
  cin >> N >> M;
  vector<int> a(N);
  for (int &x : a) cin >> x;
  sort(a.begin(), a.end());
  Fenwick fw(N);
  for (int i = 1; i <= N; ++i) fw.range_add(i, i, a[i-1]);
  while (M--) {
    char type;
    cin >> type;
    if (type == 'F') {
      int c, h;
      cin >> c >> h;
      int L = 1, R = N, start = -1;
      while (L <= R) {
        int mid = (L+R) >> 1;
        if (fw.query(mid) >= h) {
          start = mid;
          R = mid-1;
        } else L = mid+1;
      }
      if (start == -1) continue;
      int end = start + c - 1;
      if (end >= N) {
        fw.range_add(start, N, 1);
        continue;
      }
      int H = fw.query(end);
      L = 1; R = N;
      int leftsame = -1;
      while (L <= R) {
        int mid = (L+R) >> 1;
        if (fw.query(mid) >= H) {
          leftsame = mid;
          R = mid-1;
        } else L = mid+1;
      }
      L = 1; R = N;
      int rightsame = -1;
      while (L <= R) {
        int mid = (L+R) >> 1;
        if (fw.query(mid) <= H) {
          rightsame = mid;
          L = mid+1;
        } else R = mid-1;
      }
      int already = leftsame - start;
      fw.range_add(start, leftsame-1, 1);
      fw.range_add(rightsame - c + already + 1, rightsame, 1);
    } else {
      int lo, hi;
      cin >> lo >> hi;
      int L = 1, R = N, left = -1;
      while (L <= R) {
        int mid = (L+R) >> 1;
        if (fw.query(mid) >= lo) {
          left = mid;
          R = mid-1;
        } else L = mid+1;
      }
      L = 1; R = N;
      int right = -1;
      while (L <= R) {
        int mid = (L+R) >> 1;
        if (fw.query(mid) > hi) {
          right = mid;
          R = mid-1;
        } else L = mid+1;
      }
      if (left == -1) cout << 0 << '\n';
      else {
        if (right == -1) right = N+1;
        cout << right-left << '\n';
      }
    }
  }
}