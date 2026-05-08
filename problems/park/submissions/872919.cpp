#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll mxn = 200000;
vector<pair<ll,ll>> seg(4*mxn, {LLONG_MAX,-1});
void update(int node, int l, int r, int idx, ll val) {
    if (l == r) {
      seg[node] = {val, l};
      return;
    }
    
    int mid = (l + r) / 2;
    if (idx <= mid) update(node * 2, l, mid, idx, val);
    else update(node * 2 + 1, mid + 1, r, idx, val);
    if (seg[node * 2].first <= seg[node * 2 + 1].first)
        seg[node] = seg[node * 2];
    else
        seg[node] = seg[node * 2 + 1];
}

pair<ll,ll> query(int node, int l, int r, ll val) {
    if (seg[node].first > val) return {LLONG_MAX,-1};
    if (l == r) return seg[node];
    int mid = (l + r) / 2;
    
    if (seg[node*2].first <= seg[node*2+1].first or seg[node*2].first <= val) {
      return query(node * 2, l, mid, val);
    }
    else {
      return query(node * 2 + 1, mid + 1, r, val);
    }
}

int main() 
{
  ll q; cin >> q;
  deque<pair<ll,ll>> spl;
  ll idx = 0;
  map<ll,ll> pos_spl;
  while (q--){
    ll opr; cin >> opr;
    
    
    if (opr == 1){
      ll size, split; cin >> size >> split;
      if (split == 1){
        spl.push_back({size, idx});
        pos_spl[idx] = 1;
      }
      update(1, 0, mxn-1, idx, size);
      idx ++;
    }
    
    if (opr == 2){
      ll del_idx; cin >> del_idx;
      if (pos_spl[del_idx-1]){
        pos_spl[del_idx-1] = 0;
      }
      update(1, 0, mxn-1, del_idx-1, LLONG_MAX);
    }
    
    if (opr == 3){
      vector<pair<ll,ll>> ans;
      ll seat; cin >> seat;
      auto q_a = query(1, 0, mxn -1, seat);
      
      while (seat >= q_a.first){
        
        if (!spl.empty() && spl.front().second < q_a.second){
          if (!pos_spl[spl.front().second]) {spl.pop_front();}
          else {
            if (spl.front().first <= seat){
              seat -= spl.front().first;
              ans.push_back(spl.front());
              pos_spl[spl.front().second] = 0;
              spl.pop_front();
              
            }
            else{
              spl.front().first -= seat;
              ans.push_back({seat, spl.front().second});
              update(1, 0 , mxn - 1, spl.front().second, spl.front().first);
              seat -= seat;
            }
          }
        }
        else {
          ans.push_back(q_a);
          update(1, 0, mxn-1, q_a.second, LLONG_MAX);
          seat -= q_a.first;
          if (pos_spl[q_a.second]){pos_spl[q_a.second] = 0;}
          q_a = query(1, 0, mxn- 1, seat);
          if (q_a.first == LLONG_MAX) {break;}
        }
      }
      
      while (!spl.empty() && !pos_spl[spl.front().second]){spl.pop_front();}
      
      while (seat != 0 and !spl.empty()){
        if (spl.front().first <= seat){
          seat -= spl.front().first;
          ans.push_back(spl.front());
          pos_spl[spl.front().second] = 0;
          spl.pop_front();
        }
        else{
          spl.front().first -= seat;
          ans.push_back({seat, spl.front().second});
          update(1, 0 , mxn - 1, spl.front().second, spl.front().first);
          seat -= seat;
        }
      }
      cout << ans.size() << "\n";
      for (auto x: ans){
        cout << x.second + 1 << " " << x.first << "\n";
      }
    }
    
  }
}