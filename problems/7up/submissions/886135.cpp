#include <bits/stdc++.h>
using namespace std;

int main()
{
  int N, K, X;
  cin >> N >> K >> X;
  for (int i = 0; i < K; i++)
{
  int seven = 0;
  string s = to_string(X);
  for (char c : s)
{
  if (c == '7')
{
  seven++;
  break;
} 
} if (X % 7 == 0 || seven == 1)
{
  cout << "UP!" << endl;
} 

  else
{
  cout << X << "\n";
}
  X += N;
}
  return 0;
}
