#include <bits/stdc++.h>
#define f first
#define s second
#define pb push_back
#define mp make_pair
#define lb lower_bound
#define ub upper_bound
#define input(x) scanf("%lld", &x);
#define input2(x, y) scanf("%lld%lld", &x, &y);
#define input3(x, y, z) scanf("%lld%lld%lld", &x, &y, &z);
#define input4(x, y, z, a) scanf("%lld%lld%lld%lld", &x, &y, &z, &a);
#define print(x, y) printf("%lld%c", x, y);
#define show(x) cerr << #x << " is " << x << endl;
#define show2(x,y) cerr << #x << " is " << x << " " << #y << " is " << y << endl;
#define show3(x,y,z) cerr << #x << " is " << x << " " << #y << " is " << y << " " << #z << " is " << z << endl;
#define discretize(x) sort(x.begin(), x.end()); x.erase(unique(x.begin(), x.end()), x.end());
using namespace std;
typedef int ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;

struct Segment {
    ll value;
    ll prev;
    ll next;
};

int main() {
	cin.tie(nullptr);
	cout.tie(nullptr);
	ios::sync_with_stdio(false);
    ll n, k, ans = 0;
    string elect;
    cin >> n >> k >> elect;
    vector<Segment> segments(n + 1);
    vector<bool> ban(n+1, 0);
    priority_queue<pi, vector<pi> , greater<pi> >   pq;
    ll prev = elect[0] - '0';
    if (elect[n - 1] == '1') {
        elect += "0";
    } else {
        elect += "1";
    }
    ll counter = 0;
    ll label = 0;
    ll zero = 0;
    ll one = 0;
    ll head = -1;
    ll tail = -1;

    for (ll i = 0; i <= n; ++i) {
        if (elect[i] - '0' == prev) {
            counter++;
        } else {
            segments[label].value = (elect[i - 1] == '0' ? -counter : counter);
            segments[label].prev = tail;
            segments[label].next = -1;
            if (tail != -1) {
                segments[tail].next = label;
            } else {
                head = label;
            }
            tail = label;
            pq.push({abs(counter), label});
            if (elect[i - 1] == '0') {
                zero++;
            } else {
                one += counter;
            }
            counter = 1;
            prev = elect[i] - '0';
            label++;
        }
    }

    ans = max(ans, min(k - zero, one));

    while (k - zero <= one && zero > 0 && pq.size()) {
        ll ind = pq.top().s; pq.pop();
        if (ban[ind]) continue;
        if (segments[ind].value >= 0 && (segments[ind].prev == -1 || segments[ind].next == -1)) continue; // not useful
        ll counter = segments[ind].value;
        one -= max(0, segments[ind].value);
        if (segments[ind].prev != -1) { // combine left
            ll prev_ind = segments[ind].prev;
            ban[prev_ind] = 1;
            one -= max(0, segments[prev_ind].value);
            counter += segments[prev_ind].value;
            //pq.erase({abs(segments[prev_ind].value), prev_ind});
            if (segments[prev_ind].prev != -1) {
                segments[segments[prev_ind].prev].next = ind;
                segments[ind].prev = segments[prev_ind].prev;
            } else {
                head = ind;
                segments[ind].prev = -1;
            }
        }
        if (segments[ind].next != -1) { // combine right
            ll next_ind = segments[ind].next;
            ban[next_ind] = 1;
            one -= max(0, segments[next_ind].value);
            counter += segments[next_ind].value;
            //pq.erase({abs(segments[next_ind].value), next_ind});
            if (segments[next_ind].next != -1) {
                segments[segments[next_ind].next].prev = ind;
                segments[ind].next = segments[next_ind].next;
            } else {
                tail = ind;
                segments[ind].next = -1;
            }
        }
        one += max(0, counter);
        segments[ind].value = counter;
        pq.push({abs(counter), ind});
        zero--;
        ans = max(ans, min(k - zero, one));
    }
    ans = max(ans, min(k - zero, one));
    cout << ans;

    return 0;
}