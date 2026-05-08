#include <bits/stdc++.h>
using namespace std;
#define int long long

struct node{
	int s, e, m;
	node *l, *r;
	int minv, maxv;
	
	node(int _s, int _e){
		s = _s; e = _e; m = (s+e)/2;
		
		//not meant for array init cuz lazy
		
		minv = LLONG_MAX/2, maxv = LLONG_MIN/2;
		
		if (s != e){
			l = new node(s, m);
			r = new node(m+1, e);
			
		}
	};
	
	int querymax(int qs, int qe){
		if (qs <= s && e <= qe){
			return maxv;
		}
		
		if (qe <= m){
			return l->querymax(qs, qe);
		}
		else if (qs > m){
			return r->querymax(qs, qe);
		}
		else{
			return max( l->querymax(qs, m), r->querymax(m+1, qe) );
		}
	}
	
	int querymin(int qs, int qe){
		if (qs <= s && e <= qe){
			return minv;
		}
		
		if (qe <= m){
			return l->querymin(qs, qe);
		}
		else if (qs > m){
			return r->querymin(qs, qe);
		}
		else{
			return min( l->querymin(qs, m), r->querymin(m+1, qe) );
		}
	}
	
	void set(int pos, int vv){
		
		if (s == e){
			maxv = vv;
			minv = vv;
			return;
		}
		
		if (pos <= m){
			l->set(pos, vv);
		}
		else r->set(pos, vv);
		
		maxv = max(l->maxv, r->maxv);
		minv = min(l->minv, r->minv);
	}
	
	void change(int pos, int vv){
		
		if (s == e){
			maxv = max(vv, maxv);
			minv = min(vv, minv);
			return;
		}
		
		if (pos <= m){
			l->change(pos, vv);
		}
		else r->change(pos, vv);
		
		maxv = max(l->maxv, r->maxv);
		minv = min(l->minv, r->minv);
	}
};

node* st;

node* before;
node* after;

int n, start;
int arr[250'007];
const int MAXV = 550'007;

void modify(int pos, int val){
	arr[pos] = val;
	st->set(pos, val);
	
	if (pos < start){
		before->change(val, pos);
	}
	else if (pos > start){
		after->change(val, pos);
	}
}

main(){ios::sync_with_stdio(0); cin.tie(0);
	
	cin >> n >> start; start--;
	memset(arr, -1, sizeof(arr));
	
	st = new node(0, n-1);
	before = new node(0, MAXV+1);
	after = new node(0, MAXV+1);
	
	before->change(MAXV, -1);
	after->change(MAXV, n);
	
	int topcnt = min(10ll, n);
	vector<int> tops;
	//top to top10
	for (int x = 0; x < n; x++){
		int val; cin >> val;
		modify(x, val);
	}
	
	for (int top = n; top > n-topcnt; top--){
		for (int x = 0; x < n; x++){
			if (arr[x] == top) tops.push_back(x);
		}
	} 
	
	//5 1 3 2 4
	
	//idx 3 change to 2nd top
	//5 1 3 2 4
	
	//6 1 5 2 4
	
	int q; cin >> q;
	for (int i = 0; i < q; i++){
		
		char chr; cin >> chr;
		
		if (chr == 'E'){
			//upd
			int idx; cin >> idx; idx--;
			int val; cin >> val; val--;
			
			//two cases, one for idx already inside, and one outside
			
			bool isInside = false;
			for (int x = 0; x < topcnt; x++){
				if (idx == tops[x]) isInside = true;
			}
			
			
			int oldTopVal = arr[tops[0]];
			if (isInside){
				tops.erase( find(tops.begin(), tops.end(), idx) );
				tops.insert(tops.begin() + val, idx);
				
				for (int x = 0; x < topcnt; x++){
					modify(tops[x], oldTopVal - x + 1);
				}
			}
			else{
				//outside
				for (int x = 0; x < val; x++){
					modify(tops[x], oldTopVal - x + 1);
				}
				modify(idx, (oldTopVal - val) + 1);
				
				tops.insert(tops.begin() + val, idx);
				tops.pop_back();
			}
		}
		else{
			//qry
			int idx; cin >> idx; idx--;
			
			if (idx == start) {cout << 0 << '\n'; continue;}
			
			pair<int, int> range;
			if (idx > start) range = {start+1, idx};
			else range = {idx, start-1};
			int mx = st->querymax(range.first, range.second);
			
			//given a value mx, we want to find the
			//index of the closest possible element > mx
			int foundIdx;
			if (idx > start){
				foundIdx = before->querymax(mx+1, MAXV);
				foundIdx++;
			}
			else{
				foundIdx = after->querymin(mx+1, MAXV);
				foundIdx--;
			}
			
			cout << abs(foundIdx - idx) << '\n';
		}
		
	}
}
