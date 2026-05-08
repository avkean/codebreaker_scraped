#include<bits/stdc++.h>
#define double long double
using namespace std;
using ll=long long;
const double eps=1e-8;
inline int sig(double x){return x<-eps?-1:(x>eps?1:0);}
struct pt{double x,y;};
inline pt operator-(const pt&x,const pt&y){return{x.x-y.x,x.y-y.y};}
inline double cross(const pt&x,const pt&y){return x.x*y.y-x.y*y.x;}
inline double slope(const pt&x){return x.y/x.x;}
const int N=1e5+5;
int n,a[N];ll t;pt ot[N];double W,p[N];
vector<pt>ky;
inline void pre()
{
	sort(ot+1,ot+n+1,[&](const pt&x,const pt&y){return x.x<y.x;});
	for(int i=1;i<=n;++i)
	{
		if(!ky.empty()&&sig(ky.back().x-ot[i].x)==0&&sig(ky.back().y-ot[i].y)==0)continue;
		while(ky.size()>1&&cross(ky[ky.size()-2]-ot[i],ky.back()-ot[i])>=0)ky.pop_back();
		ky.push_back(ot[i]);
	}
}
struct Mat
{
	int a,b;double c[3][3];
	Mat(int _a=0,int _b=0){a=_a,b=_b;memset(c,0,sizeof c);}
	inline void pre(){memset(c,0,sizeof c);}
	inline Mat operator*(const Mat&rhs)const
	{
		Mat z(a,rhs.b);
		for(int i=0;i<a;++i)
			for(int j=0;j<rhs.b;++j)
				for(int k=0;k<b;++k)
					z.c[i][j]+=c[i][k]*rhs.c[k][j];
		return z;
	}
}M[65];
inline void init(double A,double B,double C,ll lim)
{
	Mat pw(3,3);
	pw.c[0][0]=A,pw.c[0][1]=B,pw.c[0][2]=C;
	pw.c[1][1]=pw.c[2][2]=1;pw.c[1][2]=-1;
	M[0]=pw;
	for(int i=1;lim;++i,lim>>=1)M[i]=M[i-1]*M[i-1];
}
inline double work(double A,ll C,ll x)
{
	Mat tmp(3,1);
	tmp.c[0][0]=A,tmp.c[1][0]=C,tmp.c[2][0]=1;
	for(int p=0;x;x>>=1,++p)if(x&1)tmp=M[p]*tmp;
	return tmp.c[0][0];
}
int main()
{
	scanf("%d%lld",&n,&t);
	for(int i=1,b;i<=n;++i)
	{
		scanf("%d%d%Lf",a+i,&b,p+i);
		W=max(W,b*p[i]);
	}
	for(int i=1;i<=n;++i)ot[i]={p[i],p[i]*a[i]+p[i]*t*W};
	pre();
	double K=0.+t*W;reverse(ky.begin(),ky.end());
	while(ky.size()>1&&slope(ky[ky.size()-2]-ky.back())>K)ky.pop_back();
	ll now=t-1;double vp=ky.back().y-K*ky.back().x,pv=0.;
	for(;;)
	{
		ll l=now,r=0;pt tmp=ky.back();
		if(l==0){printf("%.10Lf\n",vp);break;} 
		double kt=ky.size()>1?slope(ky[ky.size()-2]-ky.back()):0;
		init(1-tmp.x,-tmp.x*W,tmp.y,now);
		auto calc=[&](ll x){return work(vp,now,now-x);};
		double o=calc(1);
		if(o+W>=kt){printf("%.10Lf\n",calc(0));break;}
		while(l-1>r)
		{
			ll mid=(l+r)>>1;
			calc(mid+1)+(mid+1)*W>=kt?l=mid:r=mid;
		}
		pv=calc(r+1);now=r;
		K=pv+(r+1)*W;
		while(ky.size()>1&&slope(ky[ky.size()-2]-ky.back())>K)ky.pop_back();
		vp=ky.back().y-K*ky.back().x+pv;
	}
	return 0;
}