#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl "\n"

struct Node {
	int mn0,mn1;
};
struct st{
	int n;
	vector<Node> tree;
	st(int n){
		this->n = n;
		tree.resize((4*n), {LLONG_MAX, LLONG_MAX});
	}
	
	Node merge(Node a, Node b){
		return {
			min(a.mn0, b.mn0),
			min(a.mn1, b.mn1)
		};
	}
	
	void update(int node, int l, int r, int pos, int size, int split, bool alive){
		if(l==r){
			if(!alive){
				tree[node] = {LLONG_MAX, LLONG_MAX};	
			}
			else if(split==0){
				tree[node] = {size,LLONG_MAX};
			}
			else{
				tree[node] = {LLONG_MAX, size};
			}
			return;
		}
		int mid=(l+r)/2;
		if(pos <= mid)
			update(node*2, l, mid, pos, size, split, alive);
		else
			update((node*2)+1, mid+1, r, pos, size, split, alive);
			
		tree[node] = merge(tree[node*2], tree[node*2+1]);
	}
	
	int find_first(int node, int l, int r, int rem){
		if(tree[node].mn1 == LLONG_MAX && tree[node].mn0 > rem)
			return -1;
		if(l==r)
			return l;
		int mid = (l+r)/2;
		
		int left = find_first(node*2, l, mid, rem);
		if(left != -1)
			return left;
		return find_first(node*2+1, mid+1, r, rem);
	}
};

int32_t main(){      
	ios_base::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	
	int q; cin>>q;
	st seg(q+5);
	vector<int> sz(q+5), split(q+5);
	vector<bool> alive(q+5);
	int id = 1;
	int cnt = q;
	while(cnt--){
		int t; cin>>t;
		if(t==1){
			int s,w; cin>>s>>w;
			sz[id]=s;
			split[id]=w;
			alive[id]=true;
			
			seg.update(1,1,q,id,s,w,true);
			id++;
		}
		if(t==2){
			int l; cin>>l;
			alive[l] = false;
			seg.update(1,1,q,l,0,0,false);
		}
		if(t==3){
			int b; cin>>b;
			int rem = b;
			vector<pair<int,int>> ans;
			while(rem>0){
				int pos = seg.find_first(1,1,q,rem);
				if(pos==-1)
					break;
				int board;
				if(sz[pos] <= rem){
					board = sz[pos];
					rem -= board;
					
					alive[pos] = false;
					seg.update(1,1,q,pos,0,0,false);
				}
				else{
					board = rem;
					sz[pos] -= rem;
					rem = 0;
					
					seg.update(1,1,q,pos,sz[pos],split[pos],true);
				}
				ans.push_back({pos,board});
			}
			cout << (int)ans.size() << endl;
			for(auto i : ans){
				cout << i.first << ' ' << i.second << endl;
			}
		}
	}
}                                                                                                                  
