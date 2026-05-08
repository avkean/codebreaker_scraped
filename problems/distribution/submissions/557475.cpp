#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

#define MOD1 1000000007
#define MOD2 998244353
#define fir first
#define sec second
#define pushf push_front
#define pushb push_back
#define popf pop_front
#define popb pop_back
#define mp make_pair
#define all(a) a.begin(), a.end()

#define FOR(i, s, e) for(int i = s; i < e; i++)
#define RFOR(i, s, e) for(int i = e-1; i >= s; i--)
#define REP(i, n) FOR(i, 0, n)
#define RREP(i, n) RFOR(i, 0, n)

typedef long long ll;
typedef pair<int, int> pii;
typedef vector<int> vi;
typedef pair<ll, ll> pll;
typedef vector<ll> vll;
typedef vector<bool> vb;
typedef vector<char> vc;
typedef vector<string> vs;
typedef vector<pii> vpii;
typedef vector<pll> vpll;
typedef vector<vi> vvi;
typedef vector<vll> vvll;
typedef vector<vb> vvb;
typedef vector<vc> vvc;
typedef vector<vpii> vvpii;
typedef vector<vpll> vvpll;
typedef queue<int> qi;
typedef queue<ll> qll;
typedef queue<pii> qpii;
typedef queue<pll> qpll;
typedef deque<int> dqi;
typedef deque<ll> dqll;
typedef deque<pii> dqpii;
typedef deque<pll> dqpll;
#define countbit __builtin_popcountll

int n;
vll arr;
//unordered_map<ll, pii> check;
vector<pair<ll, pii>> check;

void print(int n) {
    int i = 1;
    while (n != 0) {
        if (n & 1) {
            cout << i << ' ';
        }
        n >>= 1;
        i++;
    }
}


void bf1(int i, ll sum, pii mask) {
    if(i == n/2) {
        if(mask.fir != 0 || mask.sec != 0) {
            if(sum == 0) {
                cout << countbit(mask.fir) << endl;
                print(mask.fir);
                cout << endl << countbit(mask.sec) << endl;
                print(mask.sec);
                exit(0);
            }
            //check[sum] = mask;
            check.pushb({sum, mask});
        }
        return;
    }
    mask.fir += (1 << i);
    bf1(i+1, sum+arr[i], mask);
    mask.fir -= (1 << i);
    mask.sec += (1 << i);
    bf1(i+1, sum-arr[i], mask);
    mask.sec -= (1 << i);
    bf1(i+1, sum, mask);
}


void bf2(int i, ll sum, pii mask) {
    if(i == n) {
        if(mask.fir != 0 || mask.sec != 0) {
            if(sum == 0) {
                cout << countbit(mask.fir) << endl;
                print(mask.fir);
                cout << endl << countbit(mask.sec) << endl;
                print(mask.sec);
                exit(0);
            }
            auto it = lower_bound(all(check), mp(sum, mp(0, 0)));
            if(it -> fir == sum) {
                pii ma = it -> sec;
                cout << countbit(ma.fir) + countbit(mask.fir) << endl;
                print(ma.fir);
                print(mask.fir);
                cout << endl << countbit(ma.sec) + countbit(mask.sec) << endl;
                print(ma.sec);
                print(mask.sec);
                exit(0);
            }
        }
        return;
    }
    mask.fir += (1 << i);
    bf2(i+1, sum-arr[i], mask);
    mask.fir -= (1 << i);
    mask.sec += (1 << i);
    bf2(i+1, sum+arr[i], mask);
    mask.sec -= (1 << i);
    bf2(i+1, sum, mask);
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>n;
    n = min(n, 29);
    arr.resize(n);
    REP(i, n) {
        cin>>arr[i];
    }
    bf1(0, 0, {0, 0});
    sort(all(check));
    bf2(n/2, 0, {0, 0});
    cout<<-1;
}