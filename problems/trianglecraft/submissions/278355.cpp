#include <bits/stdc++.h>
using namespace std;

#define pb push_back
#define mp make_pair
#define fi first
#define se second
#define SZ(x) (int)x.size()
#define ALL(x) x.begin(),x.end()
typedef pair<int,int> ii;
typedef long long ll;
typedef unsigned long long ull;

int n,k;
pair<ii,int> don[1000005];

ull sum(){
	sort(don,don+k);
	//for(int i=0;i<k;i++)printf("%d ",don[i].fi.fi);
	//printf("\n");
	ull ans=0;
	ull cur=0;
	for(int i=0;i<k;i++){
		while(i<k-1&&don[i+1].fi.fi==don[i].fi.fi){
			cur+=(k-i-1)-i;
			i++;
		}
		cur+=(k-i-1)-i;
		if(i<k-1)ans+=cur*(ull)(don[i+1].fi.fi-don[i].fi.fi);
		//printf("%llu %llu\n",ans,cur);
	}
	//printf("\n");
	return ans;
}

int main(){
	scanf("%d%d",&n,&k);
	int a,s;
	for(int i=0;i<k;i++){
		scanf("%d%d",&a,&s);
		don[i]=mp(mp(a,s),n+2-a-s);
	}
	ull ans=sum();
	for(int i=0;i<k;i++)swap(don[i].fi.fi,don[i].fi.se);
	ans+=sum();
	for(int i=0;i<k;i++)swap(don[i].fi.fi,don[i].se);
	ans+=sum();
	printf("%llu",ans-(ull)k*(ull)(k-1));
}
