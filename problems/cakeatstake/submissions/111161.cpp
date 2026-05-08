#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include <ext/rope>
using namespace std;
using namespace __gnu_pbds;
using namespace __gnu_cxx;
#define ll long long
#define ii pair<ll,ll>
#define iii pair<ii,ll>
#define fi first
#define se second
#define endl '\n'
#define debug(x) cout << #x << " is " << x << endl;

#define rep(x,start,end) for(auto x=(start)-((start)>(end));x!=(end)-((start)>(end));((start)<(end)?x++:x--))
#define all(x) (x).begin(),(x).end()
#define sz(x) (int)(x).size()

ll MAX(ll a){return a;}
ll MIN(ll a){return a;}
template<typename... Args>
ll MAX(ll a,Args... args){return max(a,MAX(args...));}
template<typename... Args>
ll MIN(ll a,Args... args){return min(a,MIN(args...));}

#define indexed_set tree<ll,null_type,less<ll>,rb_tree_tag,tree_order_statistics_node_update>

mt19937 rng(chrono::system_clock::now().time_since_epoch().count());

struct treap{
	ll priority; //higher priority means higher on the heap
	ll val;
	int cnt=1;

	treap *l=nullptr,*r=nullptr;

	treap(ll val){
		this->val=val;
		priority=rng();
	}
}*even=nullptr,*odd=nullptr;

int count(treap *item){
	if (item==nullptr) return 0;
	return item->cnt;
}

void upd(treap *item){
	if (item==nullptr) return;
	item->cnt=1+count(item->l)+count(item->r);
}
	
void split(treap *item,treap *&lp, treap *&rp,int key,int add=0){ 
	//split node into 2 trees rooted at lp and rp
	if (item==nullptr){
		lp=rp=nullptr;
		return;
	}
	
	int curr_key=add+(item->l==nullptr?0:item->l->cnt);
	if (curr_key>=key){ //split at left child
		rp=item;
		split(item->l,lp,item->l,key,add);
	}
	else{ //split at right 
		lp=item;
		split(item->r,item->r,rp,key,curr_key+1);
	}
	upd(item);
}

void merge(treap *&item,treap *lp, treap *rp){
	if (lp==nullptr || rp==nullptr){
		if (lp==nullptr) item=rp;
		else item=lp;
	}
	else if (lp->priority>rp->priority){
		item=lp;
		merge(lp->r,lp->r,rp);
	}
	else{
		item=rp;
		merge(rp->l,lp,rp->l);
	}
	
	upd(item);
}
	
ll get(treap *item,int key,int add=0){
	int curr_key=add+count(item->l);
	if (key==curr_key) return item->val;
	else if (key<curr_key) return get(item->l,key,add);
	else return get(item->r,key,curr_key+1);
}

ll n,c,m,k;
ii arr[100005];
bool cake[100005];

void move(int i,int j){
	if (j<i) return; //bruh

	treap *e1,*e2,*e3;
	treap *o1,*o2,*o3;
	
	split(even,e2,e3,j/2+1);
	split(e2,e1,e2,(i+1)/2);
	split(odd,o2,o3,(j-1)/2+1);
	split(o2,o1,o2,i/2);
	
	swap(e2,o2);
	
	merge(even,e1,e2);
	merge(even,even,e3);
	merge(odd,o1,o2);
	merge(odd,odd,o3);
}

vector<int> get_perm(){
	vector<int> res;

	rep(x,0,n){
		if (x%2==0){
			res.push_back(get(even,x/2));
		}
		else{
			res.push_back(get(odd,x/2));
		}
	}
	
	return res;
}

vector<int> combine(vector<int> i,vector<int> j){
	vector<int> res;
	
	rep(x,0,n){
		res.push_back(i[j[x]]);
	}
	
	return res;
}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	
	cin>>n>>c>>m>>k;
	
	int t1;
	rep(x,0,c){
		cin>>t1;
		t1--;
		cake[t1]=true;
	}
	rep(x,0,m){
		cin>>arr[x].fi>>arr[x].se;
		arr[x].fi--,arr[x].se--;
	}
	
	rep(x,0,n){
		if (x%2==0){
			merge(even,even,new treap(x));
		}
		else{
			merge(odd,odd,new treap(x));
		}
	}
	
	ll full=k/m,part=k%m;
	
	vector<int> curr;
	
	rep(x,0,m){
		if (x==part) curr=get_perm();
		
		if (arr[x].fi<arr[x].se){
			move(arr[x].fi,arr[x].se);
		}
		else{
			if (arr[x].se%2==0){ //we need to move begin and end
				if (n%2==1){
					treap *t1,*t2;
					split(even,even,t2,even->cnt-1);
					split(even,t1,even,1);
					merge(even,t2,even);
					merge(even,even,t1);
				}
				else{
					treap *t1,*t2;
					split(odd,odd,t2,odd->cnt-1);
					split(even,t1,even,1);
					merge(even,t2,even);
					merge(odd,odd,t1);
				}
				
				move(1,arr[x].se);
				move(arr[x].fi,n-2);
			}
			else{
				move(0,arr[x].se);
				move(arr[x].fi,n-1);
			}
		}
	}
	
	vector<int> base=get_perm();
	
	rep(x,0,60){
		if (full&(1LL<<x)) curr=combine(base,curr);
		base=combine(base,base);
	}
	
	//for (auto &it:curr) cout<<it<<" ";
	
	rep(x,0,n){
		if (cake[curr[x]]) cout<<x+1<<" ";
	}
	
}