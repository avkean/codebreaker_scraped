#include <bits/stdc++.h>
using namespace std;
#include "biscuits.h"
long long count_tastiness(long long x, vector<long long> a) {
	int k=a.size();
	for(int i=k; i<100; i++) a.push_back(0);
	k=100;
	for(int i=0; i<k-1; i++){
		if(a[i]>x){
			a[i+1]+=(a[i]-x)/2ll;
			a[i]-=(a[i]-x)/2ll*2ll;
		}
	}
	long long pot=0,prev=1,pref[k];
	for(int i=0; i<k; i++){
		pot/=2ll;
		pot+=a[i];
		if(a[i]>=x) prev*=2ll;
		else if(pot>=x){
			long long need=x-a[i];
			for(int j=i-1; j>=0; j--){
				need*=2ll;
				if(need<=a[j]){
					if(j) prev+=pref[j-1];
					else prev+=1;
					need=x-(a[j]-need);
				}
				else need-=a[j];
			}
		}
		pref[i]=prev;
	}
	return prev;
}