#include <cstdio>
#include <vector>
#include <algorithm>
#include <cstring>
using namespace std;

const int MAXN=300000;

long long memo[MAXN+5][25];
long long nums(int i, int k){
	if (k==-1) return i==0;
	if (i<0) return 0;
	if (memo[i][k]!=-1) return memo[i][k];
	
	long long ans=0;
	for (int x=0;x<10;x++){
		ans+=nums(i-(x<<k),k-1);
	}
	
	return memo[i][k]=ans;
}

void dp(int i, long long pos,int k, bool __print){
	//printf("%lld %lld %d\n",i,pos,k);
	if (k==-1) return;
	
	for (int x=0;x<10;x++){
		pos-=nums(i-(x<<k),k-1);
		
		if (pos<0){
			if (__print || x!=0){
				printf("%d",x);
				__print=true;
			}
			dp(i-(x<<k),pos+nums(i-(x<<k),k-1),k-1,__print);
			return;
		}
	}
}

int n;
long long k;
long long arr[MAXN+5];
long long pre[MAXN+5];

int main(){	
	memset(memo,-1,sizeof(memo));
	
	for (int x=0;x<MAXN;x++){
		arr[x]=nums(x,24);
		pre[x]=arr[x]+(x?pre[x-1]:0);
	}
	
	int lo,hi,mi;
	
	//printf("%lld\n",pre[MAXN-1]-10000000000000000);
	
	scanf("%d",&n);
	for (int x=0;x<n;x++){
		scanf("%lld",&k);
		
		if (k==1){
			printf("0\n");
			continue;
		}
		
		lo=0,hi=MAXN;
		
		while (hi-lo>1){
			mi=hi+lo>>1;
			if ((mi?pre[mi-1]:0)<k) lo=mi;
			else hi=mi;
		}
		dp(lo,k-(lo?pre[lo-1]:0)-1,22,false);
		printf("\n");
	}
}