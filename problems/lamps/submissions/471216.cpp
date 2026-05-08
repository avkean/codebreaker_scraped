#include <bits/stdc++.h>
using namespace std;
int n,m;
long long ans;
bool can=true;
string s;
int st[300005],par[300005];
long long val[2][300005];
vector<int> mrg[300005];
int find(int x){
	if(par[x]==x) return x;
	return par[x]=find(par[x]);
}

int32_t main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cin >> m >> n >> s;
    for(int i=1; i<=n; i++){
		par[i]=i;
		val[1][i]=1;
		mrg[i].push_back(i);
	}
    for(int i=0; i<m; i++){
		int o;
		cin >> o;
		if(o==0){
			if(s[i]=='0') can=false;
		}
		else if(o==1){
			int x;
			cin >> x;
			if(s[i]=='0'){
				int grp=find(x);
				ans-=min(val[0][grp],val[1][grp]);
				val[st[x]][grp]=1e16;
				ans+=min(val[0][grp],val[1][grp]);
				if(ans>=1e16) can=false;
			}
			else{
				int grp=find(x);
				ans-=min(val[0][grp],val[1][grp]);
				val[st[x]^1][grp]=1e16;
				ans+=min(val[0][grp],val[1][grp]);
				if(ans>=1e16) can=false;
			}
		}
		else{
			int x,y;
			cin >> x >> y;
			int yay=1-(s[i]-'0');
			int grpx=find(x),grpy=find(y);
			int a=st[x],b=st[y];
			if(grpx==grpy){
				if(a^b^yay) can=false;
			}
			else{
				ans-=min(val[0][grpx],val[1][grpx]);
				ans-=min(val[0][grpy],val[1][grpy]);
				if(mrg[grpx].size()<mrg[grpy].size()){
					for(int j:mrg[grpx]){
						st[j]^=a^b^yay;
						mrg[grpy].push_back(j);
					}
					mrg[grpx].clear();
					par[grpx]=grpy;
					val[0][grpy]+=val[a^b^yay][grpx];
					val[1][grpy]+=val[1^a^b^yay][grpx];
					ans+=min(val[0][grpy],val[1][grpy]);
				}
				else{
					for(int j:mrg[grpy]){
						st[j]^=a^b^yay;
						mrg[grpx].push_back(j);
					}
					mrg[grpy].clear();
					par[grpy]=grpx;
					val[0][grpx]+=val[a^b^yay][grpy];
					val[1][grpx]+=val[1^a^b^yay][grpy];
					ans+=min(val[0][grpx],val[1][grpx]);
				}
			}
		}
		cout << (can?ans:-1) << '\n';
		//for(int j=1; j<=n; j++){
			//cout << st[j] << ' ' << val[0][find(j)] << ' ' << val[1][find(j)] << '\n';
		//}
	}
}
