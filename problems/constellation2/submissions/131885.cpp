#include <bits/stdc++.h>
#define fi first
#define se second
using namespace std;
typedef pair<int,int> ii;
typedef pair<long double, int> di;
const long double PI = 3.141592653589793238;
int n;
ii P[3005];
int c[3005];
int CT[3];
ii operator-(ii &a, ii &b){
	return ii(a.fi-b.fi, a.se-b.se);
}

int ccw(ii a, ii b, ii c){
	return (a.fi - b.fi)*(b.se - c.se) - (a.se - b.se)*(b.fi - c.fi);
}

main(){
	scanf("%d",&n);
	for (int i = 0,x,y; i < n; i++){
		scanf("%d%d%d",&x,&y,&c[i]);
		P[i] = {x,y};
		CT[c[i]]++;
	}
	
	long long ans = 0;
	
	for (int T = 0; T < n; T++){
		vector<di> V(n-1);
		int ct = 0;
		for (int j = 0; j < n; j++){
			if (T == j) continue;
			ii v = P[j]-P[T];
			long double a = atan2(v.se,v.fi);
			V[ct++] = di(a,c[j]);
			///printf("%d %d: %Lf\n",T,j,a);
		}
		sort(V.begin(), V.end());

		int j = 0;
		int sct[3] = {};
		int nxt = V.size();
		for (int i = 0; i < V.size(); i++){
			if (V[i].fi > 0) {
				nxt = i;
				break;
			}
			while (j < V.size() && (V[j].fi - V[i].fi) < PI) {
				///printf("adding point %Lf (%d)\n",V[j].fi,V[j].se);
				sct[V[j].se]++;
				j++;
			}
			///printf("pivot %d, pt %d (%Lf): currently have %d %d %d, %d %d %d\n",T,i,V[i].fi,sct[0],sct[1],sct[2],CT[0],CT[1],CT[2]);
			long long ret = 0;
			int a0 = sct[0];
			int a1 = sct[1];
			int a2 = sct[2];
			int b0 = CT[0] - a0;
			int b1 = CT[1] - a1;
			int b2 = CT[2] - a2;
			if (V[i].se == 0) ret = a1*a2;
			if (V[i].se == 1) ret = a0*a2;
			if (V[i].se == 2) ret = a0*a1;
			if (c[T] == 0) ret *= b1*b2;
			if (c[T] == 1) ret *= b0*b2;
			if (c[T] == 2) ret *= b0*b1;
			///printf("%lld points\n",ret);
			ans += ret;
			///printf("%d %Lf: %d %Lf\n",i,V[i].fi,j,V[j].fi);
			sct[V[i].se]--;
		}
		j = V.size()-1;
		sct[0] = sct[1] = sct[2] = 0;
		for (int i = V.size()-1; i >= 0; i--){
			if (i == nxt-1) {
				break;
			}
			while (j >= 0 && (V[i].fi - V[j].fi) < PI) {
				///printf("adding point %Lf (%d)\n",V[j].fi,V[j].se);
				sct[V[j].se]++;
				j--;
			}
			///printf("pivot %d, pt %d (%Lf): currently have %d %d %d, %d %d %d\n",T,i,V[i].fi,sct[0],sct[1],sct[2],CT[0],CT[1],CT[2]);
			long long ret = 0;
			int a0 = sct[0];
			int a1 = sct[1];
			int a2 = sct[2];
			int b0 = CT[0] - a0;
			int b1 = CT[1] - a1;
			int b2 = CT[2] - a2;
			if (V[i].se == 0) ret = a1*a2;
			if (V[i].se == 1) ret = a0*a2;
			if (V[i].se == 2) ret = a0*a1;
			if (c[T] == 0) ret *= b1*b2;
			if (c[T] == 1) ret *= b0*b2;
			if (c[T] == 2) ret *= b0*b1;
			///printf("%lld points\n",ret);
			ans += ret;
			///printf("%d %Lf: %d %Lf\n",i,V[i].fi,j,V[j].fi);
			sct[V[i].se]--;
		}
	}
	printf("%lld",ans/2);
}

