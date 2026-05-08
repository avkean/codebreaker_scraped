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

static const int MAXN = 3e5+5;
static const int MAXM = 1e6+5;

int n, m;
int a[MAXN];
// 0 = left, 1 = right
int nearestgreater[2][MAXN];
ll pref[MAXN];
vector<int> pos[MAXM];
ll ans = 0;

inline int modfix(ll x) {
  x %= m;
  if (x < 0) x += m;
  return (int)x;
}

void dnc(int L, int R) {
  if (L >= R) return;
  int left = L, right = R;
  while (left <= right) {
    if (nearestgreater[0][left] < L && nearestgreater[1][left] > R) {
      int sum = 0, need = modfix(pref[left]);
      ans += upper_bound(pos[need].begin(), pos[need].end(), R) - lower_bound(pos[need].begin(), pos[need].end(), left+1);
      for (int i = left-1; i >= L; --i) {
        sum += a[i];
        sum %= m;
        need = modfix(-sum + pref[left]);
        ans += upper_bound(pos[need].begin(), pos[need].end(), R) - lower_bound(pos[need].begin(), pos[need].end(), left);
      }
      dnc(L, left-1);
      dnc(left+1, R);
      return;
    }
    left++;
    if (nearestgreater[0][right] < L && nearestgreater[1][right] > R) {
      int sum = 0, need = modfix(pref[right-1]);
      ans += upper_bound(pos[need].begin(), pos[need].end(), right-2) - lower_bound(pos[need].begin(), pos[need].end(), L-1);
      for (int i = right+1; i <= R; ++i) {
        sum += a[i];
        sum %= m;
        need = modfix(sum + pref[right-1]);
        ans += upper_bound(pos[need].begin(), pos[need].end(), right-1) - lower_bound(pos[need].begin(), pos[need].end(), L-1);
      }
      dnc(L, right-1);
      dnc(right+1, R);
      return;
    }
    right--;
  }
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  cin >> n >> m;
  pos[0].pb(-1);
  for (int i = 0; i < n; ++i) {
    cin >> a[i];
    pref[i] = a[i];
    if (i) pref[i] += pref[i-1];
    pref[i] %= m;
    pos[pref[i]].pb(i);
  }
  vector<int> st;
  for (int i = 0; i < n; ++i) {
    while (!st.empty() && a[st.back()] < a[i]) {
      nearestgreater[1][st.back()] = i;
      st.ppb();
    }
    nearestgreater[0][i] = st.empty() ? -1 : st.back();
    st.pb(i);
  }
  while (!st.empty()) {
    nearestgreater[1][st.back()] = n;
    st.ppb();
  }
  dnc(0, n-1);
  cout << ans;
}