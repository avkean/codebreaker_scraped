#include <iostream>
#include <bits/stdc++.h>
#include <map>
#include <vector>
#include <cmath>
#include <algorithm>
//#include "flappyrabbit.h"

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;
typedef vector<int> vi;

class Unionset{
  public:
  vi parents;
  int getParent(int i){
    if (i == parents[i]) return i;
    return parents[i]=getParent(parents[i]);
  }
  bool con(int x, int y){
    ll pX = getParent(x),
       pY = getParent(y);
    if (pX == pY)
      return true;
    if (pX > pY) swap(pX, pY);
    parents[pX] = pY;
    return false;
  }
  Unionset(int N){
    parents.resize(N + 1, 0);
    for (int i = 1; i <= N; i++)
      parents[i] = i;
  }
};
class Solution {
  public:
  ll N, M, Ai, Bi,
     startI = 0, res = 0;
  void dostuf(){
    cin >> N >> M;
    Unionset us(N);
    for (; M > 0; M--){
      cin >> Ai >> Bi;
      us.con(Ai, Bi);
    }
    for (int i = 1; i <= N; i++){
      if (i > us.getParent(startI)){
        startI = i;
      }
      else if (!us.con(startI, i)){
        res++;
      }
    }
    cout << res << '\n';
  }
 
};


int main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0); cout.tie(0);

  
  Solution p;
  p.dostuf();
}