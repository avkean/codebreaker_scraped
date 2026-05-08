#include <bits/stdc++.h>
using namespace std;

int main()
{
  int H, W;
  cin >> H >> W;
  
  int str_loc = 1;
  
  vector<string> s(H*W);
  for (int i = 0; i < H * W; i++)
{
  cin >> s[i];
  if (s[i] == "pavement")
{
  str_loc += i;
}
}
  
  int h = str_loc / W + 1;
  int w = str_loc % W;
  
  if (str_loc == 1)
{
  cout << "1 1";
  return 0;
}
  
  cout << h << ' ' << w;
  return 0;
}