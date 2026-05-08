#include <bits/stdc++.h>
using namespace std;
#define int long long 
#define pll pair<int, int>
#define mp make_pair
#define pb push_back
#define f first
#define s second
#define endl '\n'

signed main(){
	int n, m;cin>>n>>m;
	vector<int> v(n), disc(n);
	for(int i=0;i<n;i++){
		cin>>v[i];
		disc[i]=v[i];
	}
	vector<vector<int>> st(n), en(n);
	vector<pair<int,int>> seg(m);
	for(int i=0;i<m;i++){
		cin>>seg[i].f>>seg[i].s;
		seg[i].f--;
		seg[i].s--;
		st[seg[i].f].pb(i);
		en[seg[i].s].pb(i);
	}
	sort(disc.begin(),disc.end());
	disc.erase(unique(disc.begin(),disc.end()),disc.end());
	for(int i=0;i<n;i++){
		v[i]=lower_bound(disc.begin(),disc.end(),v[i])-disc.begin();
	}

	vector<vector<int>> occ(n);
	for(int i=0;i<n;i++){
		occ[v[i]].pb(i);
	}
	int ubl=n, lbr=-1;
	set<pair<int,int>> alive;
	vector<int> prv(n, -1);
	for(int i=0;i<n;i++){
		for(auto si : st[i]){
			alive.insert({seg[si].f, si});
		}
		int low=(alive.empty() ? n : (*alive.begin()).f);
		//printf("i %lld, low %lld, v[i] %lld, prv[v[i]] %lld\n", i, low, v[i], prv[v[i]]);
		if(prv[v[i]] >= low){
			ubl=i;
			break;
		}
		prv[v[i]]=i;
		for(auto si : en[i]){
			alive.erase({seg[si].f, si});
		}
	}
	alive.clear();
	prv.assign(n, n);

	for(int i=n-1;i>=0;i--){
		for(auto si : en[i]){
			alive.insert({seg[si].s, si});
		}
		int high=(alive.empty() ? -1 : (*prev(alive.end())).f);
		if(prv[v[i]] <= high){
			lbr=i;
			break;
		}
		prv[v[i]]=i;
		for(auto si : st[i]){
			alive.erase({seg[si].s, si});
		}
	}
	alive.clear();
	int ans=min({n, lbr+1, n-ubl}), msf=-1;
	//printf("ubl %lld, lbr %lld\n", ubl, lbr);
	//return 0;
	vector<int> co(n, -1);
	for(int l=0;l<ubl;l++){
		for(auto si: st[l]){
			alive.insert({seg[si].s, si});
		}
		int high=(alive.empty() ? -1 : (*prev(alive.end())).f);
		auto it=upper_bound(occ[v[l]].begin(),occ[v[l]].end(),high);
		if(it != occ[v[l]].begin()){
			co[l]=*prev(it);
		}
		msf=max(msf, co[l]);
		//printf("l %lld, co[l] %lld\n", l, co[l]);
		ans=min(ans, max(0ll, max(lbr, msf)-l));
		for(auto si : en[l]){
			alive.erase({seg[si].s, si});
		}
	}
	cout<<ans;
}
