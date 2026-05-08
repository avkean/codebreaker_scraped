#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
  ll n;
  cin >> n;
  deque < pair <ll, ll> > cnt;
  vector <ll> a(n);
  for (ll i = 0; i < n; ++i) cin >> a[i];
  vector <ll> sorted = a;
  sort(sorted.begin(), sorted.end());
  sorted.erase(unique(sorted.begin(), sorted.end()), sorted.end());
  auto compress = [&](ll v){
    return lower_bound(sorted.begin(), sorted.end(), v) - sorted.begin();
  };
  for (ll i = 0; i < n; ++i) a[i] = compress(a[i]);
  vector <bool> onStk(n, 0);
  //cnt.push_back({a[0], 1}); onStk[a[0]] = 1;
  for (ll i = 0; i < n; ++i){
    //cout << "elem(0indexed) " << i << "\n";
    //cout << "Val: " << a[i] << "\n";
    //see if current one is on the stack, if so then we pop until we reach
    if (onStk[a[i]]){
      //cout << "Found match\n";
      ll count = 0;
      while (cnt.back().first != a[i]){
        //cout << "Elem in the way:";
        //cout << cnt.back().first << " " << cnt.back().second << "\n";
        count += cnt.back().second;
        onStk[cnt.back().first] = 0;
        cnt.pop_back();
      }
      //then we extend current element
      ll foundCnt = cnt.back().second;
      cnt.pop_back();
      cnt.push_back({a[i], foundCnt + count + 1});
      //cout << "Replaced top with " << a[i] << " " << foundCnt+count+1 << "\n";
    }
    else{
      onStk[a[i]] = 1;
      cnt.push_back({a[i],1});
      //cout << "Adding cur to top of stack\n";
    }
  }
  while (!cnt.empty()){
    ll elem = cnt.front().first, c = cnt.front().second;
    cnt.pop_front();
    for (ll i = 0; i < c; ++i) cout << sorted[elem] << "\n";
  }
}