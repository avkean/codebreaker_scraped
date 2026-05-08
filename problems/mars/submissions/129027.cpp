#include "mars.h"

#include <bits/stdc++.h>
using namespace std;

#define int long long
#define ii pair<int,int>
#define fi first
#define se second

#define puf push_front
#define pof pop_front
#define pub push_back
#define pob pop_back
#define lb lower_bound
#define ub upper_bound

#define rep(x,s,e) for (int x=(s)-((s)>(e));x!=(e)-((s)>(e));((s)<(e))?x++:x--)
#define all(x) (x).begin(),(x).end()
#define sz(x) (int) (x).size()

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

bool bad(int i,int j){
	return i<0 || 10<=i || j<0 || 10<=j;
}

const int dx[]={0,0,1,-1};
const int dy[]={1,-1,0,0};

bool has[45][45];
int id[45][45];
vector<ii> al[45][45]; //extra shit
void dfs(int i,int j){
	rep(z,0,4){
		int i2=i+dx[z],j2=j+dy[z];
		if (i2<0 || j2<0) continue;
		if (has[i2][j2] && id[i2][j2]==-1){
			id[i2][j2]=id[i][j];
			dfs(i2,j2);
		}
	}
	for (auto [i2,j2]:al[i][j]){
		if (has[i2][j2] && id[i2][j2]==-1){
			id[i2][j2]=id[i][j];
			dfs(i2,j2);
		}
	}
}

int read(string s,int l,int r){
	int curr=0;
	rep(x,r+1,l){
		curr<<=1;
		if (s[x]=='1') curr++;
	}
	return curr;
}

string write(int i,int len){
	string s(len,'0');
	rep(x,0,min(len,20LL)) if (i&(1<<x)) s[x]='1';
	return s;
}

