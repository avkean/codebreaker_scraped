#include <bits/stdc++.h>
using namespace std;
int n;
long long tans,ans[500005],arr[500005],brr[500005],lft[500005],rgt[500005],pref[500005];
long long oof[500005],fenw[500005];
void update(int x, long long v){
	for(;x<500005;x+=x&-x) fenw[x]+=v;
}
long long query(int x){
	long long ret=0;
	for(;x;x-=x&-x) ret+=fenw[x];
	return ret;
}
void dnc(int s, int e){
	if(s==e) return;
	int m=(s+e)/2;
	for(int i=m; i>=s; i--){
		lft[i]=arr[i];
		if(i<m){
			lft[i]=max(lft[i],lft[i+1]);
		}
	}
	for(int i=m+1; i<=e; i++){
		rgt[i]=arr[i];
		if(i>m+1){
			rgt[i]=max(rgt[i],rgt[i-1]);
		}
	}
	pref[e+1]=0;
	for(int i=e; i>m; i--) pref[i]=rgt[i]+pref[i+1];
	int c=e;
	long long alr=0,cur=0;
	for(int i=s; i<=m; i++){
		while(c>=m+1&&rgt[c]>lft[i]){
			alr+=rgt[c];
			c--;
		}
		tans+=alr+lft[i]*(c-m);
		cur+=alr+lft[i]*(c-m);
		oof[i]=alr+lft[i]*(c-m);
	}
	update(1,cur);
	update(s,-cur);
	stack<pair<int,long long> > mono;
	mono.push({s-1,-1});
	for(int i=s; i<=m; i++){
		if(arr[i]+brr[i]>lft[i]){
			cur-=oof[i];
			while(mono.top().first!=s-1&&arr[mono.top().first]+brr[mono.top().first]<arr[i]+brr[i]){
				cur-=mono.top().second;
				mono.pop();
			}
			long long me=0;
			int lo=m,hi=e,mid;
			while(lo<hi){
				mid=(lo+hi+1)/2;
				if(rgt[mid]>arr[i]+brr[i]) hi=mid-1;
				else lo=mid;
			}
			me=(i-mono.top().first)*((lo-m)*(arr[i]+brr[i])+pref[lo+1]);
			cur+=me;
			mono.push({i,me});
		}
		else{
			mono.push({i,oof[i]});
		}
		ans[i]+=cur;
		
	}
	while(!mono.empty()){
		mono.pop();
	}
	for(int i=m; i>=s; i--){
		lft[i]=arr[i]+brr[i];
		if(i<m) lft[i]=max(lft[i],lft[i+1]);
	}
	for(int i=m+1; i<=e; i++){
		rgt[i]=arr[i];
		if(i>m+1) rgt[i]=max(rgt[i],rgt[i-1]);
	}
	pref[s-1]=0;
	for(int i=s; i<=m; i++) pref[i]=pref[i-1]+lft[i];
	c=s;
	alr=0,cur=0;
	for(int i=e; i>m; i--){
		while(c<=m&&lft[c]>rgt[i]){
			alr+=lft[c];
			c++;
		}
		cur+=alr+rgt[i]*(m-c+1);
		oof[i]=alr+rgt[i]*(m-c+1);
	}
	c=m+1;
	long long cm=0,cc=0;
	for(int i=m+1; i<=e; i++){
		c=max(c,i);
		if(arr[i]+brr[i]>cm){
			cur-=(c-i)*cc;
			while(c<=e&&rgt[c]<arr[i]+brr[i]){
				cur-=oof[c];
				c++;
			}
			cm=arr[i]+brr[i];
			int lo=s,hi=m+1,mid;
			while(lo<hi){
				mid=(lo+hi)/2;
				if(lft[mid]>arr[i]+brr[i]) lo=mid+1;
				else hi=mid;
			}
			cc=(m-lo+1)*(arr[i]+brr[i])+pref[lo-1];
			cur+=cc*(c-i);
		}
		ans[i]+=cur;
	}
	update(e+1,cur);
	dnc(s,m);
	dnc(m+1,e);
}
int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> n;
	for(int i=1; i<=n; i++) cin >> arr[i];
	for(int i=1; i<=n; i++) cin >> brr[i];
	dnc(1,n);
	//cout << ans[3]+query(3) << ' ';
	long long t=0;
	for(int i=1; i<=n; i++) t+=arr[i];
	tans+=t;
	for(int i=1; i<=n; i++){
		t+=brr[i];
		ans[i]+=t;
		ans[i]+=query(i);
	}
	cout << tans << '\n';
	for(int i=1; i<=n; i++) cout << ans[i] << '\n';
}
/*4
5 7 10 9
3 4 5 7*/
