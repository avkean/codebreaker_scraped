#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pll pair<int,int>

bool check(vector<pll> cats,int n,int k,int m){
	multiset<int> ends;
	// int hused = 0;
	int cath=0;
	for(int i=0;i<n;i++){
		int l = cats[i].first;
		int r = cats[i].second;
		while(!ends.empty() && *ends.begin() < l){
			ends.erase(ends.begin());
		}//remove all cats that already ended
		//if not max houses then just insert
		if(ends.size()<k){
			ends.insert(r);
			cath++;
		}else{//if not then replace the one that ends the last..?
			auto it = prev(ends.end());
			if(*it > r){
				ends.erase(it);
				ends.insert(r);
			}
		}
	}
	// cout<<"choice: "<<k<<"\n";
	// cout<<"cats housed: "<<cath<<"\n";
	return cath >= m;
}


signed main(){
	int n,m;
	cin>>n>>m;
	vector<pll> cats(n);
	for(int i=0;i<n;i++){
		int l,r;
		cin>>l>>r;
		cats[i] = {l,r};
	}
	sort(cats.begin(),cats.end());
	// for(int i=0;i<n;i++){
		// cout<<cats[i].first<<" "<<cats[i].second<<"\n";
	// }
	int lo=1,hi=m;
	while(lo<hi){
		int choice = (lo+hi)/2;
		// cout<<"choice: "<<choice<<"\n";
		// cout<<check(cats,n,choice,m)<<"\n";
		if(check(cats,n,choice,m)){
			hi=choice;
		}else{
			lo=choice+1;
		}
	}
	cout<<lo;
	return 0;
}
