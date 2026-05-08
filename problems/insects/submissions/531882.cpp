#include "insects.h"
#include <bits/stdc++.h>
using namespace std;
#define debug(x) if(0) cout << #x << " is " << x << endl;
int numDist;
const int x = 13432432;
struct TrashComparator {
    bool operator()(int a, int b) const
    {
        return (a^x) < (b^x);
    }
};
set<int, TrashComparator> S;

void add(int i){
  if(S.find(i) == S.end()){
    S.insert(i);
    move_inside(i);
  }
}
void rmv(int i){
  if(S.find(i) != S.end()){
    S.erase(i);
    move_outside(i);
  }
}
void reset(){
  vector<int> V;
  for(auto i:S) V.push_back(i);
  for(auto i:V) rmv(i);
}
int qry(){
  return press_button();
}
int32_t min_cardinality(int32_t N) {
  for(int i=0;i<N;i++){
    add(i);
    if(qry() > 1) rmv(i);
  }
  numDist = S.size();
  debug(numDist)
  reset();
  set<int, TrashComparator> consider;
  int offset = 0;
  for(int i=0;i<N;i++) consider.insert(i);
  int L = 1;
  int R = N / numDist;
  while(R > L){
    debug(L)
    debug(R)
    int M = (L + R + 1) >> 1;
    int X = M - offset;
    for(auto i:consider){
      add(i);
      if(qry() > X) rmv(i);
      if(S.size() == X * numDist) break;
    }
    if(S.size() == X * numDist){
      offset += X;
      for(auto i:S) consider.erase(i);
      L = M;
    }
    else{
      consider = S;
      R = M - 1;
      vector<int> V;
      for(auto i:S) V.push_back(i);
      for(int i=1;i<V.size();i++) rmv(V[i]);
    }
    if(L != R)reset();
  }
  return L;
}
