#include <bits/stdc++.h>
using namespace std;
struct node{
	int s,e,m;
	long long val1,val2,num,bruh;
	node *l,*r;
	node(int S, int E){
		s=S; e=E; m=(s+e)/2;
		val1=val2=num=bruh=0;
		if(s!=e){
			l=new node(s,m);
			r=new node(m+1,e);
		}
	}
	void update(int S, long long V){
		if(s==e){
			val1+=V;
			val2+=S;
			num++;
			bruh+=V*S;
			return;
		}
		if(S<=m) l->update(S,V);
		else r->update(S,V);
		val1=l->val1+r->val1;
		val2=l->val2+r->val2;
		num=l->num+r->num;
		bruh=l->bruh+r->bruh;
	}
	pair<long long,long long> query(int S, int E){
		if(S<=s&&e<=E) return {val1,val2};
		if(E<=m) return l->query(S,E);
		else if(S>m) return r->query(S,E);
		else{
			pair<long long,long long> a=l->query(S,m),b=r->query(m+1,E);
			return {a.first+b.first,a.second+b.second};
		}
	}
	long long many(int S, int E){
		if(S<=s&&e<=E) return num;
		if(E<=m) return l->many(S,E);
		else if(S>m) return r->many(S,E);
		else return l->many(S,m)+r->many(m+1,E);
	}
	long long bbruh(int S, int E){
		if(S<=s&&e<=E) return bruh;
		if(E<=m) return l->bbruh(S,E);
		else if(S>m) return r->bbruh(S,E);
		else return l->bbruh(S,m)+r->bbruh(m+1,E);
	}
} *root;
int32_t main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    pair<long long,long long> arr[n];
    for(int i=0; i<n; i++) cin >> arr[i].first >> arr[i].second;
    sort(arr,arr+n);
    root=new node(1,10005);
    long long sumofsocialinequality=0;
    for(int i=0; i<n; i++){
		sumofsocialinequality+=arr[i].first*arr[i].second*root->many(1,arr[i].second);
		pair<long long,long long> a=root->query(1,arr[i].second);
		sumofsocialinequality-=a.second*arr[i].first+a.first*arr[i].second;
		sumofsocialinequality+=root->bbruh(1,arr[i].second);
		
		sumofsocialinequality-=arr[i].first*arr[i].second*root->many(arr[i].second,10005);
		a=root->query(arr[i].second,10005);
		sumofsocialinequality+=a.second*arr[i].first+a.first*arr[i].second;
		sumofsocialinequality-=root->bbruh(arr[i].second,10005);
		
		root->update(arr[i].second,arr[i].first);
	}
	cout << sumofsocialinequality;
}
