#include <bits/stdc++.h>
using namespace std;

int main () {
	int N, i;
	scanf ("%d", &N);
	map <int, int> freq;
	int current_k = 0;
	for (i = 0; i < N; i++) {
		int type, x;
		scanf ("%d %d", &type, &x);
		if (type == 1) {
		    freq[x]++;
		    if (x == current_k + 1) {
			while(freq.count(current_k + 1) && freq[current_k + 1] >= 1) {
			    current_k++;
			    }
		    }
		}
		else if (type == 2) {
			if (freq.count(x) && freq[x] > 0) {
		    freq[x]--;
		    if (freq[x] == 0) {
		        freq.erase(x);
		        if (x <= current_k) {
		            current_k = x - 1;
		        	}
		    	}
			}
		}
		printf("%d\n", current_k);
	}
	return 0;
}