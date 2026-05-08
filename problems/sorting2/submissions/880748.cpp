#include "sorting2.h"
#include <bits/stdc++.h>
using namespace std;
void sort_questions(int N, int Q, int A[]) {
    vector<int> v;
    for(int i = 1; i <= N; i++) v.push_back(i);
	stable_sort(v.begin(), v.end(), compare_difficulty);
	for(int i = 0; i < N; i++) A[i] = v[i];
	return;
}

