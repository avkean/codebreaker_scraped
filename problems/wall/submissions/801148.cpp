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
     乀 (ˍ,ل ل                       													     \______/ 
 
*/
 
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
 
using namespace std;
using namespace __gnu_pbds;
 
#define ll int
#define ull unsigned long long
#define ld long double
#define inf (ll)1e9+4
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

#include "wall.h"


struct node{
	node *l,*r;
	ll S,E,M,lazymin,lazymax;
	node (ll s,ll e){
		S=s;E=e;
		lazymin=0;
		lazymax=0;
		M=(S+E)>>1;
		if(S==E)return;
		l=new node(S,M);
		r=new node(M+1,E);
	}
	void prop(){
		if(S==E){
			return;
		}
		if(l->lazymax < lazymin){ // do something
			l->lazymax = lazymin;
			l->lazymin = lazymin;
		}else if(l->lazymin > lazymax){
			l->lazymax = lazymax;
			l->lazymin = lazymax;
		}else{
			l->lazymin=max(l->lazymin,lazymin);
			l->lazymax=min(l->lazymax,lazymax);
		}
		
		if(r->lazymax < lazymin){ // do something
			r->lazymax = lazymin;
			r->lazymin = lazymin;
		}else if(r->lazymin > lazymax){
			r->lazymax = lazymax;
			r->lazymin = lazymax;
		}else{
			r->lazymin=max(r->lazymin,lazymin);
			r->lazymax=min(r->lazymax,lazymax);
		}
		//if(l->lazymin > l->lazymax) l->lazymin = l->lazymax;
		//if(r->lazymin > r->lazymax) r->lazymin = r->lazymax;
	}
	void chmin(ll x,ll y,ll val){
		if(x>E or y<S)return;
		if(x<=S and E<=y){
			if(val<lazymax){
				lazymax=val;
				
			}
			lazymin=min(lazymax,lazymin);
			return;
		}
		prop();
		l->chmin(x,y,val);
		r->chmin(x,y,val);
		lazymax=max({l->lazymax,r->lazymax,l->lazymin,r->lazymin});
		lazymin=min({l->lazymax,r->lazymax,l->lazymin,r->lazymin});
	}
	void chmax(ll x,ll y,ll val){
		if(x>E or y<S)return;
		if(x<=S and E<=y){
			if(val>lazymin){
				lazymin=val;
			}
				lazymax=max(lazymax,lazymin);
			return;
		}
		prop();
		l->chmax(x,y,val);
		r->chmax(x,y,val);
		lazymax=max({l->lazymax,r->lazymax,l->lazymin,r->lazymin});
		lazymin=min({l->lazymax,r->lazymax,l->lazymin,r->lazymin});
	}
	ll qrymax(ll x){
		if(S==E)return lazymax;
		prop();
		if(x<=M)return l->qrymax(x);
		else return r->qrymax(x);
	}
};



void buildWall(int n, int k, int op[], int left[], int right[], int height[], int finalHeight[]){
	node *root=new node(0,n-1);
	fori(k){
		if(op[i]-1==0){
			root->chmax(left[i],right[i],height[i]);
		}else{
			root->chmin(left[i],right[i],height[i]);
		}
	}
	fori(n){
		finalHeight[i]=root->qrymax(i);
	}
}

