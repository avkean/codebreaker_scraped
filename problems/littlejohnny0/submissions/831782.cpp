#include <bits/stdc++.h>
#include "littlejohnny0.h"
using namespace std;

bool dbg=false;
vector<int> solve(int N){
	int n=N;
	vector<int> ans(2 * N, 0);
	vector<int> uid;
	uid.push_back(1);
	int cur=2;
	set<int> ck;
	for(int i=1;i<=n;i++)ck.insert(i);
	while(uid.size()<n){
		uid.push_back(cur);
		int k=query(uid);
		if(k){ //have duplicate
			ans[cur-1]=k;
			uid.pop_back();
		}
		cur++;
	}
	
	//for(int i:uid)cout<<i<<' ';
	//cout<<'\n';
	
	set<int> ss;
	for(int i:uid)ss.insert(i);
	vector<int> tm;
	bool w=true;
	int qc=0;
	for(int i=1;i<=2*n;i++){
		//if(qc>(n-2))break;
		if(ss.find(i)==ss.end()){
			qc++;
			if(ans[i-1]){
				tm.push_back(i);
				ck.erase(ans[i-1]);
				continue;
			}
			uid.push_back(i);
			if(qc==(n)){
				int var;
				for(auto i:ck)var=i;
				ans[i-1]=var;
				tm.push_back(i);
				break;
			}
			ans[i-1]=query(uid);
			ck.erase(ans[i-1]);
			//cout<<ans[i-1]<<'\n';
			uid.pop_back();
			tm.push_back(i);
		}
	}
	//cout<<"JSDFLJLSDFJ\n";
	
	set<int> diff;
	for(int i:tm)diff.insert(i);
	qc=0;

	//n-1 queries
	for(int i=1;i<=2*n;i++){
		if(qc>(n-2))break;
		if(ans[i-1])continue;
		if(diff.find(i)==diff.end()){
			qc++;
			tm.push_back(i);
			ans[i-1]=query(tm);
			if(ans[i-1]==0)ans[i-1]=n;
			tm.pop_back();
		}
	}
	
	if(dbg){
		for(int i:ans)cout<<i<<' ';
		cout<<'\n';
	}

	vector<int> fm(n+1, 0);
	for(int i:ans)fm[i]++;

	if(dbg){
		for(int i:fm)cout<<i<<' ';
		cout<<'\n';
	}

	int mis;
	for(int i=1;i<=n;i++)if(fm[i]!=2)mis=i;

	for(int &i:ans)if(!i)i=mis;

	if(dbg){
		for(int i:ans)cout<<i<<' ';
		cout<<'\n';
	}

	//cout<<"LSDFSDFJDSF "<<ans.size()<<'\n';
	//for(int i:ans)cout<<i<<' ';
	return ans;
}

