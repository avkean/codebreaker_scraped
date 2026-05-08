#include "fish.h"
#include <bits/stdc++.h>
#define s second
#define f first
#define pb push_back
using namespace std;
typedef long long ll;
long long max_weights(int N, int M, vector<int> X, vector<int> Y,
                      vector<int> W) {
	vector<vector<pair<ll,ll>>> col(N), dp0(N), dp1(N); // 0 is inc, 1 is dec
	for(int i=0;i<M;i++){
		col[X[i]].pb({Y[i], W[i]});
		if(X[i]-1 >= 0) {
			dp0[X[i]-1].pb({Y[i], 0});
			dp1[X[i]-1].pb({Y[i], 0});
		}
		if(X[i]+1 < N) {
			dp0[X[i]+1].pb({Y[i], 0});
			dp1[X[i]+1].pb({Y[i], 0});
		}
	}
	for(int i=0;i<N;i++){
		sort(col[i].begin(),col[i].end());
		for(int j=1;j<(int)col[i].size();j++){
			col[i][j].s += col[i][j-1].s;
		}
		sort(dp0[i].begin(),dp0[i].end());
		sort(dp1[i].begin(),dp1[i].end());
	}
	// emp, dp0[0] and dp1[0] as basecases. 
	vector<ll> emp(N, 0);
	auto sum=[&](ll c, ll ht)->ll{
		if(c<0 or c>=N)return 0;
		auto it=upper_bound(col[c].begin(),col[c].end(),make_pair(ht, (ll)1e15));
		if(it==col[c].begin())return 0;
		else return (*prev(it)).s;
	};
	for(int j=0;j<(int)dp0[0].size();j++){
		dp0[0][j].s=dp1[0][j].s=sum(1, dp0[0][j].f);
	}
	for(int i=1;i<N;i++){
		ll ptr=dp0[i-1].size()-1, rmx=0;
		for(int h=dp0[i].size()-1;h>=0;h--){
			while(ptr >= 0 and dp0[i-1][ptr].f >= dp0[i][h].f){
				rmx=max(rmx, dp0[i-1][ptr].s);
				rmx=max(rmx, dp1[i-1][ptr].s);
				ptr--;
			}
			dp1[i][h].s=rmx - sum(i, dp1[i][h].f) + sum(i+1, dp1[i][h].f);
		}
		ptr=0, rmx=(i > 1 ? emp[i-2] : 0); // <-- can transition from emp i-2
		// do the suffix max for i-2.
		vector<ll> sfmx;
		if(i > 1 and !dp0[i-2].empty()) {
			sfmx.resize(dp0[i-2].size());
			ll mx=0;
			for(int j=(int)dp0[i-2].size()-1;j>=0;j--){
				mx=max({dp0[i-2][j].s, dp1[i-2][j].s, mx});
				sfmx[j]=mx;
			}
		}
		ll ptr2=0, rmx2=0;
		for(int h=0;h<(int)dp0[i].size();h++){
			while(ptr < (int)dp0[i-1].size() and dp0[i-1][ptr].f <= dp0[i][h].f){
				ll v=dp0[i-1][ptr].s, a=sum(i-1, dp0[i-1][ptr].f), b=sum(i, dp0[i-1][ptr].f);
				rmx=max(rmx, v-a-b);
				ptr++;
			}
			dp0[i][h].s=rmx + sum(i-1, dp0[i][h].f) + sum(i+1, dp0[i][h].f);
			if(i > 1 and !sfmx.empty()){
				while(ptr2 < (int)dp0[i-2].size() and dp0[i-2][ptr2].f <= dp0[i][h].f){
					rmx2=max(rmx2, dp0[i-2][ptr2].s-sum(i-1, dp0[i-2][ptr2].f));
					ptr2++;
				}
				ll abv=(ptr2==(int)dp0[i-2].size()?0:sfmx[ptr2]);
				dp0[i][h].s=max(dp0[i][h].s, max(abv+sum(i+1, dp0[i][h].f), rmx2+sum(i+1, dp0[i][h].f)+sum(i-1, dp0[i][h].f)));
			}
		}
		// maintain emp by looping thru max of everything;
		emp[i]=max(emp[i], emp[i-1]);
		for(auto [h, v] : dp0[i-1]){
			emp[i]=max(emp[i], v);
		}
		for(auto [h, v] : dp1[i-1]){
			emp[i]=max(emp[i], v);
		}
	}
	/*for(int i=0;i<N;i++){
		printf("\ncol %d\n", i);
		for(auto [h, v] : dp0[i]){
			printf(" (%lld, %lld) ", h, v);
		}
		cout<<endl;
		for(auto [h, v] : dp1[i]){
			printf(" (%lld, %lld) ", h, v);
		}
		cout<<endl;
		cout<<emp[i]<<endl;
	}*/
	ll ans=emp[N-1];
	for(auto [h, v]:dp0[N-1]){
		ans=max(ans, v);
	}
	for(auto [h, v]:dp1[N-1]){
		ans=max(ans, v);
	}
	return ans;
}
