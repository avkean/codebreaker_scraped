#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=200005;
#define ls son[x][0]
#define rs son[x][1]
int n,Fa[N],a[N],sz[N],sum[N],f[N],son[N][2];
ll ans[N],SUM[N],Ans[N],sum2[N];
bool isroot(int x) { return son[f[x]][0]!=x && son[f[x]][1]!=x; }
int D(int x) { return son[f[x]][1]==x; }
void pushup(int x) {
	sum[x]=sz[x]+sum[ls]+sum[rs];
	SUM[x]=SUM[ls]+SUM[rs]+1ll*a[x]*sz[x];
	ans[x]=ans[ls]+ans[rs]+Ans[x]+a[x]*(1ll*sz[x]*sz[x]-sum2[x])+
		2ll*a[x]*sz[x]*sum[rs]+2ll*SUM[ls]*(sum[x]-sum[ls]);
}
void rotate(int x) {
	int fa=f[x],ffa=f[fa],d=D(x);
	if (!isroot(fa)) son[ffa][D(fa)]=x;
	f[x]=ffa,son[fa][d]=son[x][d^1];
	f[son[x][d^1]]=fa,son[x][d^1]=fa,f[fa]=x;
	pushup(fa),pushup(x);
}
void splay(int x) {
	for (int fa; !isroot(x); rotate(x))
		if (!isroot(fa=f[x])) rotate(D(x)==D(fa)?fa:x);
}
void access(int x) {
	for (int y=0; x; y=x,x=f[x]) {
		splay(x);
		sz[x]+=sum[rs],sum2[x]+=1ll*sum[rs]*sum[rs];
		Ans[x]+=ans[rs];
		rs=y;
		sz[x]-=sum[y],sum2[x]-=1ll*sum[y]*sum[y],Ans[x]-=ans[y];
		pushup(x);
	}
}
void link(int x,int y) {
	access(y),splay(y),access(x),splay(x); 
	sz[x]+=sum[y],Ans[x]+=ans[y],sum2[x]+=1ll*sum[y]*sum[y];
	f[y]=x; pushup(x);
}
void cut(int x,int y) {
	access(x),splay(x),splay(y);
	sz[x]-=sum[y],Ans[x]-=ans[y],sum2[x]-=1ll*sum[y]*sum[y];
	f[y]=0; pushup(x);
}
bool Ancestor(int x,int y) { return access(y),splay(y),splay(x),!isroot(y); }
int main() {
//	freopen("sa2.in","r",stdin);
//	freopen("1.out","w",stdout);
	scanf("%d",&n);
	for (int i=2; i<=n; i++) scanf("%d",&Fa[i]);
	for (int i=1; i<=n; i++) scanf("%d",&a[i]),ans[i]=SUM[i]=a[i],sz[i]=sum[i]=1;
	for (int i=2; i<=n; i++) link(Fa[i],i);
	access(1),splay(1);
	long double ANS=ans[1]; printf("%.10Lf\n",ANS/n/n);
	
	int q; scanf("%d",&q);
	while (q--) {
		char s[5]; int x,y; scanf("%s%d%d",s,&x,&y);
		if (s[0]=='P') {
			if (Fa[y]==x || Fa[x]==y) { printf("%.10Lf\n",ANS/n/n); continue; }
			if (Ancestor(x,y)) swap(x,y);
			cut(Fa[x],x),Fa[x]=y,link(y,x);
			access(1),splay(1);
			ANS=ans[1];
		} else {
			access(x),splay(x),a[x]=y,pushup(x);
			ANS=ans[x];
		}
		printf("%.10Lf\n",ANS/n/n);
	}
	return 0;
}

