#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
typedef long long ll;



template <class T>
using OrderStatisticTree =
  __gnu_pbds::tree<T,
                   __gnu_pbds::null_type,
                   less<T>,
                   __gnu_pbds::rb_tree_tag,
                   __gnu_pbds::tree_order_statistics_node_update>;
                   
                   

OrderStatisticTree<int> ost;



int main() 
{
  
  ll n, q; cin >> n >> q;
  
  // for (auto x: prefix) cout << x << " ";
  // cout << endl;
  // for (auto x: suffix) cout << x << " ";
  // cout << endl;
  ost.insert(0);
  ost.insert(n+1);
  ll total = (n+1)/2;
  cout << total << endl;
  while (q--){
    ll a, b; cin >> a >> b;
    if (a == 1){
      ost.insert(b);
      ll left = *ost.find_by_order(ost.order_of_key(b) - 1);
      ll right = *ost.find_by_order(ost.order_of_key(b) + 1);
      ll curr = (max( (ll)0,(right - left - 1 + 1*(left == 0) +  1*(right == n+1)) - 1))/2;
      ll offset = (max( (ll)0,(right - b - 1 + 1*(right == n+1)) - 1))/2 +
                  (max( (ll)0,(b - left - 1 + 1*(left == 0)) - 1))/2;
      total -= (curr - offset);
      cout << total << endl;
    }
    
    if (a == 2){
      ll left = *ost.find_by_order(ost.order_of_key(b) - 1);
      ll right = *ost.find_by_order(ost.order_of_key(b) + 1);
      ll curr = (max( (ll)0,(right - left - 1 + 1*(left == 0) +  1*(right == n+1)) - 1))/2;
      ll offset = (max( (ll)0,(right - b - 1 + 1*(right == n+1)) - 1))/2 +
                  (max( (ll)0,(b - left - 1 + 1*(left == 0)) - 1))/2;
      total += (curr-offset);
      ost.erase(b);
      cout<< total << endl;
    }
  }
  
}