#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() 
{
  int n, m;
  string s, ans = "";
  cin >> n >> m;
  vector<vector<int>> matching(26, vector<int> (m + 1));
  
  for (int i = 0; i < n; i++)
  {
    cin >> s;
    vector<int> freq(26);
    for (int j = 0; j < m; j++)
    {
      freq[s[j] - 'a']++;
    }
    for (int j = 0; j < 26; j++)
    {
      for (int k = 1; k <= freq[j]; k++)
      {
        matching[j][k]++;
      }
    }
  }
  vector<pair<int, char>> characters;
  for (int i = 0; i < 26; i++)
  {
    for (int j = 1; j <= m; j++)
    {
      if (matching[i][j] > 0)
      {
        characters.push_back({matching[i][j], i + 'a'});
      }
      else
      {
        break;
      }
    }
  }
  sort(characters.rbegin(), characters.rend());
  for (int i = 0; i < m; i++)
  {
    ans += characters[i].second;
  }
  cout << ans << endl;
}