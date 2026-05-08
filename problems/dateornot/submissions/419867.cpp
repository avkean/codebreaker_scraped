#include <bits/stdc++.h>
using namespace std;
#include "dateornot.h"
vector<pair<int,int> > find_dates(int n, int q, int st){
	vector<int> gf;
	vector<pair<int,int> > ret;
	int cur=0;
	for(int i=2; i<=n; i++){
		int x=ask_s(1,i);
		if(x>cur){
			cur=x;
			int lo=1,hi=i-1,mid;
			while(lo<hi){
				mid=(lo+hi+1)/2;
				int org=gf.end()-lower_bound(gf.begin(),gf.end(),mid);
				if(org==ask_s(mid,i)) hi=mid-1;
				else lo=mid;
			}
			ret.push_back({lo,i});
			gf.push_back(lo);
			sort(gf.begin(),gf.end());
		}
	}
	return ret;
}