#include <bits/stdc++.h>
using namespace std;
#define ii pair<int,int>

int n;
vector<ii> al[1000005];
bool used[600005];
bool ans[600005];

int goal;
void dfs(int x){
	while (!al[x].empty() && used[abs(al[x].back().second)]) al[x].pop_back();
	used[abs(al[x].back().second)]=true;
	ans[abs(al[x].back().second)]=(al[x].back().second<0);
	
	if (al[x].back().first!=goal) dfs(al[x].back().first);
}

int main(){
	scanf("%d",&n);
	
	int a,b;
	for (int x=1;x<=n;x++){
		scanf("%d%d",&a,&b);
		
		b++;
		al[a].push_back(ii(b,x));
		al[b].push_back(ii(a,-x));
	}
	
	int idx=300005;
	int pos=-1;
	for (int x=0;x<1000005;x++) if (al[x].size()&1){
		if (pos==-1) pos=x;
		else{
			al[pos].push_back(ii(x,idx));
			al[x].push_back(ii(pos,-idx));
			idx++;
			pos=-1;
		}
	}
	
	for (int x=0;x<1000005;x++){
		while (!al[x].empty()){
			while (!al[x].empty() && used[abs(al[x].back().second)]) al[x].pop_back();
			
			if (!al[x].empty()){
				goal=x;
				dfs(x);
			}
		}
	}
	
	for (int x=1;x<=n;x++){
		putchar((ans[x])?'A':'B');
	}
}