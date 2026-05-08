#include <bits/stdc++.h>
using namespace std;
#define mp make_pair
#define pb push_back
#define f first
#define s second
#define ld long double
#define sz(x) static_cast<int>((x).size())
#define i5 tuple<int,int,int,int,int>
#define all(x) x.begin(), x.end()
#define iii tuple<int,int,int>
#define eb emplace_back
#define mt make_tuple
#define pll pair<int,int>
#define int long long

signed main(){
	int n;cin>>n;
	string s;cin>>s;
	map<char, vector<int>> pos;
	for(int i=0;i<n;i++){
		pos[s[i]].pb(i);
	}
	int q;cin>>q;
	vector<int> sq;
	for(int i=0;i<=1e7;i++){
		sq.pb(i * i);
	}
	auto get=[&](int ind)->pll{
		int k=upper_bound(all(sq), ind)-sq.begin()-1;
		//printf("ind %lld, k %lld\n", ind, k);
		int sx, sy, r=ind-k*k;
		assert(r <= 2*k);
		if(k%2){
			sx=-k/2, sy=-k/2;
			if(r==0)return mp(sx,sy);
			if(r <= k+1){
				return mp(sx+r-1, sy-1);
			}
			else {
				return mp(sx+k, sy-1+r-k-1);
			}
		}
		else{
			sx=k/2, sy=k/2-1;
			if(r==0)return mp(sx, sy);
			if(r <= k+1){
				return mp(sx-(r-1), sy+1);
			}
			else {
				return mp(sx-k, sy+1-(r-k-1));
			}
		}
	};
	/*for(int i=1;i<=25;i++){
		auto [a, b] = get(i);
		cout<<i<<" : " <<a<<" "<<b<<endl;
	}
	return 0;*/
	while(q--){
		int a, b;
		char x, y;
		cin>>a>>x>>b>>y;
		int c1=(a-1) / sz(pos[x]), c2= (b-1) / sz(pos[y]);
		int i1=c1 * n + pos[x][a - c1 * sz(pos[x])-1]+1;
		int i2=c2 * n + pos[y][b - c2 * sz(pos[y])-1]+1;
		//printf("i1 %lld, i2 %lld\n", i1, i2);
		pll p1=get(i1), p2=get(i2);
		cout<<abs(p1.f - p2.f) + abs(p2.s - p1.s)<<"\n";
	}
}
