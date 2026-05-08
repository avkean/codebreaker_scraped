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

int N, M;
ll S;
vector<vector<int>> A;

bool feasible(int sea) {
  vector<int> height(M, 0);
  for (int i = 0; i < N; ++i) {
    for (int j = 0; j < M; ++j) {
      if (A[i][j] > sea) height[j]++;
      else height[j] = 0;
    }
    vector<int> st;
    for (int j = 0; j <= M; ++j) {
      int curh = (j == M ? 0 : height[j]);
      while (!st.empty() && height[st.back()] > curh) {
        int h = height[st.back()];
        st.ppb();
        int l = st.empty() ? 0 : st.back() + 1;
        int r = j-1;
        ll area = 1ll * h * (r-l+1);
        if (area >= S) return 1;
      }
      st.pb(j);
    }
  }
  return 0;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  cin >> N >> M >> S;
  A.assign(N, vector<int>(M));
  int maxH = 0;
  for (int i = 0; i < N; ++i) for (int j = 0; j < M; ++j) {
    cin >> A[i][j];
    mxto(maxH, A[i][j]);
  }
  int L = 0, R = maxH;
  while (L < R) {
    int mid = L + (R-L+1)/2;
    if (feasible(mid)) L = mid;
    else R = mid-1;
  }
  if (feasible(L)) cout << L;
  else cout << -1;
}