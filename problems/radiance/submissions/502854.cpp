#include <bits/stdc++.h>
using namespace std;
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
int occ[500005];
int rev[500005];
unsigned int rng[]={4129242157,2316872901,2910119715,2192497805,1289892287,3754622374,1707349709,4059764861,2937160144,4003615942,1595204613,3663740419,3913916579,759521331,826139688,86866860,1732773468,2785939326,3864855450,2421510575,2254412502,2115978279,3200977753,1959070110,1638460176};
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int n,q;
	cin >> n >> q;
	basic_string<int> val[n];
	int arr[n];
	for(int i=0; i<n; i++){
		cin >> arr[i];
		val[arr[i]].push_back(i);
	}
	for(int i=0; i<n; i++) val[i].push_back(n+5);
	for(int i=0; i<q; i++){
		int a,b;
		cin >> a >> b;
		int range=b-a+1,cn=0;
		pair<int,int> ans={0,0},most={0,0};
		for(int j=0; j<25; j++){
			int x=arr[rng[j]%range+a];
			occ[x]++;
			if(occ[x]==1){
				rev[cn]=x;
				cn++;
			}
			most=max(most,{occ[x],x});
			if(occ[x]>=12) break;
		}
		for(int j=0; j<cn; j++){
			occ[rev[j]]=0;
			rev[j]=0;
		}
		cn=0;
		int x=most.second;
		ans={upper_bound(val[x].begin(),val[x].end(),b)-lower_bound(val[x].begin(),val[x].end(),a),x};
		if(ans.first*5>=range*4) cout << ans.second << '\n';
		else cout << -1 << '\n';
	}
}
