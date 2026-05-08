#include <bits/stdc++.h>
using namespace std;
#define int long long
bool check(int D, int n, int k, vector<int> l)
{
  vector<int> v(D + 1);
  int j = 0;// pointer on l which lengths of our nodes
  int nodes = 1;
  int available_nodes = 0, ans = -1;
  v[0]++;
  v[1]--;
  int running_sum = 0;
  for (int i = 0; i <= D; i++)
  {
    // we want to know how many nodes are at exact i depth
    running_sum += v[i];
    nodes = running_sum;
    if(i + 2 <= D){
      while (nodes > 0 && j < n)
      {
        int length = l[j];
        int left = (length - 1) / 2;
        int right = length  - 1 - left;
        // i + 1, i + 2, ..... i + left + 1
        // i + 1, i + 2, ..... i + right + 1
        v[i + 2] += 2;
        if(i + left + 2 <= D)
          v[i + left + 2]--;
        if(i + right + 2 <= D)
          v[i + right + 2]--;
        nodes--;
        j++;
      }
    }
    available_nodes += nodes;
    if (available_nodes >= k)
    {
      return true;
    }
  }
  return false;
}
signed main()
{
  int n, k, sum = 1, nodes = 1, ans = -1;
  cin >> n >> k;
  vector<int> l(n);
  
  for (int i = 0; i < n; i++)
  {
    cin >> l[i];
    sum += l[i];
  }
  if (sum - 2 * n < k)
  {
    cout << -1 << endl;
    return 0;
  }
  sort(l.rbegin(), l.rend());
  int low = 1, high = 1e6;
  while (low <= high)
  {
    int mid = (low + high) / 2;
    if (check(mid, n, k, l) == true)
    {
      high = mid - 1;
      ans = mid;
    }
    else
    {
      low = mid + 1;
    }
  }
  cout << ans << endl;
}



