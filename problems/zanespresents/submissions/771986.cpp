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
 
#define ll long long
#define ull unsigned long long
#define ld long double
#define inf (ll)1e18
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


struct line{
    ll m,c;
    line(){
        m=0,c=-3e18;
    }
    line(ll _m, ll _c){
        m=_m;
        c=_c;
    }
    ll operator ()(ll x){
        return m*x+c;
    }
};

// alternative sgt for Lichao
struct node{
    ll s,e,m;
    line val;
    node *l,*r;
    node(ll _s, ll _e){
        s=_s;
        e=_e;
        m=(s+e)>>1;
        l= nullptr,r= nullptr;
    }
    void create(){
        l=new node(s,m);
        r=new node(m+1,e);
    }
    void up(line a){
        if (a(s)>val(s)) swap(a,val); //keep the first s first
        if (val(e)>a(e)) return; //line wins everytime
        //val(s)>=a(s) always 
        if (s==e) return;
        if (l==nullptr){
            create();
        }
        if (val(m)>a(m)){
            r->up(a);
        } else{
            swap(a,val);
            l->up(a);
        }
    }
    ll qry(ll p){
        if (s==e) return val(p);
        if (l==nullptr) return val(p);
        if (p<=m) return max(val(p),l->qry(p));
        return max(val(p),r->qry(p));
    }
}*root; 

int main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	ll n,c;cin>>n>>c;
	ll arr[n];
	root=new node(0,1000000004);
	fori(n)cin>>arr[i];
	ll dp[n+1];dp[n]=0;
	for(ll i=n-1;i>=0;i--){
		if(i==n-1)dp[i]=c;
		else{
			dp[i]=min(c+(arr[i]*arr[i])-root->qry(arr[i]),dp[i+1]+c);
		}
		root->up(*new line(2*arr[i],-dp[i+1]-(arr[i]*arr[i])));
	}
	cout<<dp[0];
}
