#include <bits/stdc++.h>
using namespace std;

#define int long long
#define pb push_back
#define all(x) (x).begin(),(x).end()

struct query{
	int a,b,val,t;
	bool operator<(const query &qu){
		return this->val<qu.val;
	}
};

struct update{
	int pos,val,incre;
	bool operator<(const update &u){
		return this->val<u.val;
	}
};

int n,q;
vector<update>updates[200001];
vector<query>queries[200001];
vector<update>placeholder;
vector<query>placeholder2;
int arr[200001];
int fw[200001];
int ans[200001];

void add(int pos,int val){
	for(;pos<=n;pos+=(pos&(-pos)))fw[pos]+=val;
}

int ask(int pos){
	int rans=0;
	for(;pos>0;pos-=(pos&(-pos)))rans+=fw[pos];
	return rans;
}

void dnc(int l, int r){
	if(l==r)return;
	int m=(l+r)/2;
	dnc(l,m);dnc(m+1,r);
	vector<update> lupdate=updates[l];
	vector<update> rupdate=updates[m+1];
	vector<query> lquery=queries[l];
	vector<query> rquery=queries[m+1];
	vector<pair<int,int>>undo;
	auto i=lupdate.begin();
	for(query qu: rquery){
		while(i!=lupdate.end()){
			update cur=*i;
			if(cur.val>qu.val)break;
			add(cur.pos,cur.incre);
			undo.pb({cur.pos,cur.incre});
			i++;
		}
		ans[qu.t]+=ask(qu.b)-ask(qu.a-1);
	}
	for(auto j: undo)add(j.first,-j.second);
	merge(all(lupdate),all(rupdate),back_inserter(placeholder));
	merge(all(lquery),all(rquery),back_inserter(placeholder2));
	swap(placeholder,updates[l]);
	swap(placeholder2,queries[l]);
	placeholder.clear();
	placeholder2.clear();
}
		

int32_t main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cin>>n>>q;
	for(int i=1;i<=n;i++){
		cin>>arr[i];
		updates[0].pb({i,arr[i],1});
	}
	sort(all(updates[0]));
	for(int i=1;i<=q;i++){
		int type;cin>>type;
		if(type==1){
			int a,b,k;cin>>a>>b>>k;
			queries[i].pb({a,b,k,i});
		}else{
			int a,b;cin>>a>>b;
			updates[i].pb({a,arr[a],-1});
			updates[i].pb({a,b,1});
			arr[a]=b;
			sort(all(updates[i]));
		}
	}
	dnc(0,q);
	sort(all(queries[0]),[&](query &a,query &b){return a.t<b.t;});
	for(auto &qu:queries[0]){
		cout<<ans[qu.t]<<'\n';
	}
}
