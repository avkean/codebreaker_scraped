#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main()
{
  int N, H;
  cin >> N >> H;
  
  int laserh = H / N;
  int inc = H / N;
  int count = 0;
  int hit = 0;
  vector<int> P(N-1);
  for (int i = 0; i < N-1; i++)
{
  cin >> P[i];
  if (P[i] >= laserh)
{
  hit = 1;
  count++;
}
  laserh += inc;
}

  if (hit == 1)
{
  cout << "No\n" << count;
  return 0;
} else
{
  cout << "Yes";
  return 0;
}
}