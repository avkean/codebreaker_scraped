#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
#define pii pair<ll, ll>
#define fi first
#define se second
#define elif else if
#define show(x) cout<<#x<<" is "<<x<<"\n";
#define show2(x,y) cout<<#x<<" is "<<x<<" "<<#y<<" is "<<y<<"\n";
#define show3(x,y,z) cout<<#x<<" is "<<x<<" "<<#y<<" is "<<y<<" "<<#z<<" is "<<z<<"\n";
#define showarr(x) cout<<#x<<": ";for(auto &i:x)cout<<i<<" ";cout<<"\n";
typedef long long ll;
typedef unsigned long long ull;

inline ll read(){
    ll x=0,f=1;char ch=getchar();
    while(!isdigit(ch))f=(ch=='-')?-1:1,ch=getchar();
    while(isdigit(ch))x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
    return x*f;
}

vector<ll> normalise(vector<ll> orivect) {
    vector<pair<ll, ll>> pairedvect(orivect.size());
    for (ll i = 0; i < pairedvect.size(); i++) {
        pairedvect[i] = mp(orivect[i], i);
    }
    sort(pairedvect.begin(), pairedvect.end());
    ll cnt = 0, las = pairedvect[0].fi;
    vector<ll> ansvect(orivect.size());
    for (ll i = 0; i < pairedvect.size(); i++) {
        if (las < pairedvect[i].fi) {
            las = pairedvect[i].fi;
            cnt++;
        }
        ansvect[pairedvect[i].se] = cnt;
    }
    return ansvect;
}

struct node {
	ll s, e, m, val, lazy;
	node *l, *r;
	
	node(ll S, ll E){
		s = S, e = E, m = (s+e)/2;
		val=0; lazy=0;
		l=nullptr; r=nullptr;
	}

	void prop(){
		if (s < e) {
			if (l == nullptr) {
				l = new node(s, m);
			}
			if (r == nullptr) {
				r = new node(m+1, e);
			}
			if (lazy != 0) {
                l->lazy += lazy;
                r->lazy += lazy;
                l->val += lazy*(m-s+1);
                r->val += lazy*(e-m);
				lazy = 0;
			}
		}
	}

	void up(ll left, ll right, ll nv){
		if (left <= s && e <= right) {
			val += nv*(e-s+1);
			lazy += nv;
			return;
		} else if (right < s || e < left) {
			return;
		} else {
			prop();
			l->up(left, right, nv);
			r->up(left, right, nv);
            val = l->val+r->val;
		}
	}

	ll query(ll left, ll right){
		if (left <= s && e <= right) {
			return val;
		} else if (right < s || e < left) {
			return 0;
		} else {
			prop();
			return (l->query(left, right) + r->query(left, right));
		}
	}

    void printtree(vector<ll>& myvect) {
        if (s == e) {
            myvect[s] = val;
        } else {
            prop();
            l->printtree(myvect);
            r->printtree(myvect);
        }
    }
};

struct buildlca {
    // graph -> depth, children, lca map
    vector<vector<ll>> g_lca, g_konek;
    vector<ll> g_dep;
    ll g_maxdep, g_max_lca;

    buildlca(ll g_node_count, const vector<ll>& g_par) {
        g_konek.resize(g_node_count); g_lca.resize(g_node_count); g_dep.resize(g_node_count);

        for (ll i = 0; i < g_node_count; i++) if (g_par[i] != -1) g_konek[g_par[i]].pb(i);
        
        g_maxdep = 0;
        auto g_dfs_dep = [&](auto self, ll g_curnode, ll g_curdep) -> void {
            g_dep[g_curnode] = g_curdep;
            g_maxdep = max(g_maxdep, g_curdep);
            for (ll i = 0; i < g_konek[g_curnode].size(); i++) self(self, g_konek[g_curnode][i], g_curdep+1);
        };
        g_dfs_dep(g_dfs_dep, 0, 0);
        g_max_lca = ceil(log2(g_maxdep+1));
        if (g_max_lca <= 1) g_max_lca = 1;

        auto g_conduct_lca = [&](ll g_curnode) {
            g_lca[g_curnode].resize(g_max_lca, -1);
            g_lca[g_curnode][0] = g_par[g_curnode];
            for (ll i = 1; i < g_max_lca; i++) {
                if (g_lca[g_curnode][i-1] == -1) return;
                g_lca[g_curnode][i] = g_lca[g_lca[g_curnode][i-1]][i-1];
            }
        };
        auto g_dfs_lca = [&](auto self, ll g_curnode) -> void {
            g_conduct_lca(g_curnode);
            for (ll i = 0; i < g_konek[g_curnode].size(); i++) self(self, g_konek[g_curnode][i]);
        };

        g_dfs_lca(g_dfs_lca, 0);
        // for (ll i = 0; i < g_node_count; i++) {
        //     showarr(g_lca[i]);
        // }
    }
};

