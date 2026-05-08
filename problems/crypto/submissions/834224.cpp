#include <bits/stdc++.h>
#define int long long
using namespace std;

constexpr int mod = 1e9+7;

// Template class for Segment Tree
template <typename T> class SegmentTree {
private:
    // Segment tree to store the minimums
    vector<T> tree;
    // Input array
    vector<T> arr;
    // Size of the input array
    int n;

    // Helper function to get the left child of a node
    int left(int node) { return 2 * node + 1; }

    // Helper function to get the right child of a node
    int right(int node) { return 2 * node + 2; }

    // Helper function to calculate the middle index
    int mid(int l, int r) { return l + (r - l) / 2; }

    // Function to build the segment tree
    void build(int node, int start, int end)
    {
        // If the current node represents a single element,
        // store it in the tree
        if (start == end) {
            tree[node] = arr[start];
            return;
        }
        // Calculate the middle index
        int m = mid(start, end);
        // Recursively build the left and right children
        build(left(node), start, m);
        build(right(node), m + 1, end);

//write custom tree build implementation for parent from child here
        tree[node]
            = tree[left(node)]+ tree[right(node)];
    }

    // Function to update the value at a specific index in
    // the segment tree
    void update(int node, int start, int end, int idx,
                T val)
    {
        // If the current node represents a single element,
        // update it
        if (start == end) {
            arr[idx] = val;
            tree[node] = val;
            return;
        }
        // Calculate the middle index
        int m = mid(start, end);
        // Recursively update the left or right child
        if (idx <= m)
            update(left(node), start, m, idx, val);
        else
            update(right(node), m + 1, end, idx, val);
        // same build logic as build()
        tree[node]
            = tree[left(node)]+ tree[right(node)];
    }

    // Function to query the minimum value in a given range
    T query(int node, int start, int end, int l, int r)
    {   //note that start and end and l and r correspond to the original array
        // If the current node's range is completely outside
        // the query range
        if (r < start || end < l)
            return 0;
        // If the current node's range is completely inside
        // the query range
        if (l <= start && end <= r)
            return tree[node];
        // Calculate the middle index
        int m = mid(start, end);
        // Recursively query the left and right children and
        // combine the results
        T left_min = query(left(node), start, m, l, r);
        T right_min = query(right(node), m + 1, end, l, r);
//do something lol with the data as before
        return left_min + right_min;
    }

public:
    // Constructor to initialize the segment tree with the
    // input array
    SegmentTree(const vector<T>& a)
        : arr(a)
        , n(a.size())
    {
        // Resize the tree to accommodate the segment tree
        // nodes
        tree.resize(4 * n);
        // Build the segment tree
        build(0, 0, n - 1);
    }

    // Public function to update the value at a specific
    // index
    void update(int idx, T val)
    {
        update(0, 0, n - 1, idx, val);
    }

    // Public function to query the minimum value in a given
    // range
    T query(int l, int r)
    {
        return query(0, 0, n - 1, l, r);
    }
};



int32_t main(){
	ios_base::sync_with_stdio(0);cin.tie(0);
	
	//permutation precalc

	
	int n; cin>>n;
	vector<int> perm(n+1);
	perm[0] = 1;
	for(int x = 1; x <= n; ++x){
		perm[x] = ( perm[x-1]*x )% mod;
	}
	vector<int> v(n);
	vector<int> ttt(n);
	for(int x = 0; x < n; ++x){
		int a; cin>>a;
		v[x] = a;
		ttt[x] = a;
	}
	sort(ttt.begin(),ttt.end());

	vector<int> im(n);
	for(int x = 0; x < n; ++x){
		im[x] = lower_bound(ttt.begin(),ttt.end(),v[x]) - ttt.begin();
	}

    vector<int> arr(n,1);
    SegmentTree<int> st(arr);

	int ans = 0;
	for(int x = 0; x < n; ++x){
		int idx = im[x] - 1;
		if(idx < 0){
		st.update(idx+1,0);
		continue;
		}
		//cerr<<idx<<' ';
		int c = st.query(0,idx);
		st.update(idx+1,0);
		//cerr<<c<<'\n';
		ans += (c*perm[n-x-1])%mod;
		ans%=mod;
	}
	cout<<(ans+1)%mod;
	
	
	return 0;
}