#include<bits/stdc++.h>
#define N 100000
#define M 1000000
using namespace std;
int n,m,ans=0,ee=0,Min,Max,sum,lnk[N+5],vis[N+5],s[N+5];
struct edge
{
    int to,nxt,val;
}e[2*M+5];
inline char tc() 
{
    static char ff[100000],*A=ff,*B=ff;
    return A==B&&(B=(A=ff)+fread(ff,1,100000,stdin),A==B)?EOF:*A++;
} 
inline void read(int &x)
{
    x=0;int f=1;char ch;
    while(!isdigit(ch=tc())) if(ch=='-') f=-1;
    while(x=(x<<3)+(x<<1)+ch-'0',isdigit(ch=tc()));
    x*=f;
}
inline void write(int x)
{
    if(x<0) putchar('-'),x=-x;
    if(x>9) write(x/10);
    putchar(x%10+'0'); 
} 
inline void add(int x,int y,int z) 
{
    e[++ee].to=y,e[ee].nxt=lnk[x],e[ee].val=z,lnk[x]=ee;
}
inline int gcd(int x,int y) 
{
    return y?gcd(y,x%y):x;
}
inline void dfs(int x)//用dfs对原图进行遍历，记录是环长gcd和最大树的深度 
{
    vis[x]=1;//标记已访问 
    for(register int i=lnk[x];i;i=e[i].nxt) 
    {
    	if(vis[e[i].to]) ans=gcd(s[x]-s[e[i].to]+e[i].val,ans);//说明有环，并更新环长gcd 
		else s[e[i].to]=s[x]+e[i].val,Min=min(Min,s[e[i].to]),Max=max(Max,s[e[i].to]),dfs(e[i].to);//更新最大树的深度，并继续往下dfs 
	}
}
int main()
{
	register int i;int x,y; 
    for(read(n),read(m),i=1;i<=m;++i) 
        read(x),read(y),add(x,y,1),add(y,x,-1);
    for(i=1;i<=n;++i) 
        if(!vis[i]) Min=Max=0,dfs(i),sum+=Max-Min+1;//若当前节点没有访问过，则对其进行dfs 
    if(ans<0) ans=-ans;//ans在一波操作后可能会小于0，若其小于0则要将其改为正数 
    if(ans)//ans不为0说明有环 
    {
        if(ans<3) return puts("-1 -1"),0;//ans小于3，说明无解，直接输出-1并退出程序 
        write(ans),putchar(' ');
        for(i=3;i<=ans;i++) 
            if(!(ans%i)) return write(i),0;//寻找环长gcd大于3的最小因数 
    }
    if(sum<3) puts("-1 -1");//判断最大深度是否小于3 
    else write(sum),putchar(' '),putchar('3');//输出答案 
    return 0;
}
