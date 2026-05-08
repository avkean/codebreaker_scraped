#include <bits/stdc++.h>
using namespace std;

int main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	int q; cin>>q;
	vector<int> duck;
	deque<int> tbp;
	for(int i=0; i<q; i++){
		int a; cin>>a;
		if(a == 1){
			int b; cin>>b;
			duck.push_back(b);
			}
		else{
			int j = duck.back(), count=0;
			if(!duck.empty()){
			while(duck.back() == j){
				count++;
				duck.pop_back();
				}
				tbp.push_back(count);
				}
			else{
			tbp.push_back(0);
				}
			}
		}
	int temp = tbp.size();
	for(int i=0; i<temp; i++){
		cout<<tbp.front()<<'\n';
		tbp.pop_front();
		}
	}
