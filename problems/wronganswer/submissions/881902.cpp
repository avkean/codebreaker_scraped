#include <bits/stdc++.h>
using namespace std;

int main()
{
  int A, B;
  cin >> A >> B;
  if (A + B == 0)
{
  cout << 9;
} else if (A + B >= 10)
{
  cout << 6;
} else
{
  cout << A + B - 1;
}
  return 0;
}