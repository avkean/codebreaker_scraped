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

vector<int> odd;
vector<int> even;
vector<int> even2;

int G[40][40];

bool cano[600000];
bool cane[600000];

int masko[600000];
int maske[600000]; //masko must be subset of this to work

int num[1030];
int count(int val,int fval){
	int valo=0,vale=0;
	int fvalo=0,fvale=0;
	
	rep(bit,0,38){
		if (val&(1LL<<bit)){
			if (bit%2==0) valo|=1<<(bit/2);
			else vale|=1<<(bit/2);
		}
		if (fval&(1LL<<bit)){
			if (bit%2==0) fvalo|=1<<(bit/2);
			else fvale|=1<<(bit/2);
		}
	}
	
	memset(num,0,sizeof(num));
	for (int mask=fvale;;mask=(mask-1)&fvale){
		if (cane[mask|vale]) num[maske[mask|vale]]++;
		if (mask==0) break;
	}
	
	rep(bit,0,10) rep(x,0,1<<10) if (x&(1<<bit)){
		num[x]+=num[x^(1<<bit)];
	}
	
	int ans=0;
	for (int mask=fvalo;;mask=(mask-1)&fvalo){
		if (cano[mask|valo]) ans+=num[masko[mask|valo]];
		if (mask==0) break;
	}
	return ans;
}

signed main(){
	cin.tie(0);
	cout.tie(0);
	cin.sync_with_stdio(false);
	
	rep(x,0,40) rep(y,0,40) G[x][y]=__gcd(x,y);
	
	rep(x,1,39){
		if (x%2==1) odd.pub(x);
		else{
			even.pub(x);
			even2.pub(x);
			while (even2.back()%2==0) even2.back()>>=1;
		}
	}
	
	cano[0]=cane[0]=true;
	rep(x,1,1<<19){
		int bit;
		rep(y,0,19) if (x&(1<<y)) bit=y;
		
		cano[x]=cano[x^(1<<bit)];
		cane[x]=cane[x^(1<<bit)];
		rep(y,0,19) if (x&(1<<y)){
			int g=G[odd[y]][odd[bit]];
			if ((x&(1<<(g/2)))==0) cano[x]=false;
			g=G[even[y]][even[bit]];
			if ((x&(1<<(g/2-1)))==0) cane[x]=false;
		}
	}
	
	rep(x,0,1<<19){
		rep(y,0,19) if (x&(1<<y)){
			int yy=even[y];
			maske[x]|=1<<(even2[y]/2);
		}
		
		rep(z,0,10) rep(y,0,19) if (x&(1<<y)){
			int g=G[odd[y]][odd[z]];
			if ((x&(1<<(g/2)))==0) masko[x]|=1<<z;
		}
		masko[x]^=((1<<10)-1);
	}
	
	int TC;
	cin>>TC;
	while (TC--){
		int n;
		cin>>n;
		
		int ans=0,mask=(1LL<<39)-1;
		rep(bit,39,0){
			mask^=1LL<<bit;
			
			int temp=count(ans,mask);
			if (temp<=n){
				ans|=1LL<<bit;
				n-=temp;
			}
		}
		
		vector<int> v;
		rep(bit,0,38) if (ans&(1LL<<bit)) v.pub(bit+1);
		
		cout<<sz(v)<<" ";
		for (auto it:v) cout<<it<<" "; cout<<endl;
	}
}
