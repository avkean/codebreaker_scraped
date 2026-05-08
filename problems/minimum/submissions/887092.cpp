#include <bits/stdc++.h>
using namespace std;
int findMin(int N, int A[]) {
  return *min_element(A, A + N);
}
