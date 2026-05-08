#include <bits/stdc++.h>
using namespace std;
int main() {
  ios_base::sync_with_stdio(0); cin.tie(0);
  int N; cin >> N;
  vector<int> a(N);
  for (int i = 0; i < N; i++) {
    cin >> a[i];
  }
  sort(a.begin(), a.end());
  int count = 0;
  for (int i = 0; i < N; i++) {
    if (a[i] == a[i + 1]) {
      count++;
    }
  }
  cout << N - count;
}