#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

typedef long long ll;
typedef long double ld;
typedef pair<int,int> pi;
typedef tuple<int,int,int> ti;
typedef tuple<int,int,int,int> qi;
typedef pair<ll,ll> pl;
typedef tuple<ll,ll,ll> tl;
typedef tuple<ll,ll,ll,ll> ql;

template<typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

template<typename T>
using ordered_multiset = tree<T, null_type, less_equal<T>, rb_tree_tag, tree_order_statistics_node_update>;

const ll INF = 1000000000000000000ll;
const ll MOD = 998244353ll;
const int BUCKET_SIZE = 244;

int landmarks, memories, mind_states, queries;
int memories_in_landmark[100005], memories_in_mind_state[100005], mind_state_by_memories[100005];
int x[100005], y[100005], z[100005];
int subtree_size[100005], depth[100005], parent[100005];
int heavy_child[100005], branch_root[100005], counter, visit_order[100005];
vector<int> adj[100005];

struct HLD_Node
{
	int s, e, m, v;
	HLD_Node *left, *right;
	
	HLD_Node(int _s, int _e)
	{
		s = _s;
		e = _e;
		m = (s + e) / 2;
		v = 0;
		
		if (s != e)
		{
			left = new HLD_Node(s, m);
			right = new HLD_Node(m+1, e);
		}
	}
	
	void update(int p, int nv)
	{
		if (s == e)
		{
			v = nv;
		}
		
		else
		{
			if (p <= m) left->update(p, nv);
			else right->update(p, nv);
			v = left->v | right->v;
		}
	}
	
	int query(int l, int r)
	{
		if (r < s || e < l) return 0;
		else if (l <= s && e <= r) return v;
		else return (left->query(l, r) | right->query(l, r));
	}
} *root;

void input()
{
	cin >> landmarks >> memories >> mind_states >> queries;
	
	for (int i = 0; i < landmarks - 1; i++)
	{
		int a, b;
		cin >> a >> b;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}
	
	for (int i = 0; i < landmarks; i++)
	{
		int l;
		cin >> l;
		memories_in_landmark[i] = 0;
		
		for (int j = 0; j < l; j++)
		{
			int m;
			cin >> m;
			memories_in_landmark[i] |= (1 << m);
		}
	}
	
	for (int i = 0; i < mind_states; i++)
	{
		int l;
		cin >> l;
		memories_in_mind_state[i] = 0;
		
		for (int j = 0; j < l; j++)
		{
			int m;
			cin >> m;
			memories_in_mind_state[i] |= (1 << m);
		}
	}
	
	for (int i = 0; i < queries; i++)
	{
		cin >> x[i] >> y[i] >> z[i];
	}
}

void init_dfs(int c, int p, int d)
{
	subtree_size[c] = 1;
	parent[c] = p;
	depth[c] = d;
	
	for (int s : adj[c])
	{
		if (s == p) continue;
		init_dfs(s, c, d+1);
		subtree_size[c] += subtree_size[s];
	}
}

void hld_dfs(int c, int p, int r)
{
	heavy_child[c] = -1;
	branch_root[c] = r;
	visit_order[c] = counter++;
	int heavy_child_weight = -1;
	
	for (int s : adj[c])
	{
		if (s == p) continue;
		if (subtree_size[s] > heavy_child_weight)
		{
			heavy_child[c] = s;
			heavy_child_weight = subtree_size[s];
		}
	}
	
	if (heavy_child[c] != -1)
		hld_dfs(heavy_child[c], c, r);
	
	for (int s : adj[c])
	{
		if (s == p || s == heavy_child[c]) continue;
		hld_dfs(s, c, s);
	}
}

void build_hld()
{
	init_dfs(0, 0, 0);
	counter = 0;
	hld_dfs(0, 0, 0);
	root = new HLD_Node(0, landmarks - 1);
	for (int i = 0; i < landmarks; i++)
		root->update(visit_order[i], memories_in_landmark[i]);
}

int get_memories_on_path(int u, int v)
{	
	int available_memories = 0;
	
	while (branch_root[u] != branch_root[v])
	{
		if (depth[branch_root[u]] < depth[branch_root[v]]) swap(u, v);
		available_memories |= root->query(visit_order[branch_root[u]], visit_order[u]);
		u = parent[branch_root[u]];
	}
	
	if (visit_order[u] > visit_order[v]) swap(u, v);
	available_memories |= root->query(visit_order[u], visit_order[v]);
	
	return available_memories;
}

void recurse_mind_state_by_memories(int available_memories, int mind_state)
{
	if (mind_state_by_memories[available_memories] != -1) return;
	mind_state_by_memories[available_memories] = mind_state;
	
	for (int b = 0; b < memories; b++)
	{
		if ((available_memories & (1 << b)) == 0)
			recurse_mind_state_by_memories(available_memories | (1 << b), mind_state);
	}
}

void build_mind_state_by_memories()
{
	memset(mind_state_by_memories, -1, sizeof mind_state_by_memories);
	
	for (int i = 0; i < mind_states; i++)
		recurse_mind_state_by_memories(memories_in_mind_state[i], i);
}

int trip_query(int u, int v)
{
	int available_memories = get_memories_on_path(u, v);
	return mind_state_by_memories[available_memories];
}

void flip_update(int landmark, int memory)
{
	memories_in_landmark[landmark] ^= (1 << memory);
	root->update(visit_order[landmark], memories_in_landmark[landmark]);
}

void run_queries()
{
	for (int i = 0; i < queries; i++)
	{
		if (x[i] == 0) cout << trip_query(y[i], z[i]) << "\n";
		else flip_update(y[i], z[i]);
	}
}

int main()
{
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	
	input();
	build_hld();
	build_mind_state_by_memories();
	run_queries();
	
	return 0;
}


