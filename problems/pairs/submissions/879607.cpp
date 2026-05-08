//solution with two pointer, only for positive tho, i think it should be feasible with negatives
// #pragma GC optimize("03,unroll-loops")
// #pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define maxn 200007
#define inf LLONG_MAX/20
#define pi pair<int, int>
#define mp make_pair
#define input1() int t; cin >> t; while(t--) solve()
#define input2() solve()
#define mod 1000000007
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

/*
initial solution, i created two vectors for positive and negative elements
then i considered:
- positive x positive
- negative x negative
- positive x negative
- negative x positive
but actually it's wrong, or at least my implementation is wrong
correct solution is:
we bsearch and loop through like normal, but there are 3 cases each
- when a[i] > 0:
    + we use another pointer to maintain the pointer
    + the ptr points to the largest number where a[i] * a[ptr] is less than mid
    + then the number of possible pos is ptr - i
- when a[i] < 0:
    + the product would decrease as j decreases
    + hence we need to find the first j that a[i] * a[j] <= mid
- when a[j] = 0:
    + a[j] times any number equals zero
    + hence as long as mid >= 0 then we can always add every number we haven't checked into the value *lesser*
    + that's why we add n - i - 1 to lesser when a[j] is 0 and mid >= 0
*/

int n, m;
int a[maxn];

bool check(int mid) {
    int less = 0;
    int track = n - 1;
    for (int i = 0; i < n; i++) {
        if (a[i] < 0) { //when a[i] is negative
            int l = i + 1, r = n - 1;
            int sus = n;
            while (l <= r) {
                int middle = (l + r) / 2;
                if (a[i] * a[middle] <= mid) {
                    sus = middle;
                    r = middle - 1;
                } else {
                    l = middle + 1;
                }
            }
            less += n - sus;
        } else if (a[i] > 0) { // when a[i] is positive
            while (track > i && a[i] * a[track] > mid) {
                track--;
            }
            if (track > i) {
                less += track - i;
            }
        } else { // when a[i] is zero
            if (mid >= 0) {
                less += n - i - 1;
            }
        }
    }
    return less >= m;
}

void solve() {
    cin >> n >> m;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    sort(a, a + n);
    int l = -1e18, r = 1e18;
    int ans = -1;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (check(mid)) {
            ans = mid;
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }
    cout << ans;
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    input2();
    return 0;
}