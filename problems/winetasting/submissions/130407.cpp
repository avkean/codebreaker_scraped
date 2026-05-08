#include <bits/stdc++.h>
using namespace std;

#define int long long
#define ii pair<int,int>
#define fi first
#define se second
#define endl '\n'

#define puf push_front
#define pof pop_front
#define pub push_back
#define pob pop_back
#define lb lower_bound
#define ub upper_bound

#define rep(x,s,e) for (int x=(s)-((s)>(e));x!=(e)-((s)>(e));((s)<(e))?x++:x--)
#define all(x) (x).begin(),(x).end()
#define sz(x) (int) (x).size()

mt19937 rng(chrono::system_clock::now().time_since_epoch().count());

const int INF=5e18;

const int MOD=998244353;
const int P=177013;
const int invP=946942873;

int pp[300005];
int ip[300005];
int base[30];

int n;
string s;
int arr[300005];
int pref[300005];

int get_hash(int l,int r){
	return (pref[r+1]-pref[l]+MOD)*ip[l]%MOD;
}

int lcp(int i,int j){
	int lo=-1,hi=n-max(i,j)+1,mi;
	while (hi-lo>1){
		mi=hi+lo>>1;
		if (get_hash(i,i+mi)==get_hash(j,j+mi)) lo=mi;
		else hi=mi;
	}
	return hi;
}

struct dat{
	int ss=1;
	vector<int> val;
	int mx=-INF;
};

dat merge(dat i,dat j){
	int ss=i.ss+j.ss;
	int mx=max(i.mx,j.mx);
	
	for (auto it:i.val) for (auto it2:j.val){
		mx=max(mx,it*it2);
	}
	
	int nmn=INF,nmx=-INF,pmn=INF,pmx=-INF;
	for (auto it:i.val){
		if (it<0){
			nmn=min(nmn,it);
			nmx=max(nmx,it);
		}
		else{
			pmn=min(pmn,it);
			pmx=max(pmx,it);
		}
	}
	for (auto it:j.val){
		if (it<0){
			nmn=min(nmn,it);
			nmx=max(nmx,it);
		}
		else{
			pmn=min(pmn,it);
			pmx=max(pmx,it);
		}
	}
	
	vector<int> v;
	if (nmn!=INF) v.pub(nmn),v.pub(nmx);
	if (pmn!=INF) v.pub(pmn),v.pub(pmx);
	
	return {ss,v,mx};
}

int p[300005];
dat val[300005];

int par(int i){
	if (p[i]==i) return p[i];
	else return p[i]=par(p[i]);
}

ii ans[300005];

//suffix array things
int ra[300005];
int temp[300005];

int cnt[300005];

signed main(){
	cin.tie(0);
	cout.tie(0);
	cin.sync_with_stdio(false);
	
	rep(x,0,30) base[x]=rng()%MOD;
	pp[0]=ip[0]=1;
	rep(x,1,300005){
		pp[x]=pp[x-1]*P%MOD;
		ip[x]=ip[x-1]*invP%MOD;
	}
	
	cin>>n;
	cin>>s;
	s+='a'+26;
	rep(x,0,n) cin>>arr[x];
	rep(x,0,n+1) pref[x+1]=(pref[x]+pp[x]*base[s[x]-'a'])%MOD;
	
	rep(x,0,n+1) ra[x]=s[x];
	
	rep(bit,0,19){
		vector<int> idx(n+1),idx2(n+1);
		
		memset(cnt,0,sizeof(cnt));
		rep(x,0,n+1){
			int val=0;
			if (x+(1<<bit)<=n) val=x+(1<<bit);
			cnt[ra[val]]++;
		}
		rep(x,1,300005) cnt[x]+=cnt[x-1];
		rep(x,n+1,0){
			int val=0;
			if (x+(1<<bit)<=n) val=x+(1<<bit);
			idx2[--cnt[ra[val]]]=x;
		}
		
		memset(cnt,0,sizeof(cnt));
		rep(x,0,n+1) cnt[ra[idx2[x]]]++;
		rep(x,1,300005) cnt[x]+=cnt[x-1];
		rep(x,n+1,0) idx[--cnt[ra[idx2[x]]]]=idx2[x];
		
		int IDX=0;
		temp[idx[0]]=IDX;
		rep(x,1,n+1){
			int a=idx[x-1],b=idx[x];
			if (ra[a]!=ra[b] || ra[a+(1<<bit)]!=ra[b+(1<<bit)]) IDX++;
			temp[idx[x]]=IDX; 
		}
		swap(temp,ra);
	}
	
	vector<int> idx(n,0);
	rep(x,0,n) idx[ra[x]]=x;
	
	vector<ii> proc;
	rep(x,0,sz(idx)-1) proc.pub({lcp(idx[x],idx[x+1]),x});
	sort(all(proc));
	
	rep(x,0,n) p[x]=x;
	rep(x,0,n) val[x].val={arr[x]};
	
	int cnt=0,mx=-INF;
	rep(x,n,0){
		while (!proc.empty() && proc.back().fi==x){
			int u=proc.back().se; proc.pob();
			
			int a=par(idx[u]),b=par(idx[u+1]);
			//cout<<"debug: "<<a<<" "<<b<<endl;
			cnt+=val[a].ss*val[b].ss;
			p[a]=b;
			val[b]=merge(val[a],val[b]);
			mx=max(mx,val[b].mx);
		}
		
		if (cnt) ans[x]={cnt,mx};
	}
	
	rep(x,0,n) cout<<ans[x].fi<<" "<<ans[x].se<<endl;
}
