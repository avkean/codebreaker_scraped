#include <bits/stdc++.h>
using namespace std;
 
#define int long long 
#define ld long double
#define show(x,y) cout << y << " " << #x << endl;
#define show2(x,y,i,j) cout << y << " " << #x << "  " << j << " " << #i << endl;
#define show3(x,y,i,j,p,q) cout << y << " " << #x << "  " << j << " " << #i << "  " << q << " " << #p << endl;
#define show4(x,y) for(auto it:y) cout << it << " "; cout << #x << endl;
typedef pair<long long,long long>pii;
typedef array<int,5>pi2;
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());

inline int combine(int a, int b){
	return min(a,b);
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
		if(x<=s&&y>=e){
			return v;
		}
		if(y<=m) return l->query(x,y);
		if(x>m) return r->query(x,y);
		return combine(l->query(x,m),r->query(m+1,y));
	}
};

int arr[100005];
node st(0,100005);
int delta[100005];
set<int>bad;
bool have[100005];
int n;

inline void f(int index){
	if(index<0) return;
	if(index>n) return;
	int cnt=0;
	int check=0;
	if(index>1){
		cnt+=max(0LL,-delta[index]);
		if(delta[index]<0){
			check++;
		}
	}
	if(index<n){
		cnt+=max(0LL,delta[index+1]);
		if(delta[index+1]>0){
			check++;
		}
	}
	if(check==2){
		//bad
		if(!have[index]){
			bad.insert(index);
			st.upd(index,1e12);
		}
		have[index]=1;
	}
	else{
		if(have[index]){
			bad.erase(index);
			have[index]=0;
		}
		st.upd(index,cnt);
	}
}

void solve(){
	cin >> n;
	int arr[n+5];
	int counter=0;
	arr[0]=0;
	memset(delta,0,sizeof(delta));
	for(int x=1;x<=n;x++){
		cin >> arr[x];
		if(x>1){
			counter+=abs(arr[x]-arr[x-1]);
		}
		delta[x]=arr[x]-arr[x-1];
	}
	
	for(int x=1;x<=n;x++){
		f(x);
	}
	//show(counter,counter);

	int q;
	cin >> q;
	int op,l,r,val;
	for(int x=0;x<q;x++){
		cin >> op >> l >> r >> val;
		if(op==1){
			//query
			//show(counter,counter);
			int hold=st.query(l,r);
			if(hold==0){
				//upper bound
				cout << counter+2*val << "\n";
				continue;
			}
			
			auto it=bad.lower_bound(l);
			int best=0;
			if(it!=bad.end()&&*it<=r){
				int hold2=*it;
				int cost=0;
				if(hold2>1){
					cost+=min(val,max(0LL,-delta[hold2]));
				}
				if(hold2<n){
					cost+=min(val,max(0LL,delta[hold2+1]));
				}
				best=max(best,counter+2*val-cost*2);
				if(hold<1e12)best=max(best,counter+2*val-2*min(hold,val));
			}
			else{
				best=counter+2*val-min(hold,val)*2;
			}
			cout << best << "\n";
		}
		else{
			//update
			if(l!=1)counter-=abs(delta[l]);
			delta[l]+=val;
			if(l!=1)counter+=abs(delta[l]);
			if(r!=n){
				counter-=abs(delta[r+1]);
				delta[r+1]-=val;
				counter+=abs(delta[r+1]);
			}
			f(l-1);
			f(l);
			f(r);
			f(r+1);
		}
		//for(int y=1;y<=n;y++){
			//cout << arr[y] << " ";
		//}
		//cout << " arr\n";
		//for(int y=1;y<=n;y++){
			//cout << st.query(y,y) << " ";
		//}
		//cout << " st\n";
		//cout << counter << " counter" << endl;
	}
	
	
}
 
int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t=1;
	//freopen("in.txt","r",stdin);
	//cin >> t;
	while(t--){
		solve();
	}
}
