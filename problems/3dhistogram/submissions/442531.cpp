#include <bits/stdc++.h>
using namespace std;
#define int long long 
#ifdef LOCAL
void debug_out() {cerr<<endl;}
template <typename Head, typename... Tail>
void debug_out(Head _H, Tail... _T) {cerr<<" "<<to_string(_H);debug_out(_T...);}
#define debug(...) cerr<<"["<<#__VA_ARGS__<<"]:",debug_out(__VA_ARGS__)
#else
#define debug(...)
#endif
const int MAXN = 200005;
const int inf=1000000500ll;
const long long oo =1000000000000000500ll;
const int MOD = (int)1e9+7;
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
typedef pair<int,int> pi; 
int A[MAXN];
int B[MAXN];
int n;
int ans;
int AR[MAXN], AL[MAXN], BR[MAXN], BL[MAXN];
#define ll long long 
struct ConvexHull {
    deque<pi> dq;
    int f(pi line, ll x) {
        return line.first*x + line.second;
    }
    int query(ll x) {
        while(dq.size()>1) {
            if(f(dq[0],x)<f(dq[1],x)) {
                dq.pop_front();
            } else {
                break;
            }
        }
        return f(dq[0],x);
    }
    double intersect(ll m1, ll c1, ll m2, ll c2) {
        return (long double) (c2-c1)/(m1-m2);
    }
    double intersect(pi a, pi b) {
        return intersect(a.first,a.second,b.first,b.second);
    }
    void insert(ll m, ll c) {
        pi line = {m,c};
        while(dq.size() > 1) {
            int s = dq.size();
            if(dq[s-1].first == line.first && dq[s-1].second>line.second){
            	return;
            }
            if(intersect(dq[s-1],line) <= intersect(dq[s-2],line)) {
                dq.pop_back();
            } else {
                break;
            }
        }
        //if(dq.size()&&dq.back().first == line.first && dq.back().second<=line.second)dq.pop_back();
        dq.push_back(line);
    }
};
struct node {
	ConvexHull ch[MAXN*4];
	void clear(int node, int s, int e){
		ch[node].dq.clear();
		if(s!=e){
			int m=(s+e)/2;
			clear(node<<1,s,m);
			clear(node<<1|1,m+1,e);
		}
	}

	void update(int node, int s, int e, int x, pi nval){
		ch[node].insert(nval.first,nval.second);
		if(s==e){
			return;
		}
		int m=(s+e)/2;
		if(x<=m)update(node<<1,s,m,x,nval);
		else update(node<<1|1,m+1,e,x,nval);
	}
	int query(int node, int s, int e, int x, int y, int qval){
		if(s==x&&e==y){
			debug(s,x,e,y,ch[node].dq[0].first,ch[node].dq[0].second,ch[node].dq[1].first,ch[node].dq[1].second);
			return ch[node].query(qval);
		}
		int m=(s+e)/2;
		if(y<=m)return query(node<<1,s,m,x,y,qval);
		else if(x>m)return query(node<<1|1,m+1,e,x,y,qval);
		else return max(query(node<<1,s,m,x,m,qval),query(node<<1|1,m+1,e,m+1,y,qval));
	}
}seg;


void dnc(int L, int R){
	if(L>R)return;
	if(L == R){
		ans=max(ans, A[L]*B[L]);
		return;
	}
	int m=(L+R)/2;
	AR[m+1]=A[m+1];
	BR[m+1]=B[m+1];
	for(int i=m+2;i<=R;i++){
		AR[i]=min(AR[i-1],A[i]);
		BR[i]=min(BR[i-1],B[i]);
	}
	AL[m]=A[m];
	BL[m]=B[m];
	for(int i=m-1;i>=L;i--){
		AL[i]=min(AL[i+1],A[i]);
		BL[i]=min(BL[i+1],B[i]);
	}
	int res=0;
	//amin, bmin on the left side
	int aidx=m+1,bidx=m+1;
	for(int i=m;i>=L;i--){
		while(aidx<=R && AR[aidx] >= AL[i]){
			++aidx;
		}
		while(bidx<=R && BR[bidx] >= BL[i]){
			++bidx;
		}
		int id=min(aidx,bidx)-1;
		res=max(res,AL[i]*BL[i]*(id-i+1));
	}
	// amin, bmin both on the right side
	
	aidx=m;bidx=m;
	for(int i=m+1;i<=R;i++){
		while(aidx>=L && AL[aidx] >= AR[i]){
			--aidx;
		}
		while(bidx>=L && BL[bidx] >= BR[i]){
			--bidx;
		}
		int id=max(aidx,bidx)+1;
		res=max(res,AR[i]*BR[i]*(i-id+1));
	}
	// amin is on the left, bmin is on the right
	aidx=m;bidx=m;

	int S=R-L;
	seg.clear(1,0,S);
	for(int i=L;i<=m;i++){
		seg.update(1,0,S,i-L,make_pair(AL[i],-i*AL[i]));
	}
	for(int i=m+1;i<=R;i++){
		//AL[aidx]<=AR[i]; BL[bidx]>=BR[i];
		while(bidx>=L && BL[bidx] >= BR[i]){
			--bidx;
		}
		while(aidx>=L && AL[aidx] >= AR[i]){
			--aidx;
		}
		if(bidx+1<=aidx){
			res=max(res,BR[i] * seg.query(1,0,S,bidx+1-L,aidx-L,i+1));
		}
	}


	aidx=m;bidx=m;
	seg.clear(1,0,S);

	for(int i=L;i<=m;i++){
		debug(i,BL[i],-i*BL[i]);
		seg.update(1,0,S,i-L,make_pair(BL[i],-i*BL[i]));
	}
	debug(L,R);
	//amin is on the right, bmin is on the left
	for(int i=m+1;i<=R;i++){
		//AL[aidx]<=AR[i]; BL[bidx]>=BR[i];
		while(bidx>=L && BL[bidx] >= BR[i]){
			--bidx;
		}
		while(aidx>=L && AL[aidx] >= AR[i]){
			--aidx;
		}
		debug(i,aidx,bidx,AR[i]);
		if(aidx+1<=bidx){
			res=max(res,AR[i] * seg.query(1,0,S,aidx+1-L,bidx-L,i+1));
		}
	}
	seg.clear(1,0,S);
	
	ans=max(ans,res);
	if(L!=R){
		dnc(L,m);
		dnc(m+1,R);
	}
}

int32_t main() 
{
	ios_base::sync_with_stdio(0); cin.tie(0);
	cin>>n;
	for(int i=1;i<=n;i++)cin>>A[i]>>B[i];
	dnc(1,n);
	cout<<ans;
}