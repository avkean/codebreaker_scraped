#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll dir[4][2] = {
  {0, 1},
  {0, -1},
  {1, 0},
  {-1, 0}
};
int main(){
  ll r, c;
  cin >> r >> c;
  
  ll f[r+1][c+1];
  for (ll i = 1; i <= r; ++i){
    for (ll j = 1; j <= c; ++j) cin >> f[i][j];
  }
  
  ll ans = f[1][1];
  queue < pair <ll, ll> > q;
  bool visited[r+1][c+1]; memset(visited, 0, sizeof(visited));
  q.push({1, 1}); visited[1][1] = true;
  while (!q.empty()){
    ll curRow = q.front().first, curCol = q.front().second;
    q.pop();
    ll targetR = -1, targetC = -1;
    ll rm = LLONG_MIN;
    for (ll i = 0; i < 4; ++i){
      ll dr = dir[i][0], dc = dir[i][1];
      ll newRow = curRow+dr, newCol = curCol+dc;
      if (newRow < 1 || newRow > r) continue;
      if (newCol < 1 || newCol > c) continue;
      if (visited[newRow][newCol]) continue;
      if (f[newRow][newCol] > rm){
        rm = f[newRow][newCol];
        targetR = newRow; targetC = newCol;
      }
    }
    if (targetR != -1 && targetC != -1){
      ans += rm;
      visited[targetR][targetC] = true;
      q.push({targetR, targetC});
    }
    if (targetR == r && targetC == c) break;
  }
  
  cout << ans << "\n";
}