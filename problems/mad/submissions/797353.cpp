#include <bits/stdc++.h>
using namespace std;
int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int t;
    cin >> t;
    long long ans=0;
    while(t--){
		int n;
		cin >> n;
		vector<pair<int,int> > yay,tmp;
		pair<int,int> cur={-1,-1};
		for(int i=0; i<n; i++){
			int x;
			cin >> x;
			if(x!=cur.first){
				if(cur.first!=-1) yay.push_back(cur);
				cur={x,1};
			}
			else cur.second++;
		}
		yay.push_back(cur);
		while((int)yay.size()>1){
			for(int i=0; i<(int)yay.size(); i++){
				pair<int,int> me=yay[i];
				if(i==0||i==(int)yay.size()-1) me.second--;
				else me.second-=2;
				if(me.second<=0) continue;
				if(!tmp.empty()&&me.first==tmp.back().first){
					tmp.back().second+=me.second;
				}
				else tmp.push_back(me);
			}
			swap(yay,tmp);
			tmp.clear();
		}
		if(!yay.empty()) ans+=yay[0].second;
	}
	cout << ans;
}
