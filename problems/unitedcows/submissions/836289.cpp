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
#define SZ(x) int(x.size())
#define FR(i,a,b) for(int i=(a);i<(b);++i)
#define FOR(i,n) FR(i,0,n)
#define FAST ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define A first
#define B second
typedef long long LL;
typedef long double LD;
typedef std::pair<int,int> PII;
typedef std::pair<LL,LL> PLL;
using namespace std;
 
const LL MAXN=2e5+5;

struct segment_tree
{
    LL st[4*MAXN];
    segment_tree()
    {
        FOR(i,MAXN) {
          st[i] = 0;
        }
    }
    LL  get(LL id,LL left,LL right,LL x,LL y)
    {
        if (left>y||right<x)
            return 0;
        if (x<=left&&right<=y)
        {
            return st[id];
        }
        LL mid =(left+right)/2;
        return (get(id*2,left,mid,x,y)+get(id*2+1,mid+1,right,x,y));

    }
    void update(LL id,LL left,LL right, LL pos,LL diff)
    {
        if (pos<left||pos>right)
            return ;
        if (left==right)
        {
            st[id]=diff;
            return;
        }
        LL mid =(left+right)/2;
        update(id*2,left,mid,pos,diff);
        update(id*2+1,mid+1,right,pos,diff);
        st[id]=(st[id*2]+st[id*2+1]);

    }
};

LL pre[MAXN];

signed main(){
	FAST;
	LL n; cin>>n;
	LL sum=0;
	segment_tree tree;
	
	FR(i,1,n+1){
		LL t; cin>>t;
		LL lp=pre[t];
		sum+=tree.get(1,1,n,lp+1,i);
		tree.update(1,1,n,i,1);
		if (lp!=0) tree.update(1,1,n,lp,0);
		pre[t]=i;
	}
	cout<<sum;
	return 0;
}