#include <algorithm>
#include <cmath>
#include <cstring>
#include <iostream>
#include <iomanip>
#include <limits.h>
#include <set>
#include <string>
#include <queue>
#include <stack>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <deque>
#include <map>
#include <chrono>
#include <random>
#include <bitset>
#include <tuple>
#define SZ(x) int(x.size())
#define FR(i,a,b) for(int i=(a);i<(b);++i)
#define FOR(i,n) FR(i,0,n)
#define FAST ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define A first
#define B second
#define mp(a,b) make_pair(a,b)
typedef long long LL;
typedef long double LD;
typedef unsigned long long ULL;
typedef unsigned __int128 U128;
typedef __int128 I128;
typedef std::pair<int,int> PII;
typedef std::pair<LL,LL> PLL;
using namespace std;

//queen,rook can get to any square in <=2 moves
//bishop can get to any square in <=2 moves provided same colour
//QRBNKP
//how does the horsey move

LL calr(LL a, LL b, LL c, LL d){
	if (a==c || b==d) return 1;
	else return 2;
}

LL calb(LL a, LL b, LL c, LL d){
	if (abs(a-c)==abs(b-d)) return 1;
	else if ((abs(a+b))%2==(abs(c+d))%2) return 2;
	else return 1e18;
}

LL calk(LL a, LL b, LL c, LL d){
	return max(abs(a-c), abs(b-d));
}

LL calp(LL a, LL b, LL c, LL d){
	if (a<c && b==d) return c-a;
	else return 1e18;
}

bool chkn(LL a, LL b, LL c, LL d){
	LL x1=abs(a-c), x2=abs(b-d);
	if ((x1==1 && x2==2) || (x1==2 && x2==1)) return true;
	return false;
}

PLL dd[8]={mp(2,1), mp(2,-1), mp(-2,1), mp(-2,-1), mp(1,2), mp(1,-2), mp(-1,2), mp(-1,-2)};
PLL dd2[4]={mp(1,0), mp(-1,0), mp(0,1), mp(0,-1)};
PLL dd3[8]={mp(1,0), mp(-1,0), mp(0,1), mp(0,-1), mp(1,1), mp(1,-1), mp(-1,1), mp(-1,-1)};

LL caln(LL a, LL b, LL c, LL d){
	c=abs(c-a);
	d=abs(d-b);
	if (c<d) swap(c,d);
	if (c==2 && d==2) return 4;
	if (c==1 && d==0) return 3;
	
	if (c<=2*d){
		LL diff=c-d;
		c-=2*diff;
		d-=diff;
		return diff+2*((c+2)/3);
	}
	else{
		c-=2*d;
		if (c%2==1) return d+2*((c+1)/4)+1;
		else return d+2*((c+2)/4);
	}
	return 1;
}

signed main(){
	FAST;
	LL q; cin>>q;
	while(q--){
		string s; cin>>s;
		LL a,b,c,d; cin>>a>>b>>c>>d;
		LL ans=1e18;
		bool bb=false, nn=false, kk=false, pp=false;
		
		FOR(i,SZ(s)){
			if (s[i]=='Q'){
				ans=min(ans, calr(a,b,c,d));
				ans=min(ans, calb(a,b,c,d));
			}
			if (s[i]=='R') ans=min(ans, calr(a,b,c,d));
			if (s[i]=='B'){
				ans=min(ans, calb(a,b,c,d));
				bb=true;
			}
			if (s[i]=='N'){
				if (chkn(a,b,c,d)) ans=1;
				ans=min(ans, caln(a,b,c,d));
				nn=true;
			}
			if (s[i]=='K'){
				ans=min(ans, max(abs(a-c), abs(b-d)));
				kk=true;
			}
			if (s[i]=='P'){
				if (a<c && b==d) ans=min(ans, c-a);
				pp=true;
			}
			
			if (ans==1) break;
		}
		
		if (ans>1 && nn){
			FOR(i,8){
				LL a1=a+dd[i].A, b1=b+dd[i].B;
				if (bb) ans=min(ans, 1+calb(a1,b1,c,d));
				if (kk) ans=min(ans, 1+calk(a1,b1,c,d));
				if (pp) ans=min(ans, 1+calp(a1,b1,c,d));
			}
			
			if (ans==1) break;
		}
		
		if (ans>1 && nn && kk){
			FOR(i,8){
				LL a1=a+dd3[i].A, b1=b+dd3[i].B;
				ans=min(ans, 1+caln(a1,b1,c,d));
			}
		}
		
		if (ans>1 && nn && pp) ans=min(ans, 1+caln(a+1,b,c,d));
		
		if (ans>1 && bb && kk){
			FOR(i,4){
				LL a1=a+dd2[i].A, b1=b+dd2[i].B;
				ans=min(ans, 1+calb(a1,b1,c,d));
			}
		}
		
		if (ans>1 && bb && pp) ans=min(ans,1+calb(a+1,b,c,d));
		
		if (ans==1e18) cout<<-1<<"\n";
		else cout<<ans<<"\n";
	}
	return 0;
}