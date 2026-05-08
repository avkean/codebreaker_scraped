#include "sorting2.h"
#include <bits/stdc++.h>
using namespace std;

void sort_questions(int N, int Q, int A[]) {
	for(int i=0;i<N;i++)A[i]=i+1;
	stable_sort(A,A+N,compare_difficulty);
	return;
}