struct buildsize {
    // graph -> size map
    vector<ll> g_size;

    buildsize(ll g_node_count, const vector<vector<ll>>& g_konek) {
        g_size.resize(g_node_count);

        auto g_dfs_size = [&](auto self, ll g_curnode, ll g_curdep) -> void {
            g_size[g_curnode] = 1;
            for (ll i = 0; i < g_konek[g_curnode].size(); i++) {
                self(self, g_konek[g_curnode][i], g_curdep+1);
                g_size[g_curnode] += g_size[g_konek[g_curnode][i]];
            }
        };
        g_dfs_size(g_dfs_size, 0, 0);
    }
};

struct buildhld {
    // graph -> depth, children, lca map
    ll g_node_count;
    buildlca* hldlca;
    buildsize* hld_b_size;
    vector<vector<ll>> g_konek, g_lca;
    vector<ll> g_renum, g_par_renum, g_dep_renum, g_renum_next_sibling;
    vector<ll> g_rev_renum;
    vector<ll> g_hldhead, g_hldhead_renum, g_size, g_hldchild, g_dep;
    vector<ll> g_arr_renum;
    ll g_max_lca;
    node* hld_segtree;

    buildhld(ll g_node_count, const vector<ll>& g_par) {
        this->g_node_count = g_node_count;
        g_renum.resize(g_node_count); g_par_renum.resize(g_node_count); g_dep_renum.resize(g_node_count);
            g_hldhead_renum.resize(g_node_count); g_renum_next_sibling.resize(g_node_count);
        g_rev_renum.resize(g_node_count);
        g_hldhead.resize(g_node_count); g_hldchild.resize(g_node_count);
        g_arr_renum.resize(g_node_count, 0);
        hld_segtree = new node(0, g_node_count-1);
        hldlca = new buildlca(g_node_count, g_par);
        g_max_lca = hldlca->g_max_lca;
        g_konek = hldlca->g_konek;
        g_dep = hldlca->g_dep;
        g_lca = hldlca->g_lca;
        hld_b_size = new buildsize(g_node_count, g_konek);
        g_size = hld_b_size->g_size;
        
        ll temprenum = 0;
        auto g_dfs_hld = [&](auto self, ll g_curnode, ll g_curhldhead) -> void {
            g_renum[g_curnode] = temprenum;
            g_rev_renum[temprenum] = g_curnode;
            temprenum++;
            g_dep_renum[g_renum[g_curnode]] = g_dep[g_curnode];
            if (g_par[g_curnode] == -1) g_par_renum[g_renum[g_curnode]] = -1;
            else g_par_renum[g_renum[g_curnode]] = g_renum[g_par[g_curnode]];
            g_hldhead[g_curnode] = g_curhldhead;
            g_hldhead_renum[g_renum[g_curnode]] = g_renum[g_curhldhead];
            g_hldchild[g_curnode] = -1;
            for (ll i = 0; i < g_konek[g_curnode].size(); i++) {
                if (g_size[g_konek[g_curnode][i]] >= g_size[g_curnode]/2) {
                    g_hldchild[g_curnode] = g_konek[g_curnode][i];
                    self(self, g_konek[g_curnode][i], g_curhldhead);
                    break;
                }
            }
            for (ll i = 0; i < g_konek[g_curnode].size(); i++)
                if (g_konek[g_curnode][i] != g_hldchild[g_curnode])
                    self(self, g_konek[g_curnode][i], g_konek[g_curnode][i]);
            g_renum_next_sibling[g_renum[g_curnode]] = temprenum;
        };
        g_dfs_hld(g_dfs_hld, 0, 0);
    }
    
