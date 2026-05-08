#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define pll pair<ll,ll>
#define INF INT_MAX

struct ele{
  ll arr_num;
  ll min_pre;
  ll max_pre;
  
  bool operator<(const ele& other) const {
    return arr_num < other.arr_num;
  }
};

int main() 
{
  ll n, L ,k ; cin >> n >> k >> L;
  if (L > n){cout << -1; return 0;}
  vector<ll> arr(n);
  for (ll i = 0; i < n; i++) {cin >> arr[i];}
  vector<ele> dp(n);
  vector<ll> pre_max(n), pre_min(n);
  deque<pll> min_track, max_track;
  
  pre_min[0] = arr[0];
  pre_max[0] = arr[0];
  min_track.push_back({0,arr[0]});
  max_track.push_back({0,arr[0]});
  
  for (ll i = 1; i < n; i++){
    while (!min_track.empty() && min_track.front().first <= i-L){min_track.pop_front();}
    while (!min_track.empty() && min_track.back().second > arr[i]){min_track.pop_back();}
    min_track.push_back({i,arr[i]});
    pre_min[i] = min_track.front().second;
    
    while (!max_track.empty() && max_track.front().first <= i-L){max_track.pop_front();}
    while (!max_track.empty() && max_track.back().second < arr[i]){max_track.pop_back();}
    max_track.push_back({i,arr[i]});
    pre_max[i] = max_track.front().second;
  }
  // for (auto x: pre_min) cout << x << " ";
  // cout << endl;
  // for (auto x: pre_max) cout << x << " ";
  // cout << endl;
  for (ll i = 0; i <= L - 1; i++){dp[i] = {INF, -INF, INF};}
  if (pre_max[L-1] - pre_min[L-1] > k){cout << -1; return 0;}
  dp[L-1] = {1, pre_min[L-1], pre_max[L-1]};
  for (ll i = L; i < n ; i++){
    ll temp = INF;
    //Continue current
    if (dp[i-1].arr_num != INF){ 
        if (abs(max(dp[i-1].max_pre, arr[i]) - min(dp[i-1].min_pre, arr[i])) <= k) {
            temp = min(temp, dp[i-1].arr_num);
            //cout << "case 1 : "; 
        }
    }

    //Start a new segment from i-L position
    if (dp[i-L].arr_num != INF){
        if (abs(pre_max[i] - pre_min[i]) <= k){
            temp = min(temp, dp[i-L].arr_num+1);
            //cout << "case 2 : ";
        }
    }
    
    //Take the minimum if both case happen
    if (temp == dp[i-L].arr_num + 1){
      dp[i] = dp[i] = {dp[i-L].arr_num + 1, pre_min[i], pre_max[i]};
    }
    else if (temp == dp[i-1].arr_num){
      dp[i] = {dp[i-1].arr_num, min(dp[i-1].min_pre, arr[i]), max(dp[i-1].max_pre, arr[i])};
    }
    //else
    else{
      dp[i] = {INF, INF, -INF};
    }
    
  }
  
  if (dp[n-1].arr_num == -1){cout << -1; return 0;}
  cout << dp[n-1].arr_num;
  
}