#include <bits/stdc++.h>
using namespace std;
struct node{
	int s,e,m;
	node *l, *r;
	long long val,stair,lazy;
	node(int S, int E){
		s=S; e=E; 
		if(s+e>=0) m=(s+e)/2;
		else m=(s+e-1)/2;
		val=lazy=stair=0;
		if(s!=e){
			l=new node(s,m);
			r=new node(m+1,e);
		}
	}
	void prop(){
		if(lazy&&s!=e){
			l->val+=(long long)(m-s+1)*lazy;
			l->stair+=-(long long)(m-s+1)*(s+m)/2ll*lazy;
			l->lazy+=lazy;
			r->val+=(long long)(e-m)*lazy;
			r->stair+=-(long long)(e-m)*(m+1+e)/2ll*lazy;
			r->lazy+=lazy;
			lazy=0;
		}
	}
	void update(int S, int E, int V){
		if(S<=s&&e<=E){
			val+=(long long)V*(e-s+1);
			stair+=-(long long)V*(e-s+1)*(e+s)/2ll;
			lazy+=V;
			return;
		}
		prop();
		if(E<=m) l->update(S,E,V);
		else if(S>m) r->update(S,E,V);
		else l->update(S,m,V),r->update(m+1,E,V);
		val=l->val+r->val;
		stair=l->stair+r->stair;
	}
	long long query(int S, int E){
		if(S<=s&&e<=E) return val;
		prop();
		if(E<=m) return l->query(S,E);
		else if(S>m) return r->query(S,E);
		else return l->query(S,m)+r->query(m+1,E);
	}
	long long qstair(int S, int E){
		if(S<=s&&e<=E) return stair;
		prop();
		if(E<=m) return l->qstair(S,E);
		else if(S>m) return r->qstair(S,E);
		else return l->qstair(S,m)+r->qstair(m+1,E);
	}
} *root;
int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    int arr[n];
    pair<int,int> srt[n];
    for(int i=0; i<n; i++){
		cin >> arr[i];
		srt[i]={arr[i],i};
	}
	sort(srt,srt+n);
	int cnt=0;
	vector<int> pos[n];
	for(int i=0; i<n; i++){
		if(i&&srt[i].first!=srt[i-1].first) cnt++;
		arr[srt[i].second]=cnt;
		pos[cnt].push_back(srt[i].second);
	}
	root=new node(-n-5,n+5);
	long long ans=0;
    for(int i=0; i<n; i++){
		if(pos[i].empty()) continue;
		pos[i].push_back(n);
		int cur;
		vector<pair<int,int> > undo;
		root->update(-pos[i][0],0,1);
		undo.push_back({-pos[i][0],0});
		cur=-pos[i][0];
		for(int j=0; j<(int)pos[i].size()-1; j++){
			cur++;
			int len=pos[i][j+1]-pos[i][j];
			pair<int,int> ran={cur-len,cur-1};
			ans+=root->qstair(ran.first,ran.second)+(long long)root->query(ran.first,ran.second)*(ran.second+1);
			ans+=(long long)root->query(-n-1,ran.first-1)*len;
			root->update(cur-len+1,cur,1);
			undo.push_back({cur-len+1,cur});
			cur-=len-1;
		}
		for(auto j:undo) root->update(j.first,j.second,-1);
	}
	cout << ans;
	
}
