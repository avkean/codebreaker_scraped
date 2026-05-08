#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define ii pair<int,int>
#define fi first
#define se second
#define endl '\n'
#define debug(x) cout << #x << ": " << x << endl

#define pub push_back
#define pob pop_back
#define puf push_front
#define pof pop_front
#define lb lower_bound
#define ub upper_bound

#define rep(x,start,end) for(int x=(start)-((start)>(end));x!=(end)-((start)>(end));((start)<(end)?x++:x--))
#define all(x) (x).begin(),(x).end()
#define sz(x) (int)(x).size()

mt19937 rng(chrono::system_clock::now().time_since_epoch().count());

const int MOD=1000000007;

int id[12000];
int val[1005];

int get_id(int a,int b,int c,int mask){
	return a+b*9+c*9*9+mask*9*9*9;
}

#define i4 tuple<int,int,int,int>

i4 unpack(int i){
	return {i%9,i/9%9,i/81%9,i/729};
}

string s;
int memo[2][1005];

signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin.exceptions(ios::badbit | ios::failbit);
	
	memset(id,-1,sizeof(id));
	int IDX=0;
	
	rep(a,0,9) rep(b,0,9) rep(c,0,9) rep(mask,0,16){
		set<int> s={a,b,c};
		
		int l=1e9,r=-1e9,u=1e9,d=-1e9;
		for (auto it:s){
			l=min(l,it%3);
			r=max(r,it%3);
			u=min(u,it/3);
			d=max(d,it/3);
		}
		
		int A=get_id(a,b,c,mask),B;
		
		if ((mask&8)==mask) B=get_id(0,0,0,mask&8);
		else if (b==c || abs(b/3-c/3)>1 || abs(b%3-c%3)>1 || (mask&12)==mask) B=get_id(0,0,c,mask&12);
		else if (sz(s)!=3 || r-l>1 || d-u>1 || (mask&14)==mask) B=get_id(0,b,c,mask&14);
		else B=A;
		
		if (get<3>(unpack(B))==0) B=0;
		
		if (id[B]==-1){
			val[IDX]=B;
			id[B]=IDX++;
		}
		id[A]=id[B];
	}
	
	int TC;
	cin>>TC;
	while (TC--){
		memset(memo,0,sizeof(memo));
		string s;
		cin>>s;
		
		int A=0,B=1;
		memo[A][id[get_id(0,0,0,8)]]=1;
		
		rep(x,0,sz(s)){
			int one=0,two=0,four=0;
			one=1<<(s[x]-'1');

			if (x){
				int a=s[x]-'1',b=s[x-1]-'1';
				if (abs(a/3-b/3)+abs(a%3-b%3)==1) two=(1<<a)|(1<<b);
				else two=1<<9;
			}
			if (x>=3){
				set<int> S={s[x]-'1',s[x-1]-'1',s[x-2]-'1',s[x-3]-'1'};
				int l=1e9,r=-1e9,u=1e9,d=-1e9;
				for (auto it:S){
					l=min(l,it%3);
					r=max(r,it%3);
					u=min(u,it/3);
					d=max(d,it/3);
				}
				
				if (sz(S)==4 && r-l==1 && d-u==1) for (auto it:S) four|=1<<it;
				else four=1<<9;
			}
			
			memset(memo[B],0,sizeof(memo[B]));
			vector<int> trans;
			rep(y,x-3,x+4) if (0<=y && y<sz(s)) trans.pub(s[y]-'1');
			sort(all(trans));
			trans.erase(unique(all(trans)),trans.end());
			
			rep(x,0,IDX) if (memo[A][x]){
				int a,b,c,mask;
				tie(a,b,c,mask)=unpack(val[x]);
				for (auto d:trans){
					int mask2=mask;
					if ((mask&8) && (1<<d)==one) mask2|=16;
					else if ((mask&4) && ((1<<c)|(1<<d))==two) mask2|=16;
					else if ((mask&1) && ((1<<a)|(1<<b)|(1<<c)|(1<<d))==four) mask2|=16;
					mask2>>=1;
					int id2=id[get_id(b,c,d,mask2)];
					memo[B][id2]=(memo[B][id2]+memo[A][x])%MOD;
				}
			}
			
			swap(A,B);
		}
		
		int ans=0;
		rep(x,0,IDX) if (memo[A][x]){
			int a,b,c,mask;
			tie(a,b,c,mask)=unpack(val[x]);
			if (mask&8) ans=(ans+memo[A][x])%MOD;
		}
		cout<<ans<<endl;
	}
}
