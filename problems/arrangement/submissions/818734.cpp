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

const int N = 2e5+5;

struct ST {
  struct Node {
    int l, r;
    int mn, sum;
    int add;
  } tr[N*4];
  #define lc (x<<1)
  #define rc (x<<1|1)
  inline void update(int x) {
    tr[x].mn = min(tr[lc].mn, tr[rc].mn);
    tr[x].sum = 0;
    if (tr[lc].mn == tr[x].mn) tr[x].sum += tr[lc].sum;
    if (tr[rc].mn == tr[x].mn) tr[x].sum += tr[rc].sum;
  }
  inline void change(int x, int v) {
    tr[x].mn += v;
    tr[x].add += v;
  }
  inline void down(int x) {
    if (tr[x].add) {
      change(lc, tr[x].add);
      change(rc, tr[x].add);
      tr[x].add = 0;
    }
  }
  void build(int x, int l, int r) {
    tr[x].l = l;
    tr[x].r = r;
    tr[x].add = 0;
    if (l == r) {
      tr[x].mn = l;
      tr[x].sum = 1;
      return;
    }
    int mid = (l + r) >> 1;
    build(lc, l, mid);
    build(rc, mid+1, r);
    update(x);
  }
  void modify(int x, int l, int r, int v) {
    if (l <= tr[x].l && tr[x].r <= r) {
      change(x, v);
      return;
    }
    down(x);
    int mid = (tr[x].l + tr[x].r) >> 1;
    if (l <= mid) modify(lc, l, r, v);
    if (r > mid) modify(rc, l, r, v);
    update(x);
  }
  #undef lc
  #undef rc
} T;

int w[N], stk1[N], top1, stk2[N], top2;

ll solve1(int n) {
  T.build(1, 1, n);
  ll ans = 0;
  top1 = top2 = 0;
  for (int i = 1; i <= n; ++i) {
    while (top1 && w[stk1[top1]] <= w[i]) {
      T.modify(1, stk1[top1-1]+1, stk1[top1], w[i]-w[stk1[top1]]);
      top1--;
    }
    while (top2 && w[stk2[top2]] >= w[i]) {
      T.modify(1, stk2[top2-1]+1, stk2[top2], w[stk2[top2]]-w[i]);
      top2--;
    }
    stk1[++top1] = i;
    stk2[++top2] = i;
    if (T.tr[1].mn <= i) ans += T.tr[1].sum;
  }
  return ans;
}

bool st[N], lwork[N], rwork[N];
int nums[N], lx[N], rx[N], sz = 0, cnt[N];

inline bool check(int l, int r) {
  return (cnt[r] - cnt[l-1] == r-l+1);
}

int main() {
  int n, m;
  scanf("%d%d", &n, &m);
  for (int i = 1; i <= m; ++i) {
    scanf("%d", &w[i]);
    st[w[i]] = 1;
    nums[i] = w[i];
  }
  st[0] = st[n+1] = 1;
  ll res = solve1(m);
  sort(nums+1, nums+m+1);
  int len = 0;
  cnt[0] = 0;
  for (int i = 1; i <= n+1; ++i) {
    if (st[i]) {
      res += 1ll * len * (len + 1) / 2;
      len = 0;
    } else len++;
    cnt[i] = cnt[i-1] + st[i];
  }
  int mx = 0, mn = m+1;
  lx[0] = nums[m+1] = n+1;
  rx[0] = nums[0] = 0;
  for (int j = m; j >= 1; --j) {
    int t = lower_bound(nums+1, nums+m+1, w[j]) - nums;
    mxto(mx, t);
    mnto(mn, t);
    if (mx-mn == m-j) {
      sz++;
      lx[sz] = mn;
      rx[sz] = mx;
      if (!check(nums[mx], nums[mn])) res++;
    }
  }
  for (int i = 1; i <= sz; ++i) {
    int j = i;
    while (lx[j+1] == lx[i]) j++;
    int lst = i;
    int mx2 = 0, tid = -1;
    for (int k = i; k <= j; ++k) {
      if (!check(nums[rx[lst]], nums[rx[k]])) lst = k;
      int t = k - lst + 1 + (lx[lst-1] == lx[i] && check(nums[rx[lst-1]+1], nums[rx[lst]]));
      if (t > mx2) {
        mx2 = t;
        tid = lst - (lx[lst-1] == lx[i] && check(nums[rx[lst-1]+1], nums[rx[lst]]));
      }
    }
    res += 1ll * (nums[lx[i]] - nums[lx[i]-1] - 1) * mx2;
    lwork[tid] = 1;
    i = j;
  }
  for (int i = 1; i <= sz; ++i) {
    int j = i;
    while (rx[j+1] == rx[i]) j++;
    int lst = i;
    int mx2 = 0, tid = -1;
    for (int k = i; k <= j; ++k) {
      if (!check(nums[lx[k]], nums[lx[lst]])) lst = k;
      int t = k - lst + 1 + (rx[lst-1] == rx[i] && check(nums[lx[lst]], nums[lx[lst-1]-1]));
      if (t > mx2) {
        mx2 = t;
        tid = lst - (rx[lst-1] == rx[i] && check(nums[lx[lst]], nums[lx[lst-1]-1]));
      }
    }
    res += 1ll * (nums[rx[i]+1] - nums[rx[i]] - 1) * mx2;
    rwork[tid] = 1;
    i = j;
  }
  printf("%lld\n", res);
  for (int i = 1; i <= m; ++i) printf("%d ", w[i]);
  int l = w[m] - 1, r = w[m] + 1;
  for (int i = 1; i <= sz; ++i) {
    while (r <= nums[rx[i]]) {
      if (!st[r]) printf("%d ", r);
      r++;
    }
    while (l >= nums[lx[i]]) {
      if (!st[l]) printf("%d ", l);
      l--;
    }
    if (rx[i] != rx[i+1]) {
      if (rwork[i]) {
        for (int k = r; k < nums[rx[i]+1]; ++k) printf("%d ", k);
        r = nums[rx[i]+1];
      }
      if (lwork[i]) {
        for (int k = l; k > nums[lx[i]-1]; --k) printf("%d ", k);
        l = nums[lx[i]-1];
      }
    } else {
      if (lwork[i]) {
        for (int k = l; k > nums[lx[i]-1]; --k) printf("%d ", k);
        l = nums[lx[i]-1];
      }
      if (rwork[i]) {
        for (int k = r; k < nums[rx[i]+1]; ++k) printf("%d ", k);
        r = nums[rx[i]+1];
      }
    }
  }
}