    void up_path_renum(ll node_to_renum, ll node_fro_renum, ll nv) {
        while (g_hldhead_renum[node_to_renum] != g_hldhead_renum[node_fro_renum]) {
            if (g_dep_renum[g_hldhead_renum[node_to_renum]] < g_dep_renum[g_hldhead_renum[node_fro_renum]]) {
                swap(node_to_renum, node_fro_renum);
            }
            hld_segtree->up(g_hldhead_renum[node_to_renum], node_to_renum, nv);
            node_to_renum = g_par_renum[g_hldhead_renum[node_to_renum]];
        }
        if (node_to_renum > node_fro_renum) swap(node_to_renum, node_fro_renum);
        // show3(node_to_renum, node_fro_renum, nv);
        hld_segtree->up(node_to_renum, node_fro_renum, nv);
    }
    
    void up_path(ll node_to, ll node_fro, ll nv) {
        up_path_renum(g_renum[node_to], g_renum[node_fro], nv);
    }
    
    ll query_path_renum(ll node_to_renum, ll node_fro_renum) {
        ll tempans = 0;
        while (g_hldhead_renum[node_to_renum] != g_hldhead_renum[node_fro_renum]) {
            if (g_dep_renum[g_hldhead_renum[node_to_renum]] < g_dep_renum[g_hldhead_renum[node_fro_renum]]) {
                swap(node_to_renum, node_fro_renum);
            }
            tempans += hld_segtree->query(g_hldhead_renum[node_to_renum], node_to_renum);
            node_to_renum = g_par_renum[g_hldhead_renum[node_to_renum]];
            // show2(g_hldhead_renum[node_to_renum], node_to_renum);
        }
        // show2(node_to_renum, node_fro_renum);
        if (node_to_renum > node_fro_renum) swap(node_to_renum, node_fro_renum);
        tempans += hld_segtree->query(node_to_renum, node_fro_renum);
        return tempans;
    }
    
    ll query_path(ll node_to, ll node_fro) {
        return query_path_renum(g_renum[node_to], g_renum[node_fro]);
    }
    
    void up_subtree_renum(ll subtree_node_renum, ll custroot_node_renum, ll nv) {
        // if (custroot_node_renum == 0) {
        //     hld_segtree->up(custroot_node_renum, g_renum_next_sibling[custroot_node_renum]-1, nv);
        //     return;
        // }
        if (subtree_node_renum == custroot_node_renum) {
            hld_segtree->up(0, g_node_count-1, nv);
            return;
        }
        if (subtree_node_renum < custroot_node_renum && custroot_node_renum < g_renum_next_sibling[subtree_node_renum]) {
            // root is inside the subtree (outwards)
            ll depdiff = g_dep_renum[custroot_node_renum] - g_dep_renum[subtree_node_renum];
            ll tempnode = g_rev_renum[custroot_node_renum];
            ll goupby = depdiff-1;
            ll temp = 1;
            for (ll i = 0; i < g_max_lca; i++) {
                if (temp & goupby) {
                    tempnode = g_lca[tempnode][i];
                }
                temp <<= 1;
            }
            ll excl_subtree_renum = g_renum[tempnode];
            hld_segtree->up(0, g_node_count-1, nv);
            hld_segtree->up(excl_subtree_renum, g_renum_next_sibling[excl_subtree_renum]-1, -nv);
        } else {
            // root is not in subtree
            hld_segtree->up(subtree_node_renum, g_renum_next_sibling[subtree_node_renum]-1, nv);
        }
    }
    
    void up_subtree(ll subtree_node, ll custroot_node, ll nv) {
        up_subtree_renum(g_renum[subtree_node], g_renum[custroot_node], nv);
    }
    
    ll query_subtree_renum(ll subtree_node_renum, ll custroot_node_renum) {
        // if (custroot_node_renum == 0) {
        //     hld_segtree->up(custroot_node_renum, g_renum_next_sibling[custroot_node_renum]-1, nv);
        //     return;
        // }
        if (subtree_node_renum == custroot_node_renum) {
            return hld_segtree->query(0, g_node_count-1);
        }
        if (subtree_node_renum < custroot_node_renum && custroot_node_renum < g_renum_next_sibling[subtree_node_renum]) {
            // root is inside the subtree (outwards)
            ll depdiff = g_dep_renum[custroot_node_renum] - g_dep_renum[subtree_node_renum];
            ll tempnode = g_rev_renum[custroot_node_renum];
            ll goupby = depdiff-1;
            ll temp = 1;
            for (ll i = 0; i < g_max_lca; i++) {
                if (temp & goupby) {
                    tempnode = g_lca[tempnode][i];
                }
                temp <<= 1;
            }
            ll excl_subtree_renum = g_renum[tempnode];
            return hld_segtree->query(0, g_node_count-1) - hld_segtree->query(excl_subtree_renum, g_renum_next_sibling[excl_subtree_renum]-1);
        } else {
            // root is not in subtree
            return hld_segtree->query(subtree_node_renum, g_renum_next_sibling[subtree_node_renum]-1);
        }
    }
    
