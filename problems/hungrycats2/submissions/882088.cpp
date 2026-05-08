#include <bits/stdc++.h>
using namespace std;

int main()
{
  int n;
  cin >> n;
  
  vector<int> h(n);
  for (int i = 0; i < n; i++)
{
  cin >> h[i];
}

  sort(h.begin(), h.end());
  
  if (h[0] == h[1])
{
  cout << "NO";
  return 0;
} 

  for (int i = 2; i < n; i++)
{
  if (h[i] - h[i-1] <= 1)
{
  cout << "NO"; 
  return 0;
}
}

  cout << "YES";
  return 0;
}