/*
_____________________.
|____________________|   $$\                                                            $$\           $$\        $$\               
|____________________|   $$ |                                                           \__|          $$ |       $$ |              
|____________________| $$$$$$\    $$$$$$\  $$$$$$\  $$$$$$$\   $$$$$$$\        $$$$$$\  $$\  $$$$$$\  $$$$$$$\ $$$$$$\    $$$$$$$\ 
|____________________| \_$$  _|  $$  __$$\ \____$$\ $$  __$$\ $$  _____|      $$  __$$\ $$ |$$  __$$\ $$  __$$\\_$$  _|  $$  _____|
|____________________|   $$ |    $$ |  \__|$$$$$$$ |$$ |  $$ |\$$$$$$\        $$ |  \__|$$ |$$ /  $$ |$$ |  $$ | $$ |    \$$$$$$\  
                         $$ |$$\ $$ |     $$  __$$ |$$ |  $$ | \____$$\       $$ |      $$ |$$ |  $$ |$$ |  $$ | $$ |$$\  \____$$\ 
                         \$$$$  |$$ |     \$$$$$$$ |$$ |  $$ |$$$$$$$  |      $$ |      $$ |\$$$$$$$ |$$ |  $$ | \$$$$  |$$$$$$$  |
            へ   ♡        \____/ \__|      \_______|\__|  \__|\_______/       \__|      \__| \____$$ |\__|  \__|  \____/ \_______/ 
         ૮ - ՛)                                                                             $$\   $$ |    
         / ⁻ ៸|                                                                              \$$$$$$  |   are human rights :3
     乀 (ˍ,ل ل                                                                               \______/ 
 
*/

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

template <typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, 
                         tree_order_statistics_node_update>;
template <typename T>
using ordered_multiset = tree<pair<T, long long>, null_type, 
                      less<pair<T, long long>>, rb_tree_tag, 
                         tree_order_statistics_node_update>;
 
using namespace std;
using namespace __gnu_pbds;
 
#define ll int
#define ull unsigned long long
#define ld float
#define inf 2e15+4
#define pb push_back
#define se second
#define fi first
#define endl '\n'
#define mp make_pair
#define pll pair<ll,ll>
#define kth_smallest find_by_order
#define num_of_smaller order_of_key
#define fori(x) for(ll i=0;i<x;i++)
#define forj(y) for(ll j=0;j<y;j++)
#define fork(z) for(ll k=0;k<z;k++)
#define forl(a) for(ll l=0;l<a;l++)
 
#define DEBUG
 
#ifdef DEBUG
#define show(x) cerr<<#x<<" is "<<x<<endl;
#define show2(x,y) cerr<<#x<<" is "<<x<<" "<<#y<<" is "<<y<<endl;
#define show3(x,y,z) cerr<<#x<<" is "<<x<<" "<<#y<<" is "<<y<<" "<<#z<<" is "<<z<<endl;
#define show4(x,y,z,a) cerr<<#x<<" is "<<x<<" "<<#y<<" is "<<y<<" "<<#z<<" is "<<z<<" "<<#a<<" is "<<a<<endl;
#define show_vec(a) for(auto &i:a)cerr<<i<<" ";cerr<<endl;
#define skillissue cerr<<"your code is running\n";
#define getchar_unlocked _getchar_nolock // comment before submission
#else
#define show(x)
#define show2(x,y)
#define show3(x,y,z)
#define show4(x,y,z,a)
#define show_vec(a)
#define skillissue
#endif
 
/*
 
inline int readint() {
    int x=0; char ch=getchar_unlocked(); bool s=1;
    while(ch<'0'||ch>'9'){if(ch=='-')s=0;ch=getchar_unlocked();}
    while(ch>='0'&&ch<='9'){x=(x<<3)+(x<<1)+ch-'0';ch=getchar_unlocked();}
    return s?x:-x;
}
 
*/

#include "cyberland_apio23.h"

#include <vector>


vector<ll>par;

ll findpar(ll a){
	if(par[a]==a)return a;
	return par[a]=findpar(par[a]);
}
void merge(ll a,ll b){
	par[findpar(a)]=findpar(b);
}

double solve(int N, int M, int K, int H, std::vector<int> x, std::vector<int> y, std::vector<int> c, std::vector<int> arr) {
    K=min(K,(int)70);
    par.clear();
    fori(N)par.pb(i);
    vector<pll>adj[N];
    fori(M){
		adj[x[i]].pb(mp(c[i],y[i]));
		adj[y[i]].pb(mp(c[i],x[i]));
		if(x[i]!=H and y[i]!=H)merge(x[i],y[i]);
	}
	ld dist[N][K+2];
	fori(N)forj(K+2)dist[i][j]=inf;
	dist[0][0]=0;
	fori(N){
		if(findpar(0)==findpar(i)){
			if(arr[i]==0)dist[i][0]=0;
		}
	}
	fori(K+1){
		priority_queue<pair<ld,ll>,vector<pair<ld,ll>>,greater<pair<ld,ll>>>pq;
		forj(N){
			if(dist[j][i]<=1.5e15 and j!=H){
				if(arr[j]==2){
					for(auto [d,u]:adj[j])
						
						if((dist[j][i]/2) + (ld)d - 1e-8 < dist[u][i+1]){
							pq.push(mp((dist[j][i]/2) + (ld)d,u));
							dist[u][i+1]=min((dist[j][i]/2) + (ld)d,dist[u][i+1]);
						}
						
						
						
				}
				pq.push(mp(dist[j][i],j));
				
			}
		}
		bool vis[N];memset(vis,0,sizeof(vis));
		while(pq.size()){
			ld cost=pq.top().fi;
			ll at=pq.top().se;
			//show2(cost,at)
			pq.pop();
			if(vis[at])continue;
			dist[at][i+1]=min(dist[at][i+1],cost);
			vis[at]=1;
			if(at==H)continue;
			for(auto [d,u]:adj[at]){
				//show3(d,u,at)
				//show2(u,(ld)d+cost)
				if(cost + (ld)d - 1e-8< dist[u][i+1]){
					dist[u][i+1] = min(cost + (ld)d,dist[u][i+1]);
					pq.push(mp(cost + (ld)d, u));
				}
			}
		}
	}
	if(dist[H][K+1]<1.5e15)
	return dist[H][K+1];
	return -1;
	
	
}



