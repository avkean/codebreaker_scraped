#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main()
{
  int r,c;
  cin >> r >> c;
  int grid[r][c], pref[r][c], minpref[r][c];
  for (int i = 0; i < r; i++)
  {
    for (int j = 0; j < c; j++)
    {
      cin >> grid[i][j];
    }
  }
  for (int i = 0; i < c; i++)
  {
    int a = grid[0][i];
    pref[0][i]=a;
    minpref[0][i]=min(0LL,a);
    for (int j = 1; j < r; j++)
    {
      pref[j][i]=pref[j-1][i]+grid[j][i];
      minpref[j][i]=min(minpref[j-1][i],pref[j][i]);
    }
  }
  int ans = 0;
  int cur = 0;
  for (int i = 0; i < c; i++)
  {
    cur = max(cur+grid[0][i],grid[0][i]);
    ans = max(cur,ans);
  }
  for (int i = 1; i < r; i++)
  {
    int cur = 0;
    for (int j = 0; j < c; j++)
    {
      cur = max(cur+pref[i][j]-minpref[i-1][j],pref[i][j]-minpref[i-1][j]);
      ans = max(ans,cur);
    }
  }
  cout<<ans;
}