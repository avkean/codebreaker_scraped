#include <bits/stdc++.h>
using namespace std;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0);
  int N;
  string S;
  cin >> N >> S;
  int count = 0;
  bool a, b, c;
  a = false; b = false; c = false;
  for (int i = 0; i < N; i++) {
    if (S[i] == 'A') {
      a = true;
    } else if (S[i] == 'B') {
      b = true;
    } else if (S[i] == 'C') {
      c = true;
    }
    if (a == true && b == true && c == true) {
      cout << i + 1;
      break;
    }
  }
}