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

const ll INF = (1ll<<60);

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int tc;
  cin >> tc;
  ll total_answer = 0;
  while (tc--) {
    int n;
    cin >> n;
    vector<ll> s(n+2, 0);
    for (int i = 1; i <= n; ++i) cin >> s[i];
    vector<ll> prefmax(n+2, 0), sufmax(n+3, 0);
    for (int i = 1; i <= n; ++i) prefmax[i] = max(prefmax[i-1], s[i]);
    for (int i = n; i >= 1; --i) sufmax[i] = max(sufmax[i+1], s[i]);
    vector<int> rmin(n+2, -1);
    int R = 0;
    ll sum = 0;
    for (int L = 1; L <= n; ++L) {
      if (R < L-1) {
        R = L-1;
        sum = 0;
      }
      while (R < n) {
        ll outmax = max(prefmax[L-1], sufmax[R+1]);
        if (sum >= outmax) break;
        ++R;
        sum += s[R];
      }
      ll outmax = max(prefmax[L-1], sufmax[R+1]);
      if (sum >= outmax) rmin[L] = R;
      else rmin[L] = -1;
      sum -= s[L];
    }
    struct Node {
      int len, R, L;
    };
    struct Cmp {
      bool operator()(Node const &a, Node const &b) const {
        if (a.len != b.len) return a.len > b.len;
        return a.L > b.L;
      }
    };
    priority_queue<Node, vector<Node>, Cmp> pq;
    int bestlfrompopped = -1;
    ll sumforcase = 0;
    for (int i = 1; i <= n; ++i) {
      if (rmin[i] != -1) {
        int len = rmin[i] - i + 1;
        pq.push({len, rmin[i], i});
      }
      while (!pq.empty() && pq.top().R < i) {
        Node nd = pq.top();
        pq.pop();
        mxto(bestlfrompopped, nd.L);
      }
      ll cand1 = INF;
      if (!pq.empty()) cand1 = pq.top().len;
      ll cand2 = INF;
      if (bestlfrompopped != -1) cand2 = (ll)(i-bestlfrompopped+1);
      ll bestlen = min(cand1, cand2);
      if (bestlen == INF) bestlen = n;
      sumforcase += (bestlen - 1);
    }
    total_answer += sumforcase;
  }
  cout << total_answer;
}