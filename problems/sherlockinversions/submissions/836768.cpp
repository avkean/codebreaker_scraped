#include <bits/stdc++.h>
#define int long long
using namespace std;
typedef pair<int,int> pii;

bool cmp(pair<pii,int> a, pair<pii,int> b) {
	return (a.first.second<b.first.second);
}

int n;
int ft[1000005];

int query(int p) {
	
	//cout<<"querying "<<p<<"\n";
    int sum = 0;
    while(p>0) {
		sum += ft[p];
		p -= (p & -p);
	}
	//cout<<"result: "<<sum<<"\n";
    return sum;
}

void update(int p, int v) {
	//cout<<"update: "<<p<<" by "<<v<<"\n";
	while(p<=1000000) {
		ft[p] += v;
		p += (p & -p);
	}
} 

signed main() {
	//ios_base::sync_with_stdio(0);
	//cin.tie(nullptr);
	
	int q; cin>>n>>q;
	memset(ft,0,sizeof(ft));
	
	vector<int> a(n),temp(n);
	for(int i=0;i<n;i++) {
		cin>>a[i];
		temp[i]=a[i];
	}
	
	sort(temp.begin(),temp.end());
	for(int i=0;i<n;i++){
		a[i]=lower_bound(temp.begin(),temp.end(), a[i])-temp.begin()+1;
	}
	
	//for(int i=0;i<a.size();i++) cout<<a[i]<<" ";


    vector<int> ans(q);
    vector<pii> queries(q);
    
    int sz = floor(sqrt(n));
	vector<vector<pair<pii,int>>> buckets(n/sz+1);
	
    for(int i=0;i<q;i++) {
		int l,r; cin>>l>>r; l--; r--;
		queries[i] = {l,r};
		buckets[l/sz].push_back({queries[i],i});
	}
	
	for(int i=0;i<n/sz+1;i++) sort(buckets[i].begin(), buckets[i].end(), cmp);
	int inv=0;
	int l=0,r=0;
	update(a[l],1);

	for(int i=0;i<n/sz+1;i++) {
		for(pair<pii,int> x: buckets[i]) {
			int s=x.first.first, e=x.first.second, id=x.second;
			//cout<<"process query: "<<s<<" "<<e<<"\n";
			
			while(l>s) {
				//add to left
				l--;
				//cout<<l<<" "<<r<<"\n";
				inv += query(a[l]-1);
				update(a[l],1);
			}
			//cout<<"end\n";
			
			while(r<e) {
				//add to right
				r++;
				//cout<<l<<" "<<r<<"\n";
				//cout<<a[r]<<"\n";
				update(a[r],1);
				inv+=query(100000)-query(a[r]);
				
			}
			//cout<<"end\n";
			
			while(l<s) {
				//remove from left
				update(a[l],-1);
				//cout<<l<<" "<<r<<"\n";
				inv -= query(a[l]-1);
				l++;
			}
			//cout<<"end\n";
	
			while(r>e) {
				//remove from right
				//cout<<l<<" "<<r<<"\n";
				inv-=query(100000)-query(a[r]);
				update(a[r],-1);
				r--;
			}
			//cout<<"end\n";
			
			ans[id]=inv;
		}
	}
	
    for(int i=0;i<q;i++) cout<<ans[i]<<"\n";
}
