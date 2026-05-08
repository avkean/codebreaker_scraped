#include <bits/stdc++.h>
using namespace std;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0);
  int N;
  cin >> N;
  vector<int> A(N);
  int sum = 0;
  for (int i = 0; i < N; i++) {
    cin >> A[i];
    if (A[i] <= 5) {
      cout << "No";
      return 0;
    }
    sum += A[i];
  }
  if (sum >= 8 * N) {
    cout << "Yes";
  } else {
    cout << "No";
  }
}