#include<bits/stdc++.h>
using namespace std;

#ifdef LOCAL
#include <debug.h>
#else
#define debug(...) 42
#endif

#define int long long

const int maxn = 1e4 + 5;
const int maxt = 5e4 + 5;
const int maxx = 2e3 + 5;

int c[maxn], s[maxn], ans[maxt];
int dpL[maxn][maxx], dpR[maxn][maxx];
int n, t;

struct query {
   int l, r, x, id; 
};

void dnc(int l, int r, vector<query> que){
   if (l == r){
      for (int i = 0; i < que.size(); i++){
         ans[que[i].id] = s[l] * (c[l] <= que[i].x);
      }
      return;
   }
   int mid = (l + r) / 2;
   for(int x = 0; x < maxx; x++) dpL[mid + 1][x] = 0;
   for (int i = mid; i >= l; i--) {
      for (int x = 1; x < maxx; x++) {
         dpL[i][x] = dpL[i + 1][x];
         if (c[i] <= x) dpL[i][x] = max(dpL[i][x], dpL[i + 1][x - c[i]] + s[i]);
      }
   }
   for(int x = 0; x < maxx; x++) dpR[mid][x] = 0;
   for (int i = mid + 1; i <= r; i++) {
      for (int x = 1; x < maxx; x++) {
         dpR[i][x] = dpR[i - 1][x];
         if (c[i] <= x) dpR[i][x] = max(dpR[i][x], dpR[i - 1][x - c[i]] + s[i]);
      }
   }
   vector<query> QL, QR;
   for (int i = 0; i < que.size(); i++){
      if (que[i].l <= mid && mid < que[i].r){
         for (int x = 0; x <= que[i].x; ++x)
            ans[que[i].id] = max(ans[que[i].id], dpL[que[i].l][x] + dpR[que[i].r][que[i].x - x]);
      }
      else if (que[i].r <= mid) QL.push_back(que[i]);
      else QR.push_back(que[i]);
   }
   dnc(l, mid, QL);
   dnc(mid + 1, r, QR);
}


void solve(){
   cin >> n;
   for (int i = 0; i < n; i++) cin >> c[i] >> s[i];
   cin >> t;
   vector<query> q(t);
   for (int i = 0; i < t; i++){
      cin >> q[i].l >> q[i].r >> q[i].x;
      q[i].l--;
      q[i].r--;
      q[i].id = i;
   }
   dnc(0, n - 1, q);
   for (int i = 0; i < t; i++) cout << ans[i] << "\n";
}

int32_t main() {
   ios_base::sync_with_stdio(false);
   cin.tie(0);
   int tt = 1;
   // cin >> tt;
   while(tt--) {
      solve();
   }
   return 0;
}