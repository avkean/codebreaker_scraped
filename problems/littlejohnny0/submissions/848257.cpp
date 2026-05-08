#include <bits/stdc++.h>
#include "littlejohnny0.h"
using namespace std;

vector<int> solve(int N) {
  vector<int> first, second, A(2 * N + 1);
  int sum = 0;
  first.push_back(1);
  for (int i = 2; i < 2 * N; i++)
  {
    first.push_back(i);
    int result = query(first);
    if (result != 0)
    {
      first.pop_back();
      second.push_back(i);
      A[i] = result;
      sum += result;
    }
  }
  second.push_back(2 * N);
  A[2 * N] = N * (N + 1) / 2 - sum;
  sum = 0;
  for (int i = 0; i < N - 1; i++)
  {
    second.push_back(first[i]);
    int result = query(second);
    A[first[i]] = result;
    sum += result;
    second.pop_back();
  }
  A[first[N - 1]] = N * (N + 1) / 2 - sum;
  vector<int> output;
  for (int i = 1; i <= 2 * N; i++)
  {
    output.push_back(A[i]);
  }
  return output;
}

