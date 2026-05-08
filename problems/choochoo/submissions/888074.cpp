#include <bits/stdc++.h>
using namespace std;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0);
  int n;
  cin >> n;
  vector<string> a(n);
  int count = 0;
  for (int i = 0; i < n; i++) {
    cin >> a[i];
    if (a[i] == "chugga") count++;
  }
  if (count & 1) cout << "choo CHOO";
  else cout << "CHOO choo";
}