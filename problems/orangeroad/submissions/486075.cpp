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

inline int combine(int a, int b){
	return max(a,b);
}

struct node{
	int s,e,m;
	node *l,*r;
	int v;
	
	node(int ss, int ee):s(ss),e(ee),m((s+e)>>1),v(0){
		if(s!=e){
			l=new node(s,m);
			r=new node(m+1,e);
		}
	}
	
	void upd(int x, int y){
		if(s==e){
			v=y;
			return;
		}
		if(x<=m) l->upd(x,y);
		else r->upd(x,y);
		v=combine(l->v,r->v);
	}
	
	int query(int x, int y){
		if(x>y) return 0;
		if(x<=s&&y>=e){
			return v;
		}
		if(y<=m) return l->query(x,y);
		if(x>m) return r->query(x,y);
		return combine(l->query(x,m),r->query(m+1,y));
	}
};

int last[500005];

void solve(){	
	int n,m;
	cin >> n >> m;
	int arr[n];
	for(int x=0;x<n;x++){
		cin >> arr[x];
	}
	
	memset(last,0,sizeof(last));
	int prev[n];
	int cur=0;
	node st(0,n+5);
	for(int x=0;x<n;x++){
		cur=max(cur,last[arr[x]]);
		last[arr[x]]=x+1;
		prev[x]=cur;
		st.upd(x,x-cur+1);
		//show2(x,x,len,x-cur+1);
	}
	
	//show4(prev,prev);
	
	int q;
	cin >> q;
	int temp,temp2;
	for(int x=0;x<q;x++){
		cin >> temp >> temp2;
		temp--;
		temp2--;	
		int l=temp;
		int r=temp2;
		int mid;
		int best=l;
		while(l<=r){
			mid=(l+r)/2;
			if(prev[mid]<temp){
				best=mid;
				l=mid+1;
			}
			else r=mid-1;
		}
		//show(best,best);
		int ans=min(best,temp2)-max(temp,prev[best])+1;
		ans=max(ans,st.query(best+1,temp2));
		cout << ans << "\n";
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
