#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <iostream>
#include <vector>
#include <utility>
#include <algorithm>
#include <cstdio>
using namespace std;



/*
_____________________. 
|____________________|
|____________________|
|____________________|   $$\                                                            $$\           $$\        $$\               
|____________________|   $$ |                                                           \__|          $$ |       $$ |              
|____________________| $$$$$$\    $$$$$$\  $$$$$$\  $$$$$$$\   $$$$$$$\        $$$$$$\  $$\  $$$$$$\  $$$$$$$\ $$$$$$\    $$$$$$$\ 
                       \_$$  _|  $$  __$$\ \____$$\ $$  __$$\ $$  _____|      $$  __$$\ $$ |$$  __$$\ $$  __$$\\_$$  _|  $$  _____|
                         $$ |    $$ |  \__|$$$$$$$ |$$ |  $$ |\$$$$$$\        $$ |  \__|$$ |$$ /  $$ |$$ |  $$ | $$ |    \$$$$$$\  
                         $$ |$$\ $$ |     $$  __$$ |$$ |  $$ | \____$$\       $$ |      $$ |$$ |  $$ |$$ |  $$ | $$ |$$\  \____$$\ 
                         \$$$$  |$$ |     \$$$$$$$ |$$ |  $$ |$$$$$$$  |      $$ |      $$ |\$$$$$$$ |$$ |  $$ | \$$$$  |$$$$$$$  |
            へ   ♡        \____/ \__|      \_______|\__|  \__|\_______/       \__|      \__| \____$$ |\__|  \__|  \____/ \_______/ 
         ૮ - ՛)                                                                             $$\   $$ |    
         / ⁻ ៸|                                                                              \$$$$$$  |   are human rights :3
     乀 (ˍ,ل ل                       													     \______/ 

*/

#define ll int
#define ld long double
#define endl '\n'
#define pll pair<ll,ll>
#define pllpll pair<ll,pll>
#define inf (ll)1e9+1
#define vll vector<ll>
#define se second
#define fi first
#define pb push_back
#define mp make_pair
#define show(x) cerr << #x << " is " << x << endl;
#define show2(x,y) cerr << #x << " is " << x << " " << #y << " is " << y << endl;
#define show3(x,y,z) cerr << #x << " is " << x << " " << #y << " is " << y << " " << #z << " is " << z << endl;
#define show4(x,y,z,a) cerr << #x << " is " << x << " " << #y << " is " << y << " " << #z << " is " << z << " " << #a << " is " << a << endl;
#define show_vec(a) for(auto &x:a)cerr<<x<<' ';cerr<<endl;
#define discretize(x) sort(x.begin(), x.end()); x.erase(unique(x.begin(), x.end()), x.end());
#define input() ({ int x=0; char ch=getchar_unlocked(); bool s=1; while(ch<'0'||ch>'9'){if(ch=='-')s=0;ch=getchar_unlocked();} while(ch>='0'&&ch<='9'){x=(x<<3)+(x<<1)+ch-'0';ch=getchar_unlocked();} s?x:-x; })

/*
 
// #define getchar_unlocked _getchar_nolock // comment before submission

inline int readint() {
    int x=0; char ch=getchar_unlocked(); bool s=1;
    while(ch<'0'||ch>'9'){if(ch=='-')s=0;ch=getchar_unlocked();}
    while(ch>='0'&&ch<='9'){x=(x<<3)+(x<<1)+ch-'0';ch=getchar_unlocked();}
    return s?x:-x;
}

*/
struct node {
    ll S, E, M,val; 
    node *l, *r;
    node (ll s, ll e) {
        S = s;
        E = e;M=(S+E)/2;
        val = inf;
        if (S == E) return;
        l = nullptr;
        //r = nullptr;
    }
    void up(ll p, ll v) {
		if(S==E) {
			val = v;
			return;
		}
		prop();
		if (p <= M) l->up(p,v);
		else r->up(p,v);
		val = min(l->val, r->val); // *
	}
    void prop() {
        //if (S == E) return;
        if (l == nullptr) {
            l = new node(S, M);
            r = new node(M + 1, E);
        }
    }
    ll qry(ll x, ll y) {
        if (E < x || S > y) return inf; // *
        if (x <= S && E <= y) return val;
        prop();
        return min(l->qry(x, y), r->qry(x, y)); // *
    }
};
int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); 
	cout.tie(0);
	ll n,q;n=input();q=input();
	node *root=new node(1LL,(ll)1e9);
	ll arr[n];
	for(ll i=0;i<n;i++){
		arr[i]=input();
		root->up(arr[i],i);
	}
	ll a,b,c,ans;
	while(q--){
		a=input();b=input();c=input();
		if(a==1){
			root->up(arr[b],c);
			root->up(arr[c],b);
			swap(arr[b],arr[c]);
		}else{
			ans=root->qry(b,c);
			if(ans>=inf)cout<<-1<<endl;
			else cout<<ans<<endl;
		}
	}
}
 
