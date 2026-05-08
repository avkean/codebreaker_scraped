#include "prison.h"

#include <bits/stdc++.h>
using namespace std;
#define debug(x) if(0) cout << #x << " is " << x << endl;
vector<vector<int>> devise_strategy(int N) {
  vector<vector<int>> res = {{}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}};
  res[0].push_back(0);
  for(int i=1;i<=18;i++) res[i].push_back(((i + 2) / 3) % 2);
  res[19].push_back(1);
  res[20].push_back(1);
  vector<int> V = {1, 3, 3, 3, 3, 3, 3, 2};
  vector<int> start = {0, 1, 4, 7, 10, 13, 16, 19};
  vector<int> which = {0, 1, 1, 1, 2, 2, 2, 3, 3, 3, 4, 4, 4, 5, 5, 5, 6, 6, 6, 7, 7};
  vector<pair<int,int>> ranges[8];
  ranges[0] = {{1, 5102}};
  for(int i=1;i<=7;i++){
    for(auto range: ranges[i-1]){
      int s = range.first;
      int e = range.second;
      int diff = (e - s - 1) / V[i];
      for(int j=0;j<V[i];j++) ranges[i].push_back({s + 1 + j * diff, s + (j + 1) * diff});
      assert(s+(V[i])*diff == e - 1);
    }
  }
  for(int i=0;i<21;i++){
    for(int j=1;j<=N;j++){
      pair<int, int> rnge;
      if(i == 0) rnge = {1, 5102};
      else{
        int lol = i - start[which[i]];
        bool done = false;
        for(int k=0;k<ranges[which[i]-1].size();k++){
          if(ranges[which[i]-1][k].first <= j && ranges[which[i]-1][k].second >= j){
            int newidx = V[which[i]] * k + lol;
            rnge = ranges[which[i]][newidx];
            done = true;
            break;
          }
        }
        if(!done){
          res[i].push_back(20);
          continue;
        }
      }
      int me = -(res[i][0] + 1);
      int notme = -2 + res[i][0];
      if(i >= 19){
        debug(j)
        debug(rnge.second)
        debug(rnge.first)
        debug(me)
        debug(notme)
      }
      if(j <= rnge.first){
        res[i].push_back(me);
        // debug(j);
        // debug(i);
        // debug(res[i][j])
        // debug(res[i].size())
      }
      else if(j >= rnge.second) res[i].push_back(notme);
      else{
        int s = rnge.first;
        int e = rnge.second;
        int diff = (e - s - 1) / V[which[i] + 1];
        for(int k=0;k<V[which[i]+1];k++){
          if(s + 1 + k * diff <= j && s + (k + 1) * diff >= j){
            res[i].push_back(start[which[i]+1]+k);
          }
        }
      }
    }
  }
  // for(int i=0;i<21;i++){
  //   cout << i << ": ";
  //   for(auto j:res[i]) cout << j << " ";
  //   cout << '\n';
  // }
  // for(auto j:ranges[0]){
  //   if(j.first > N) break;
  //   debug(j.first);
  //   debug(j.second);
  // }
  // debug(1)
  // for(auto j:ranges[1]){
  //   if(j.first > N) break;
  //   debug(j.first);
  //   debug(j.second);
  // }
  // debug(1)
  // for(auto j:ranges[2]){
  //   if(j.first > N) break;
  //   debug(j.first);
  //   debug(j.second);
  // }
  // debug(1)
  // for(auto j:ranges[3]){
  //   if(j.first > N) break;
  //   debug(j.first);
  //   debug(j.second);
  // }
  // debug(1)
  // for(auto j:ranges[4]){
  //   if(j.first > N) break;
  //   debug(j.first);
  //   debug(j.second);
  // }
  // debug(1)
  // for(auto j:ranges[5]){
  //   if(j.first > N) break;
  //   debug(j.first);
  //   debug(j.second);
  // }
  // debug(1)
  // for(auto j:ranges[6]){
  //   if(j.first > N) break;
  //   debug(j.first);
  //   debug(j.second);
  // }
  // debug(1)
  // for(auto j:ranges[7]){
  //   if(j.first > N) break;
  //   debug(j.first);
  //   debug(j.second);
  // }
  // for(int i=0;i<=7;i++) debug(ranges[i].size())
  return res;
}
