#include "gap.h"
#include<bits/stdc++.h>
using namespace std;
long long findGap(int T, int N)

{
    set<long long> yay;
	if (T==1){

		long long a= -1;
		long long b = 1e18;
		b++;
		int X = N/2;
		if (N%2==1) X++;
		for (int i = 0;i<X;i++){
			long long x = 0;
			long long y = 0;
			MinMax(a+1,b-1,&x,&y);
			yay.insert(x);
			yay.insert(y);
			a = x;
			b = y;

		}
	}
	else{
	long long mn = 0;
	long long mx = 0;

	MinMax(0,1e18,&mn,&mx);
	long long x = (mx-mn)/(N-1);

	yay.insert(mn);
	yay.insert(mx);
	int c = 0;
	for (long long i =mn+1;i<mx;i=i+x+1){
        long long a = 0;
        long long b = 0;
        MinMax(i,i+x,&a,&b);


        yay.insert(a);
        yay.insert(b);
	}
	}
	long long p = -1;
	long long ans= 0;
	for (set<long long>::iterator it = yay.begin();it!=yay.end();it++){

        if (p!=-1) ans = max(ans,*it-p);
        p = *it;
	}
	return ans;
}