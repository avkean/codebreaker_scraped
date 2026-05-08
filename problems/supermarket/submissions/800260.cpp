// I had a bad habit
// Of missing lovers past
// My brother used to call it
// 'Eating out of the trash'
// It's never gonna last
// I thought my house was haunted
// I used to live with ghosts
// And all the perfect couples
// Said, "When you know you know."
// And, "When you don't you don't."
// And all of the foes and all of the friends
// Have seen it before, they'll see it again
// Life is a song, it ends when it ends
// I was wrong
// But my Mama told me
// It's alright
// You were dancing through the lightning strikes
// Sleepless in the onyx night
// But now the sky is opalite
// Oh oh oh oh, oh my Lord
// Never made no one like you before
// You had to make your own sunshine
// But now the sky is opalite
// Oh oh oh oh oh
// You couldn't understand it
// Why you felt alone
// You were in it for real
// She was in her phone
// And you were just a pose
// And don't we try to love love
// We give it all we got (we give it all we got)
// You finally left the table
// And what a simple thought
// You're starving til you're not
// And all of the foes and all of the friends
// Have messed up before, they'll mess up again
// Life is a song, it ends when it ends
// You move on
// And that's when I told you
// It's alright
// You were dancing through the lightning strikes
// Sleepless in the onyx night
// But now the sky is opalite
// Oh oh oh oh, oh my Lord
// Never met no one like you before
// You had to make your own sunshine
// But now the sky is opalite
// Oh oh oh oh oh
// This is just
// A storm inside a teacup
// But shelter here with me, my love
// Thunder like a drum
// This life will beat you up, up, up, up
// This is just a temporary speed bump
// But failure brings you freedom
// And I can bring you love, love, love, love, love
// Don't you sweat it, baby
// It's alright
// You were dancing through the lightning strikes
// Sleepless in the onyx night
// But now the sky is opalite
// Oh oh oh oh, oh my Lord
// Never made no one like you before, no
// You had to make your own sunshine
// But now the sky is opalite
// Oh oh oh oh oh
#include <bits/stdc++.h>
using namespace std;
#define fi first
#define se second
#define pb push_back
#define MP make_pair
#define inf 0x3f3f3f3f
#define pi pair<long long int,long long int>
#define gcd(x,y) __gcd( x, y)
#define ALL(x) x.begin(),x.end()
#define pll pair<long long,long long>
#define debug(x) cerr<<#x<<':'<<x<<endl
#define rep(x,start,end) for(auto x=(start)-((start)>(end));x!=(end)-((start)>(end));((start)<(end)?x++:x--))
#define pub push_back
#define pob pop_back
#define puf push_front
#define pof pop_front
#define lb lower_bound
#define ub upper_bound
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
#define INTMAX 2147483647
#define INT_MAX LONG_LONG_MAX
#define int long long
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
typedef tree<int,null_type,less<int>,rb_tree_tag,tree_order_statistics_node_update> ordered_set;
typedef tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update> ordered_multiset; //upper_bound and lower_bound swap functions in multi
typedef tree<ll,null_type,less<ll>,rb_tree_tag,tree_order_statistics_node_update> ordered_set_ll;
typedef tree<ll, null_type, less_equal<ll>, rb_tree_tag, tree_order_statistics_node_update> ordered_multiset_ll;
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
template<class K,class V> using ht = gp_hash_table<K,V,hash<K>,equal_to<K>,direct_mask_range_hashing<>,linear_probe_fn<>,hash_standard_resize_policy<hash_exponential_size_policy<>,hash_load_check_resize_trigger<>,true>>;
// scem unordered_map and unordered_set, to use umap use ht<ll,ll>, emplace doesnt exist so use .insert(), .reserve() is .resize(),  to declare uset is ht<ll,null_type>, all other operations are same as regular

const int dx[] = {-1, -1, 0, 1, 1, 1, 0, -1}; //to do 4dir skip every odd index
const int dy[] = {0, 1, 1, 1, 0, -1, -1, -1}; //to do 4dir skip every odd index

void solve() {
    int n, x;
    if (!(cin >> n >> x)) return;
    vector<int> pd(n + 1);
    pd[0] = 0;
    for (int i = 1; i <= n; ++i) {
        cin >> pd[i]; pd[i] += pd[i - 1];
    }
    vector<int> pw(n + 1); pw[0] = 0;
    for (int i = 1; i <= n; ++i) {
        cin >> pw[i]; pw[i] += pw[i - 1];
    }
    vector<int> q(n + 1);
    int h = 0, t = -1, ans = 0;
    q[++t] = 0;
    for (int i = 1; i <= n; ++i) {
        int limit = pw[i] - x;
        while (h <= t && pw[q[h]] < limit) h++;
        if (h <= t) ans = max(ans, pd[i] - pd[q[h]]);
        while (h <= t && pd[q[t]] >= pd[i]) t--;
        q[++t] = i;
    }
    cout << ans << "\n";
}


signed main() {
ios_base::sync_with_stdio(false);cin.tie(NULL);
  ll tc=1;
  //cin >> tc;
  for (ll q = 0; q < tc; q++) {solve();}
}