    ll query_subtree(ll subtree_node, ll custroot_node) {
        return query_subtree_renum(g_renum[subtree_node], g_renum[custroot_node]);
    }
};

ll n, m, q, curroot, u, v, k;
vector<ll> arr, par, hldref;

vector<vector<ll>> lca, konek;
vector<ll> dep;
    // vector<ll> tempvect;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n;
    curroot = 0;
    arr.resize(n); par.resize(n, -1); hldref.resize(n);
    for (ll i = 0; i < n; i++) cin >> arr[i];
    for (ll i = 1; i < n; i++) { cin >> par[i]; par[i]--; }
    // buildlca* mylca = new buildlca(n, par);
    // lca = mylca->g_lca;
    // dep = mylca->g_dep;
    // konek = mylca->g_konek;
    buildhld* myhld = new buildhld(n, par);
    for (ll i = 0; i < n; i++) myhld->up_path(i, i, arr[i]);
        // tempvect.resize(n);
        // myhld->hld_segtree->printtree(tempvect);
        // showarr(tempvect);
    // showarr(myhld->g_hldhead);
    // showarr(myhld->g_renum);
    // show("adsdsadsa");
    cin >> m;
    for (ll i = 0; i < m; i++) {
        cin >> q;
        if (q == 1) {
            cin >> u;
            u--;
            curroot = u;
        } elif (q == 2) {
            cin >> u >> v >> k;
            u--; v--;
            myhld->up_path(u, v, k);
        } elif (q == 3) {
            cin >> u >> k;
            u--;
            myhld->up_subtree(u, curroot, k);
        } elif (q == 4) {
            cin >> u >> v;
            u--; v--;
            cout << myhld->query_path(u, v) << "\n";
        } elif (q == 5) {
            cin >> u;
            u--;
            cout << myhld->query_subtree(u, curroot) << "\n";
        }
            // myhld->hld_segtree->printtree(tempvect);
            // showarr(tempvect);
    }
}

/*
- Use getline(cin, [string var]); to grab the ENTIRE string because it is safer
- "typedef" to shorten data types, ex long long -> ll
- #define to change commands
- __LINE__ shows the line of code it's currently running
- #v shows the name of the variable itself
- vector<data_type> variable_name(n, x) creates a vector of size n, all containing value x
- stable_partition(l, r, f) means that from iterator l to r, a function f will be executed. {a<ll>, b<ll>}.
* If f's value if true, the value of iterator relocated to a. else go to b. replaces the value of iterator from l to r.
- LLONG_MAX is max of long long

RUNNING INTERACTIVE PROBLEMS:
- Modes:
- In terminal:
|-- "cd [folder_name]" to transverse
|-- g++ [headerfiles] [funct files] [grader file]
|-- ./[exec file created]
- In geany (move ANY unused code in other folder out of the layer (go to the directory below, above, or its siblings)):
|-- Change `g++ -Wall -o "%e" "%f"` to `g++ -Wall -o "%e" "*.cpp"`
- In VS Code (edit tasks.json):
|-- change """-g "${file}",""" to """-g "${fileDirname}\\*.cpp","""

GCC 15.2.0 DEPENDENCY BUG (my case: Geany using gcc of MINGW MSYS2)
- "The procedure entry point clock_gettime64 could not be located in the dynamic link library": known bug in GCC 15.1.0 and 15.2.0
- Solution — Copying DLLs
- Copy dlls from "bin" to "lib\gcc\x86_64-w64-mingw32\15.2.0\":
cd C:\msys64\ucrt64\bin
copy *.dll C:\msys64\ucrt64\lib\gcc\x86_64-w64-mingw32\15.2.0\
- Article: https://medium.com/@chandanarajiv01/solved-c-code-not-compiling-in-vs-code-clock-gettime64-entry-point-not-found-error-gcc-15-2-0-b98ad83f42a2
*/
