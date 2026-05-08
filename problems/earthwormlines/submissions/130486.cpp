#include <bits/stdc++.h>
using namespace std;

#define ll long long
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

const int L=50;
const int TRIE_SIZE=21000000;
const int MOD=998244353;

int IDX=0;
int num[TRIE_SIZE];
int nxt[TRIE_SIZE][6];

int get(){
	int u=IDX++;
	memset(nxt[u],-1,sizeof(nxt[u]));
	return u;
}

void add(string s,int k,int delta,int u=0){
	reverse(all(s));
	
	while (!s.empty()){
		if (nxt[u][s.back()-'1']==-1){
			nxt[u][s.back()-'1']=get();
		}
		u=nxt[u][s.back()-'1'];
		if (k<=0) num[u]+=delta;
		k--;
		s.pob();
	}
}

int count(string s,int u=0){
	reverse(all(s));
	
	while (!s.empty()){
		if (nxt[u][s.back()-'1']==-1) return 0;
		u=nxt[u][s.back()-'1'];
		s.pob();
	}
	return num[u];
}

int n,q;
string arr[200005];

//front link and back link
int fl[200005];
int bl[200005];

signed main(){
	cin.tie(0);
	cout.tie(0);
	cin.sync_with_stdio(false);
	
	cin>>n>>q;
	rep(x,1,n+1) cin>>arr[x];
	
	get(); //initialize main trie
	
	rep(x,1,n+1) add(arr[x],0,1);
	
	rep(x,1,n+1) fl[x]=bl[x]=-1;
	
	int a,b;
	string s;
	while (q--){
		cin>>a;
		
		if (a==1){
			cin>>a>>b;
			
			fl[a]=b;
			bl[b]=a;
			
			string sf,sb;
			int temp=b;
			rep(x,0,L){
				sb+=arr[temp];
				temp=fl[temp];
				if (temp==-1) break;
			}
			temp=a;
			rep(x,0,L){
				sf+=arr[temp];
				temp=bl[temp];
				if (temp==-1) break;
			}
			
			reverse(all(sf));
			
			rep(x,0,sz(sf)){
				int len=min(sz(sb),L-(sz(sf)-x));
				string t=sf.substr(x,sz(sf)-x)+sb.substr(0,len);
				add(t,sz(sf)-x,1);
			}
		}
		else if (a==2){
			cin>>a;
			b=fl[a];
			
			bl[b]=-1;
			fl[a]=-1;
			
			string sf,sb;
			int temp=b;
			rep(x,0,L){
				sb+=arr[temp];
				temp=fl[temp];
				if (temp==-1) break;
			}
			temp=a;
			rep(x,0,L){
				sf+=arr[temp];
				temp=bl[temp];
				if (temp==-1) break;
			}
			
			reverse(all(sf));
			
			rep(x,0,sz(sf)){
				int len=min(sz(sb),L-(sz(sf)-x));
				string t=sf.substr(x,sz(sf)-x)+sb.substr(0,len);
				add(t,sz(sf)-x,-1);
			}
		}
		else{
			cin>>s>>a;
			
			long long ans=1;
			rep(x,0,sz(s)-a+1){
				ans=ans*count(s.substr(x,a))%MOD;
			}
			
			cout<<ans<<endl;
		}
	}
}
