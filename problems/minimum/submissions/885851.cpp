#include <bits/stdc++.h>

int findMin(int N, int A[]) {
	return *std::min_element(A, A+N);
}