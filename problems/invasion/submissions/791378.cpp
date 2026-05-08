#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pll pair<int, int>
#define mp make_pair
#define pb push_back
#define f first
#define s second
#define endl '\n'
#define ld long double
#define sz(x) static_cast<int>((x).size())
#define i5 tuple<int,int,int,int,int>
#define all(x) x.begin(), x.end()
#define iii tuple<int,int,int>
	
signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	int n,k;cin>>n>>k;
	vector<vector<int>> al(n+1), up(n+1, vector<int>(20, n));
	vector<int> dep(n+1, 0), in(n+1, 0), iti(n+1, 0), out(n+1, 0);
	for(int i=0;i<n-1;i++){
		int a,b;cin>>a>>b;
		al[a].pb(b);
		al[b].pb(a);
	}
	int t=0;
	auto dfs=[&](auto && dfs, int x, int p)->void{
		in[x]=t++;
		iti[t-1]=x;
		for(auto it:al[x]){
			if(it==p)continue;
			dep[it]=dep[x]+1;
			up[it][0]=x;
			dfs(dfs, it, x);
		}
		out[x]=t-1;
		//printf("%lld has in %lld out %lld\n", x, in[x], out[x]);
	};
	dfs(dfs, 0, n);
	for(int j=1;j<20;j++){
		for(int i=0;i<n;i++){
			up[i][j]=up[up[i][j-1]][j-1];
		}
	}
	auto lca=[&](int a, int b)->int{
		if(dep[b] < dep[a])swap(a, b);
		int rb=dep[b]-dep[a];
		for(int i=0;i<19;i++) if((1<<i)&rb)b=up[b][i];
		if(a==b)return a;
		for(int i=19;i>=0;i--) if(up[a][i] != up[b][i])a=up[a][i], b=up[b][i];
		return up[a][0];
	};
	auto dist=[&](int a, int b)->int{
		int l=lca(a, b);
		return dep[a]+dep[b]-2*dep[l];
	};
	int cnt=0, ans=1, ptr=0;
	set<int> s; 
	for(int i=0;i<n;i++){
		//cout<<"\n ------- " << i <<" --------\n";
		// add i;
		while(ptr <= n){
			// add ptr
			/*for(auto it:s){
				cout<<it<<" ";
			}
			cout<<endl;*/
			int c=in[ptr], toadd=0;
			//printf("adding %lld\n", ptr);
			if(s.empty())toadd=1;
			else{
				int head=lca(iti[*s.begin()], iti[*(prev(s.end()))]);
				//printf("head is %lld\n", head);
				if(c < in[head] or c > out[head]){
					toadd=dist(head, iti[c]);
				}
				else {
					auto nxt=s.lower_bound(c);
					auto prv=nxt;
					if(prv!=s.begin()) prv=prev(prv);
					if(nxt==s.end()) nxt=prv;
					int nl=lca(iti[*nxt], iti[c]), pl=lca(iti[*prv], iti[c]);
					int nd=dist(nl, iti[c]), pd=dist(pl, iti[c]);
					//printf("c %lld, ptr %lld, iti[c] %lld\n", c, ptr, iti[c]);
					//printf("nxt %lld, prv %lld, nodenxt %lld, nodeprv %lld, nl %lld, pl %lld, nd %lld, pd %lld\n", *nxt, *prv, iti[*nxt], iti[*prv], nl, pl, nd, pd);
					toadd=min(nd, pd);
				}
			}
			// if works keep
			//printf("cnt is %lld, toadd is %lld\n", cnt, toadd);
			if(cnt+toadd <= k){
				s.insert(c);
				cnt+=toadd;
				ptr++;
			}
			else break;
		}
		
		ans=max(ans, ptr-i);
		
		// remove i;
		int c=in[i], torem=0;
		s.erase(c);
		if(s.empty())torem=1;
		else{
			int head=lca(iti[*s.begin()], iti[*(prev(s.end()))]);
			if(c < in[head] or c > out[head]){
				torem=dist(head, iti[c]);
			}
			else {
				auto nxt=s.lower_bound(c);
				auto prv=nxt;
				if(prv!=s.begin()) prv=prev(prv);
				if(nxt==s.end()) nxt=prv;
				int nl=lca(iti[*nxt], iti[c]), pl=lca(iti[*prv], iti[c]);
				int nd=dist(nl, iti[c]), pd=dist(pl, iti[c]);
				//printf("nxt %lld, prv %lld, nl %lld, pl %lld, nd %lld, pd %lld\n", *nxt, *prv,nl, pl, nd, pd);
				torem=min(nd, pd);
			}
		}
		//printf("to remove %lld\n", torem);
		cnt-=torem;
	}
	cout<<ans;
}
