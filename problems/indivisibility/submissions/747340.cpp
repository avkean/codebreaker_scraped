#include <bits/stdc++.h>
using namespace std;

int main() {
	int Q;
	cin >> Q;
	long long A[Q];
	for (int i=0; i<Q; i++) {
	    cin >> A[i];
	    cout << A[i] - (A[i]/2 + A[i]/3 + A[i]/5 + A[i]/7) + (A[i]/6 + A[i]/10 + A[i]/14 + A[i]/15 + A[i]/21 + A[i]/35) - (A[i]/105 + A[i]/70 + A[i]/42 + A[i]/30) + A[i]/210 << " ";
	}
}