string process(vector <vector<string>> S, signed i, signed j, signed k, signed m){
	rep(x,0,45) rep(y,0,45){
		has[x][y]=false;
		id[x][y]=-1;
		al[x][y].clear();
	}
	
	int n=2*m+1;
	if (m==1){ //pretty retarded case
		rep(x,0,n) rep(y,0,n) has[x][y]=(S[x][y][0]=='1');
		
		int ans=0;
		rep(x,0,45) rep(y,0,45) if (has[x][y] && id[x][y]==-1){
			id[x][y]=0; //dont care
			dfs(x,y);
			ans++;
		}
		
		return write(ans,100);
	}
	
	ii arr[45][45];
	ii brr[45][45];
	rep(x,0,n) rep(y,0,n) arr[x][y]={min(max(x*m/2,x),x+2*k),min(max(y*m/2,y),y+2*k)};
	rep(x,0,n) rep(y,0,n) brr[x][y]={min(max(x*m/2,x),x+2*(k+1)),min(max(y*m/2,y),y+2*(k+1))};
	
	//our goal
	//( 0,0) ( 0,10) ( 0,20)
	//(10,0) (10,10) (10,20)
	//(20,0) (20,10) (20,20)
	
	vector<ii> imp[4];
	rep(x,0,m+1){
		imp[0].pub({m,x});
		imp[1].pub({m,2*m-x});
		imp[2].pub({m,x});
		imp[3].pub({m,2*m-x});
	}
	rep(x,m,0){
		imp[0].pub({x,m});
		imp[1].pub({x,m});
		imp[2].pub({2*m-x,m});
		imp[3].pub({2*m-x,m});
	}
	
	if (k==m-2){ //second last step
		//there are 4 regions we want to care about here
		
		if (i%2==1 || j%2==1) return string(100,'0');
		
		//rep(x,0,5){
			//rep(y,0,5) cout<<arr[x][y].fi<<"_"<<arr[x][y].se<<" ";
			//cout<<endl;
		//}
		
		int num=i+j/2;
		//cout<<"start: "<<i<<" "<<j<<" "<<num<<endl;
		
		int xl,xr;
		int yl,yr;
		
		if (i==0) xl=0,xr=m;
		else xl=m,xr=2*m;
		if (j==0) yl=0,yr=m;
		else yl=m,yr=2*m;
		
		//cout<<xl<<" "<<xr<<endl;
		//cout<<yl<<" "<<yr<<endl;
		//for (auto [a,b]:imp[num]) cout<<a<<"_"<<b<<" "; cout<<endl;
		
		rep(x,xl,xr+1) rep(y,yl,yr+1){
			rep(a,3,0) rep(b,3,0){
				int nx=x-arr[i+a][j+b].fi;
				int ny=y-arr[i+a][j+b].se;
				
				if (bad(nx,ny)) continue;
				
				has[x][y]=S[a][b][nx*10+ny]=='1';
				
				goto done2;
			}
			
			done2:;
		}
		
		//rep(x,xl,xr+1){
			//rep(y,yl,yr+1) cout<<has[x][y]<<" "; cout<<endl;
		//}
		
		int IDX=0;
		int internal=0;
		for (auto [x,y]:imp[num]) if (has[x][y] && id[x][y]==-1){
			id[x][y]=IDX++;
			dfs(x,y);
		}
		
		rep(x,0,45) rep(y,0,45) if (has[x][y] && id[x][y]==-1){
			id[x][y]=IDX++;
			dfs(x,y);
			internal++;
		}
		
		bool pp=false;
		vector<ii> head;
		string mask(41,'0');
		
		rep(x,0,sz(imp[num])){
			int a,b;
			tie(a,b)=imp[num][x];
			
			if (has[a][b]){
				mask[x]='1';
				if (!pp) head.pub({x,id[a][b]});
				pp=true;
			}
			else{
				pp=false;
			}
		}
		
		//for (auto [a,b]:head) cout<<a<<"_"<<b<<" "; cout<<endl;
		
		string F(21,'0');
		string B(21,'0');
		
		rep(x,0,sz(head)){
			bool ok=true;
			rep(y,0,x) if (head[y].se==head[x].se) ok=false;
			if (ok) F[x]='1';
		}
		rep(x,0,sz(head)){
			bool ok=true;
			rep(y,x+1,sz(head)) if (head[y].se==head[x].se) ok=false;
			if (ok) B[x]='1';
		}
		
		//cout<<mask<<" "<<F<<" "<<B<<endl;
		//cout<<"inside: "<<internal<<endl;
		
		return mask+F+B+write(internal,17);
	}
	else if (k==m-1){
		//finally we solve everything here
		//we only care about the 4 corners
		
		//cout<<"!!!!"<<endl;
		
		//rep(x,0,4){
			//cout<<"imp "<<x<<": "; for (auto it:imp[x]) cout<<it.fi<<"_"<<it.se<<" "; cout<<endl;
		//}
		
		int ans=0;
		
		rep(i,0,2) rep(j,0,2){
			int num=i*2+j;
			
			string mask=S[i*2][j*2].substr(0,41);
			string F=S[i*2][j*2].substr(41,21);
			string B=S[i*2][j*2].substr(62,21);
			int internal=read(S[i*2][j*2],83,99);
			
			ans+=internal;
			
			ii pp={-1,-1};
			
			vector<ii> head;
			rep(x,0,sz(imp[num])){
				int a,b;
				tie(a,b)=imp[num][x];
				
				if (mask[x]=='1'){
					has[a][b]=true;
					if (pp==ii(-1,-1)) head.pub({a,b});
					pp={a,b};
				}
				else{
					pp={-1,-1};
				}
			}
			
			vector<ii> stk;
			rep(x,0,sz(head)){
				int a,b;
				tie(a,b)=head[x];
				
				if (F[x]=='1'){
					stk.pub({a,b});
				}
				else{
					int c,d;
					tie(c,d)=stk.back();
					//cout<<a<<"_"<<b<<" "<<c<<"_"<<d<<endl;
					
					al[a][b].pub({c,d});
					al[c][d].pub({a,b});
				}
				if (B[x]=='1'){
					stk.pob();
				}
			}
		}
		
		//rep(x,0,n){
			//rep(y,0,n) cout<<has[x][y]; cout<<endl;
		//}
		
		rep(x,0,45) rep(y,0,45) if (has[x][y] && id[x][y]==-1){
			id[x][y]=0;
			dfs(x,y);
			ans++;
		}
		
		return write(ans,100);
	}
	else{ //just compress stuff...
		string res(100,'0');
	
		rep(x,0,10) rep(y,0,10){
			rep(a,3,0) rep(b,3,0) {
				int nx=brr[i][j].fi+x-arr[i+a][j+b].fi;
				int ny=brr[i][j].se+y-arr[i+a][j+b].se;
				
				if (bad(nx,ny)) continue;
				
				res[x*10+y]=S[a][b][nx*10+ny];
				
				goto done;
			}
			
			done:;
		}
		
		return res;
	}
	
}
