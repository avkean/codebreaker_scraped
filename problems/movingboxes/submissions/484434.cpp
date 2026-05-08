#include <bits/stdc++.h>
using namespace std;
	
#define int long long 
#define ld long double
#define show(x,y) cout << y << " " << #x << endl;
#define show2(x,y,i,j) cout << y << " " << #x << "  " << j << " " << #i << endl;
#define show3(x,y,i,j,p,q) cout << y << " " << #x << "  " << j << " " << #i << "  " << q << " " << #p << endl;
#define show4(x,y) for(auto it:y) cout << it << " "; cout << #x << endl;
typedef pair<int,int>pii;
typedef array<int,3>pi2;

const int mod=1e9+7;

int add(int a, int b){
	a%=mod;
	b%=mod;
	return (a+b+mod)%mod;
}

int mul(int a, int b){
	a%=mod;
	b%=mod;
	return (a*b)%mod;
}

int sub(int a, int b){
	a%=mod;
	b%=mod;
	int hold=(a-b)%mod;
	hold=(hold+mod)%mod;
	return hold;
}

inline pi2 combine(pi2 a, pi2 b){
	return {a[0]+b[0],add(a[1],b[1]),add(a[2],b[2])};
}

struct node{
	int s,e,m;
	node *l,*r;
	pi2 v;
	
	node(int ss, int ee):s(ss),e(ee),m((s+e)>>1){
		v={0,0,0};
		if(s!=e){
			l=new node(s,m);
			r=new node(m+1,e);
		}
	}
	
	void upd(int x, pi2 y){
		if(s==e){
			v=y;
			return;
		}
		if(x<=m) l->upd(x,y);
		else r->upd(x,y);
		v=combine(l->v,r->v);
	}
	
	pi2 query(int x, int y){
		if(x>y) return {0,0};
		if(x<=s&&y>=e){
			return v;
		}
		if(y<=m) return l->query(x,y);
		if(x>m) return r->query(x,y);
		return combine(l->query(x,m),r->query(m+1,y));
	}
};

void solve(){	
	int n,q;
	cin >> n >> q;
	
	int pos[n+5];
	int arr[n+5];
	for(int x=1;x<=n;x++){
		cin >> pos[x];
	}
	
	node st(0,n+5);
	for(int x=1;x<=n;x++){
		cin >> arr[x];
		int hold=mul(arr[x],pos[x]);
		int hold2=sub(hold,mul(x,arr[x]));
		hold=add(hold,mul(x,arr[x]));
		st.upd(x,{arr[x],hold,hold2});
	}
	
	int temp,temp2,temp3;
	
	for(int x=0;x<q;x++){
		cin >> temp >> temp2 >> temp3;
		if(temp==1){
			//update
			arr[temp2]=temp3;
			int hold=mul(arr[temp2],pos[temp2]);
			int hold2=sub(hold,mul(temp2,arr[temp2]));
			hold=add(hold,mul(temp2,arr[temp2]));
			st.upd(temp2,{arr[temp2],hold,hold2});
		}
		else{
			//query
			int l=temp2;
			int r=temp3;
			int best=r;
			int need=(st.query(temp2,temp3)[0]+1)/2;
			int mid;
			
			while(l<=r){
				mid=(l+r)/2;
				int hold=st.query(temp2,mid)[0];
				if(hold>=need){
					best=mid;
					r=mid-1;
				}
				else l=mid+1;
			}
			
			pi2 a=st.query(temp2,best);
			
			int lft=sub(sub(mul(a[0],pos[best]),mul(best,a[0])),a[2]);
			
			pi2 b=st.query(best+1,temp3);
			
			int rgt=add(sub(b[2],mul(b[0],pos[best])),mul(best,b[0]));
			
			lft=add(lft,rgt);
			cout << lft << "\n";
		}
	}
}
 
int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t=1;
	//cin >> t;
	//freopen("in.txt","w",stdout);
	while(t--){
		solve();
	}
}
