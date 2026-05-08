#include <bits/stdc++.h>
#define int long long
using namespace std;

struct ball{
	int dist,fuel,lim,idx;
};

bool cmp(const ball& a, const ball& b){
	return a.dist < b.dist;
}
bool cmplim(const ball& a, const ball& b){
	return a.lim < b.lim;
}
vector<ball> v;

bool can(int nig, int m, int tar){
	int curdist = 0;
	for(ball& b : v){
		int change = b.dist - curdist;
		curdist = b.dist;
		m-= change;
		if(m < 0) return false;
		if(nig <= b.lim) m+=b.fuel;
	}
	
	int c = tar - curdist;
	if(m >= c) return true;
	else return false;
}


// Template class for Segment Tree with Lazy Propagation
template <typename T> class LazySegmentTree {
private:
    // Segment tree to store the aggregates (e.g., min, max, sum)
    vector<T> tree;
    // Lazy tree to store pending updates
    vector<T> lazy;
    // Size of the input array
    int n;
    // Default value for query return (e.g., INT_MAX for min, 0 for sum)
    T neutral; 

    // Helper function to get the left child of a node
    int left(int node) { return 2 * node + 1; }

    // Helper function to get the right child of a node
    int right(int node) { return 2 * node + 2; }

    // Helper function to calculate the middle index
    int mid(int l, int r) { return l + (r - l) / 2; }

    // === CUSTOM COMBINE FUNCTION ===
    // Define how to merge two child nodes (e.g., min, sum, max)
    T combine(T a, T b) {
        return min(a, b); 
    }

    // === CUSTOM PUSH FUNCTION ===
    // Propagate lazy value down to children
    void push(int node, int start, int end) {
        if (lazy[node] != neutral) { // If there is a pending update
            int m = mid(start, end);
            
            // Apply lazy to children
            // For MIN/MAX: simple assignment or min/max
            // For SUM: increment by lazy[node] * range_length
            
            // Left Child
            tree[left(node)] = tree[left(node)] + lazy[node]; 
            if(lazy[left(node)] == neutral) lazy[left(node)] = 0;
            lazy[left(node)] = lazy[left(node)] + lazy[node];
            
            // Right Child
            tree[right(node)] = tree[right(node)] + lazy[node]; 
            if(lazy[right(node)] == neutral) lazy[right(node)] = 0;
            lazy[right(node)] = lazy[right(node)] + lazy[node];
            
            // Reset current node's lazy
            lazy[node] = neutral;
        }
    }

    // Function to build the segment tree
    void build(const vector<T>& arr, int node, int start, int end)
    {
        if (start == end) {
            tree[node] = arr[start];
            return;
        }
        int m = mid(start, end);
        build(arr, left(node), start, m);
        build(arr, right(node), m + 1, end);
        tree[node] = min(tree[left(node)], tree[right(node)]);
    }

    // Function to update a range [l, r] with value val
    void update(int node, int start, int end, int l, int r, T val)
    {
        // Case 1: Range is completely outside
        if (start > end || start > r || end < l)
            return;

        // Case 2: Range is completely inside
        if (start >= l && end <= r) {
            // Update current node and lazy tag
            tree[node] = tree[node] + val; 
            if(lazy[node] == neutral) lazy[node] = 0;
            lazy[node] += val;
            return;
        }

        // Case 3: Partial overlap -> Push down and recurse
        push(node, start, end);
        int m = mid(start, end);
        update(left(node), start, m, l, r, val);
        update(right(node), m + 1, end, l, r, val);

        tree[node] = min(tree[left(node)], tree[right(node)]);
    }

    // Function to query the value in a given range [l, r]
    T query(int node, int start, int end, int l, int r)
    {
        // Case 1: Range is completely outside
        if (start > end || start > r || end < l)
            return neutral;

        // Case 2: Range is completely inside
        if (start >= l && end <= r)
            return tree[node];

        // Case 3: Partial overlap -> Push down and recurse
        push(node, start, end);
        int m = mid(start, end);
        T left_res = query(left(node), start, m, l, r);
        T right_res = query(right(node), m + 1, end, l, r);

        return min(left_res, right_res);
    }

public:
    // Constructor
    LazySegmentTree(const vector<T>& arr, T neutral_val = INT_MAX)
        : n(arr.size()), neutral(neutral_val)
    {
        tree.resize(4 * n);
        lazy.assign(4 * n, neutral);
        build(arr, 0, 0, n - 1);
    }
    
    // Constructor for empty tree
    LazySegmentTree(int size, T neutral_val = INT_MAX)
        : n(size), neutral(neutral_val)
    {
        tree.assign(4 * n, neutral); // Initialize with neutral
        lazy.assign(4 * n, neutral);
    }

    // Public function to update range [l, r]
    void update(int l, int r, T val)
    {
        update(0, 0, n - 1, l, r, val);
    }

    // Public function to query range [l, r]
    T query(int l, int r)
    {
        return query(0, 0, n - 1, l, r);
    }
};


constexpr int mod = 1e9+7;
int32_t main(){
	ios_base::sync_with_stdio(0);cin.tie(0);
	int n,d; cin>>n>>d;
	v.resize(n);
	for(ball& c : v) cin>>c.dist>>c.fuel>>c.lim;
	sort(v.begin(),v.end(),cmp);
	v.push_back({d,1LL<<50,d,0});
	
	vector<int> arr;
	arr.reserve(n+1);
	int curdist = 0;
	int curfuel = 0;
	int curidx = -1;
	for(ball& b : v){
		if(curdist != b.dist) curidx++;
		int change = b.dist - curdist;
		curdist = b.dist;
		curfuel -= change;
		if((int)arr.size() != curidx + 1) arr.push_back(curfuel);
		curfuel += b.fuel;
		
		b.idx = curidx;
	}
	int sz=arr.size();
	//for(auto& c : arr)cerr<<c<<' '; cerr<<endl;
	//do segtree det before search
	LazySegmentTree<int> st(arr);
	sort(v.begin(),v.end(),cmplim);
	
	int curlim = 0;
	int l = 0;
	int r = 0;
	vector<pair<int,int>> saved;
	saved.reserve(sz);
	for(ball& b : v){
		if(curlim != b.lim){
			//last round updats r done check 1st
			for(auto it = saved.begin(); it != saved.end(); ++it){
				st.update(it->first,sz-1,it->second);
			}
			saved.clear();
			st.update(0,sz-1,b.lim - curlim);
			l = r+1;
			r = b.lim;
			curlim = b.lim;
			int tempans = st.query(0LL,sz-1);
			//cerr<<"got "<<tempans<<" for "<<b.dist<<endl;
			if(tempans >= 0){
				//possible in last round
				break;
			}

			//update new round of lims
		}
		//st.update(b.idx+1,sz-1,-b.fuel);
		saved.emplace_back(b.idx+1,-b.fuel);
	}

	sort(v.begin(),v.end(),cmp);

	while(l != r){
		int m = l + (r-l)/2;
		if(can(m,m,d)) r = m;
		else l = m+1;
		
	}
	cout<<l;
	
	
	return 0;
}