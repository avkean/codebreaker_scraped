#include <bits/stdc++.h>
using namespace std;
long long fenw[100005];
void update(int x, int v){
	for(;x<100005;x+=x&-x) fenw[x]+=v;
}
long long query(int x){
	if(x<=0) return 0;
	x=min(x,100004);
	long long ret=0;
	for(;x;x-=x&-x) ret+=fenw[x];
	return ret;
}
int n,k;
long long ans;
vector<pair<int,int> > qu[100005];
void dnc(int l, int r){
	if(l==r) return;
	int m=(l+r)>>1;
	dnc(l,m); dnc(m+1,r);
	int c1=0,c2=0;
	for(int i=0; i<r-l+1; i++){
		if(c1==m-l+1){
			ans+=query(100004)-query(qu[m+1][c2].second+k)+query(qu[m+1][c2].second-k-1);
			c2++;
		}
		else if(c2==r-m){
			update(qu[l][c1].second,1);
			c1++;
		}
		else if(qu[m+1][c2].first>qu[l][c1].first){
			ans+=query(100004)-query(qu[m+1][c2].second+k)+query(qu[m+1][c2].second-k-1);
			c2++;
		}
		else{
			update(qu[l][c1].second,1);
			c1++;
		}
	}
	for(pair<int,int> i:qu[l]) update(i.second,-1);
	for(auto i:qu[m+1]) qu[l].push_back(i);
	qu[m+1].clear();
	sort(qu[l].begin(),qu[l].end(),greater<pair<int,int> >());
}
int32_t main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cin >> n >> k;
    int arr[n],pos[n+1];
    for(int i=0; i<n; i++) cin >> arr[i];
    for(int i=0; i<n; i++){
		int x;
		cin >> x;
		pos[x]=i;
	}
	for(int i=0; i<n; i++){
		qu[i].push_back({pos[arr[i]],arr[i]});
	}
	dnc(0,n-1);
	cout << ans;
}
