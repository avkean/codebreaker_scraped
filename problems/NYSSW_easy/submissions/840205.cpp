#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main(){
	ios_base::sync_with_stdio(0);cin.tie(0);
	int n,a,q,l,r,x,lo,hi,m;
	vector<int>v;
	vector<int>v1;
	cin>>n;
	for(int i=0;i<n;i++){
		cin>>a;
		if((i+1)<=a) v.push_back((i+1)*(n-a+1));
		else v.push_back((a)*(n-i));
	}
	for(int i=0;i<n;i++){
		v1.push_back(v[i]);
	}
	for(int i=1;i<n;i++){
		v1[i]+=v1[i-1];
		}
	cin>>q;
	for(int i=0;i<q;i++){
		cin>>l>>r>>x;
		lo=l-2;
		hi=r;
		while(hi-lo>1){
			m=(lo+hi)/2;
			if((v1[m]-v1[l-1]+v[l-1])<x) lo=m;
			else hi=m;
		}
		if(hi+1>r) cout<<-1;
		else cout<<hi+1;
		cout<<"\n";
		}
		
}