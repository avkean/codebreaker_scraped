#include <bits/stdc++.h>
using namespace std;
struct node{
	int val;
	node *l,*r;
	node(int x){
		val=x;
		l=r=NULL;
	}
	node(node* L, node* R){
		l=L; r=R;
		val=l->val+r->val;
	}
};

vector<node*> roots(100001);
node* create(int s,int e){
	int mid=(s+e)/2;
	if(s==e) return new node(0);
	return new node(create(s,mid),create(mid+1,e));
}

int query(node* lol, int s, int e, int x, int y){
	if(x<=s&&e<=y) return lol->val;
	int mid=(s+e)/2;
	if(y<=mid) return query(lol->l,s,mid,x,y);
	else if(x>mid) return query(lol->r,mid+1,e,x,y);
	else return query(lol->l,s,mid,x,mid)+query(lol->r,mid+1,e,mid+1,y);
}

node* update(node* lol, int s, int e, int x){
	if(s==e) return new node(lol->val+1);
	int mid=(s+e)/2;
	if(x<=mid) return new node(update(lol->l,s,mid,x),lol->r);
	else return new node(lol->l,update(lol->r,mid+1,e,x));
}
bool cmp(pair<int,int> a,pair<int,int> b){
	return a.second<b.second;
}
int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int n,m;
	cin >> n >> m;
	pair<int,int> arr[n];
	for(int i=0; i<n; i++){
		cin >> arr[i].first >> arr[i].second;
	}
	sort(arr,arr+n,cmp);
	roots[0]=(create(1,m));
	int c=1;
	for(int i=0; i<n; i++){
		while(c<arr[i].second){
			roots[c]=roots[c-1];
			c++;
		}
		if(i){
			roots[arr[i].second]=update(roots[arr[i-1].second],1,m,arr[i].first);
		}
		else roots[arr[i].second]=update(roots[0],1,m,arr[i].first);
		c=arr[i].second+1;
	}
	while(c<=m){
		roots[c]=roots[c-1];
		c++;
	}
	int sqr=500;
	int small[sqr],big[m+1];
	memset(small,0,sizeof(small));
	memset(big,0,sizeof(big));
	for(int i=0; i<n; i++){
		for(int j=1; j<500; j++){
			if(arr[i].second/j>(arr[i].first-1)/j) small[j]++;
		}
	}
	for(int i=500; i<=m; i++){
		int cur=i;
		big[i]+=n;
		while(cur<=m){
			// cur-i+1 to cur-1
			big[i]-=query(roots[cur-1],1,m,cur-i+1,cur-1);
			cur+=i;
		}
		if(cur<m+i) big[i]-=query(roots[m],1,m,cur-i+1,m);
	}
	for(int i=1; i<min(m+1,500); i++) cout << small[i] << '\n';
	for(int i=500; i<=m; i++) cout << big[i] << '\n';
	return 0;
}
