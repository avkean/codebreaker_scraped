#include <bits/stdc++.h>

bool jump(int x);

void escape(int n)
{
    int lo=0,hi=n+2,pos=0;
	while(lo<hi-1)
	{
		int mid = lo+(hi-lo)/2;
		int diff = (mid-pos+n)%n;
		pos=mid;
		if(jump(diff)) lo=mid;
		else hi=mid;
	}
	int diff = (lo-pos+n)%n;
	jump(diff);
}
