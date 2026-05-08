#include <bits/stdc++.h>
using namespace std;

int main()
{
  int n;
  cin >> n;
  
  vector<int> k(n);
  for (int i = 1; i < n; i++)
{
  cin >> k[i];
}
  
  sort(k.begin(), k.end());
  for (int i = 1; i <= n; i++)
{
  if (k[i] != i)
{
  cout << i;
  return 0;
}
}
}