#include <bits/stdc++.h>
using namespace std;
const int maxn=2e6+5;
vector<int> q;
int ind;
int par[maxn];
int sz[maxn];
int root(int x){
    if (par[x]==x) return x;
    return par[x]=root(par[x]);
}
void connect(int a, int b){
    a=root(a),b=root(b);
    if (a==b) return;
    if (sz[a]<sz[b]) swap(a,b);
    par[b]=a;
    sz[a]+=sz[b];
}
int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int t;
    cin >> t;
    while(t--){
		int n,ele;
		cin>>n;
		ind=0;
		q.clear();
		for (int i=1;i<=n;i++){
			par[i]=i;
			sz[i]=1;
			cin>>ele;
			q.emplace_back(ele);
		}
		long long yay=0;
		for (int i=1;i<=n;i++){
			yay+=sz[root(i)]*2-1;
			while (root(q[ind])!=root(i)){
				yay+=sz[root(q[ind])]*2;
				connect(q[ind],i);
				ind++;
			}
			ind++;
			sz[root(i)]--;
			q.emplace_back(root(i));
		}
		cout << yay << '\n';
	}
    return 0;
}
