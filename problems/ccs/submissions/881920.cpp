// Source: https://usaco.guide/general/io


#include <bits/stdc++.h>
using namespace std;

int main(){
	int n,q;cin>>n>>q;
	set<int> sleepingcats;
	for(int i=0;i<q;i++){
		string ins;
		cin>>ins;
		if(ins == "TRANSMIT"){
			int x,y;cin>>x>>y;
			auto it = sleepingcats.lower_bound(x);
			if(it == sleepingcats.end() or *it > y){
				cout<<"YES\n";
			}
			else{
				cout<<"NO\n";
			}
		}
		else if(ins == "SLEEP"){
			int x;cin>>x;
			sleepingcats.insert(x);
		}
		else {
			int x;cin>>x;
			sleepingcats.erase(x);
		}
	}
}
