#include <bits/stdc++.h>
using namespace std;
#define int long long

struct LazySegmentTree {
    int n;
    vector<int> tree;
    vector<int> lazy;
    vector<bool> has_lazy;
    int neutral;

    int merge(int a, int b) {
        return max(a, b); 
    }

    void apply(int node, int start, int end, int val) {
        tree[node] += val; 
        lazy[node] += val;
        has_lazy[node] = true;
    }

    LazySegmentTree(int size, int neutral_element) {
        n = size;
        neutral = neutral_element;
        tree.assign(4 * n, neutral);
        lazy.assign(4 * n, 0);
        has_lazy.assign(4 * n, false);
    }

    void push_down(int node, int start, int end) {
        if (!has_lazy[node]) return;
        
        int mid = (start + end) / 2;
        apply(2 * node, start, mid, lazy[node]);
        apply(2 * node + 1, mid + 1, end, lazy[node]);
        
        lazy[node] = 0;
        has_lazy[node] = false;
    }

    void build(const vector<int>& a, int node, int start, int end) {
        if (start == end) {
            tree[node] = a[start];
        } else {
            int mid = (start + end) / 2;
            build(a, 2 * node, start, mid);
            build(a, 2 * node + 1, mid + 1, end);
            tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
        }
    }

    void build(const vector<int>& a) {
        build(a, 1, 0, n - 1);
    }

    void update(int node, int start, int end, int l, int r, int val) {
        if (r < start || end < l) {
            return;
        }
        if (l <= start && end <= r) {
            apply(node, start, end, val);
            return;
        }
        
        push_down(node, start, end);
        int mid = (start + end) / 2;
        
        update(2 * node, start, mid, l, r, val);
        update(2 * node + 1, mid + 1, end, l, r, val);
        
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    void update(int l, int r, int val) {
        update(1, 0, n - 1, l, r, val);
    }

    int query(int node, int start, int end, int l, int r) {
        if (r < start || end < l) {
            return neutral;
        }
        if (l <= start && end <= r) {
            return tree[node];
        }
        
        push_down(node, start, end);
        int mid = (start + end) / 2;
        
        int p1 = query(2 * node, start, mid, l, r);
        int p2 = query(2 * node + 1, mid + 1, end, l, r);
        
        return merge(p1, p2);
    }

    int query(int l, int r) {
        return query(1, 0, n - 1, l, r);
    }
};

signed main()
{
  int n, m, l, r;
  cin >> n >> m;
  
  vector<pair<int, int>> intervals(n);
  vector<array<int, 3>> robots(n);
  vector<int> points;
  for (int i = 0; i < n; i++)
  {
    cin >> robots[i][1] >> robots[i][2];
    robots[i][0] = robots[i][2] - robots[i][1];
    points.push_back(robots[i][1]);
    points.push_back(robots[i][2]);
  }
  sort(points.begin(), points.end());
  points.erase(unique(points.begin(), points.end()), points.end());
  int N = points.size();
  for (int i = 0; i < n; i++)
  {
    robots[i][1] = lower_bound(points.begin(), points.end(), robots[i][1]) - points.begin();
    robots[i][2] = lower_bound(points.begin(), points.end(), robots[i][2]) - points.begin();
  }
  sort(robots.begin(), robots.end());
  LazySegmentTree tree(N, 0);
  int left = 0, ans = 1e9 + 10;
  for (int right = 0; right < n; right++)
  {
    tree.update(robots[right][1], robots[right][2], 1);
    while (tree.query(0, N - 1) >= m)
    {
      ans = min(ans, robots[right][0] - robots[left][0]);
      tree.update(robots[left][1], robots[left][2], -1);
      left++;
    }
  }
  if (ans == 1e9 + 10)
  {
    cout << -1 << endl;
  }
  else
  {
    cout << ans << endl;
    
  }
}