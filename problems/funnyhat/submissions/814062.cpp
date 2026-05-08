#include <bits/stdc++.h>
using namespace std;
#include "funnyhat.h"
int find_hat(int N, vector<int> H) {
	vector<int> s, l(N, -1), r(N, -1), ss(N, 0);
	for(int i=0;i<N;i++){
		//cout<<H[i]<<endl;
		while(!s.empty() and H[s.back()] < H[i]){
			l[i]=s.back();
			s.pop_back();
		}
		if(!s.empty()) r[s.back()]=i;
		s.push_back(i);
	}
	/*for(int x=0;x<N;x++){
		printf("x %d, l[x] %d, r[x] %d, ss[x] %d\n", x, l[x], r[x], ss[x]);
	}*/
	int root=s[0];
	auto dfs=[&](auto && dfs, int x)->int{
		//printf("%d reachable\n", x);
		ss[x]=1;
		if(l[x]!=-1)ss[x]+=dfs(dfs, l[x]);
		if(r[x]!=-1)ss[x]+=dfs(dfs, r[x]);
		return ss[x];
	};
	while(l[root] != -1 or r[root]!=-1){
		//printf("\ncurrent state: \n");
		dfs(dfs, root);
		int c=root, p=-1;
		while(true){
			if(l[c] != -1 and ss[l[c]] >= ss[root]/2){
				p=c;
				c=l[c];
			}
			else if (r[c] != -1 and ss[r[c]] >= ss[root]/2){
				p=c;
				c=r[c];
			}
			else break;
		}
		//printf("centroid is %d\n", c);
		int c1=(p==-1?1e9:abs(ss[root]/2-ss[c])),
			c2=(l[c]==-1?1e9:abs(ss[root]/2-ss[l[c]])),
			c3=(r[c]==-1?1e9:abs(ss[root]/2-ss[r[c]]));
		int best=min({c1,c2,c3});
		if(c1==best){
			bool res=see_hat(c);
			//printf("res is %d\n", res);
			if(res)root=c;
			else {
				if(l[p]==c)l[p]=-1;
				if(r[p]==c)r[p]=-1;
			}
		}
		else if(c2==best){
			bool res=see_hat(l[c]);
			if(res)root=l[c];
			else l[c]=-1;
		}
		else{
			bool res=see_hat(r[c]);
			if(res)root=r[c];
			else r[c]=-1;
		}
	}
	return root;
}
