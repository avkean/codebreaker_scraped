#include <bits/stdc++.h>
using namespace std;
vector<long long> a(1e6+5);

long long root(long long x) {
    long long l=0;
    long long h=1000000000;
    while (h-l>1) {
        long long m=(h+l)/2;
        long long a = m*m;
        if (a>x)h=m;
        else l=m;
    }
    return l;
}


void init() {
	a[0] = 0;
	a[1] = 1;
	for (long long i = 2; i < 1e6+5; i++) {
		a[i] = i*i*i+root(a[i-1])+root(a[i-2]);
	}
}

long long query(long long x, long long y) {
	//find number less than x
	return upper_bound(a.begin(), a.end(), y)-lower_bound(a.begin(), a.end(), x);
}