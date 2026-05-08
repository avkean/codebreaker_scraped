#include <bits/stdc++.h>
using namespace std;
#define int long long 

int n=1000000;
int tree[1000001];
int b[1000001];
void update(int u, int change){
	for (int i=u; i<=n; i+= i &(-i)){
		tree[i]+=change;
	}
}

int query(int u){
	int sum=0;
	for (int i=u; i>0; i-= i &(-i)){
		sum+=tree[i];
	}
	return sum;
}

int32_t main(){
ios_base::sync_with_stdio(false);
cin.tie(NULL);
int a;
cin>>a;

for(int i=0; i<a; i++){
cin>>b[i];
}
for (int i=0; i<a; i++){
	update(i+1,b[i]);
}
int x;
cin>>x;
while(x--){
int qq;
cin>>qq;
int v1,v2;
cin>>v1>>v2;
if(qq==0){
	int vall=query(v2)-query(v1-1);
	cout<<vall<<endl;
}else if(qq==1){
	//cout<<"test"<<endl;
	int diff=v2-b[v1-1];
	//cout<<"test"<<endl;
	b[v1-1]=v2;
	//cout<<v2<<" ";
	//cout<<v1<<" ";
	//cerr << v1 << " " << v2 << endl;
	update(v1,diff);
}
}


}