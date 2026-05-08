#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int MAXN = (1<<18);
const ll INF = 1e18;

struct ST {
      ll l, r;
      ST *lf, *rg;
      ll val = 0, lz = 0;

      void build() {
            if (l == r) {
                  return;
            }
            else {
                  ll mid = l+(r-l)/2;
                  lf = new ST(), rg = new ST();
                  lf->l = l, lf->r = mid;
                  rg->l = mid+1, rg->r = r;
                  lf->build(), rg->build();
            }
      }

      void push() {
            lf->val += lz*(lf->r-lf->l+1);
            rg->val += lz*(rg->r-rg->l+1);
            lf->lz += lz;
            rg->lz += lz;
            lz = 0;
      }

      void update(ll x, ll y, ll add) {
            if (l > y || r < x) return;
            if (l >= x && r <= y) {
                  val += add*(r-l+1);
                  lz += add;
            }
            else {
                  push();
                  lf->update(x, y, add), rg->update(x, y, add);
                  val = lf->val+rg->val;
            }
      }

      ll query(ll x, ll y) {
            if (l > y || r < x) return 0LL;
            if (l >= x && r <= y) return val;
            push();
            return lf->query(x, y)+rg->query(x, y);
      }
} sg;

ll split2(ll l, ll r, ll x, ll y, ll c) {
      if (l > y || r < x) return 0LL;
      if (l >= x && r <= y) {
            ll new_l = (l ^ c) & ~(r - l);
            ll new_r = new_l + (r - l);
            return sg.query(min(new_l, new_r), max(new_l, new_r));
      }
      else {
            ll mid = (l+r)/2;
            return split2(l, mid, x, y, c)+split2(mid+1, r, x, y, c);
      }
}

void split(ll l, ll r, ll x, ll y, ll v, ll c) {
      if (l > y || r < x) return;
      if (l >= x && r <= y) {
            ll new_l = (l ^ c) & ~(r - l);
            ll new_r = new_l + (r - l);
            sg.update(min(new_l, new_r), max(new_l, new_r), v);
      }
      else {
            ll mid = l+(r-l)/2;
            split(l, mid, x, y, v, c);
            split(mid+1, r, x, y, v, c);
      }
}

int main() {
      ios_base::sync_with_stdio(0); cin.tie(0);

      ll N, Q; cin >> N >> Q;
      sg.l = 0, sg.r = (1LL<<N)-1;
      sg.build();

      for (int i = 1; i <= Q; i++) {
            ll t; cin >> t;
            if (t == 1) {
                  ll l, r, v, x; cin >> l >> r >> v >> x;
                  split(0, 0, l, r, v, x);
                  for (int bit = 0; bit < N; bit++) {
                        split((1LL<<bit), (1LL<<bit+1)-1, l, r, v, x);
                  }
            }
            else {
                  ll l, r, x; cin >> l >> r >> x;
                  ll ans = 0;
                  ans += split2(0, 0, l, r, x);
                  for (int bit = 0; bit < N; bit++) {
                        ans += split2((1LL<<bit), (1LL<<bit+1)-1, l, r, x);
                  }
                  cout << ans << "\n";
            }
      }
}