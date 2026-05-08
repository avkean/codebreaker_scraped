#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
  ll n, k, q;
  cin >> n >> k >> q;
  //contribution of an empty segment of length a: max(a-k+1, 0)
  set < pair <ll, ll> > empty;
  empty.insert({1, n});
  ll ans = n-k+1;
  bool state[n+1];
  memset(state, 0, sizeof(state)); //0 - empty, 1 - occupied
  while (q--){
    ll idx;
    cin >> idx;
    state[idx] = !state[idx];
    if (state[idx]){
        auto it = prev(empty.upper_bound({idx, LLONG_MAX}));
        ll l = it->first, r = it->second;
        ans -= max(r - l + 1 - k + 1, 0LL);
        empty.erase(it);
        if (l <= idx - 1) {
            empty.insert({l, idx - 1});
            ans += max((idx - 1) - l + 1 - k + 1, 0LL);
        }
        if (idx + 1 <= r) {
          empty.insert({idx + 1, r});
          ans += max(r - (idx + 1) + 1 - k + 1, 0LL);
        }
    }
    else {
        ll l = idx, r = idx;

        auto it = empty.upper_bound({idx, LLONG_MAX});

        if (it != empty.begin()) {
            auto L = prev(it);
            if (L->second == idx - 1) {
                l = L->first;
                ans -= max(L->second - L->first + 1 - k + 1, 0LL);
                empty.erase(L);
            }
        }

        it = empty.upper_bound({idx, LLONG_MAX});
        if (it != empty.end() && it->first == idx + 1) {
            r = it->second;
            ans -= max(it->second - it->first + 1 - k + 1, 0LL);
            empty.erase(it);
        }

        empty.insert({l, r});
        ans += max(r - l + 1 - k + 1, 0LL);
    }
    cout << ans << "\n";
  }
}