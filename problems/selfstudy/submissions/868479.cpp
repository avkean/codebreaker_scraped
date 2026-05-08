#include<bits/stdc++.h>
using namespace std;
typedef __int128_t ll;
typedef unsigned long long ull;
#define l(a, b, i) for (ll i = a; i < b; i++)
#define rl(a, b, i) for (ll i = a; i >= b; i--)
#define vpair vector<pair<ll, ll>>
#define inf LLONG_MAX
#define ninf LLONG_MIN

bool meow(ull X, ull N, ull M, vector<ull> &vecA, vector<ull> &vecB) {
    ll maxtotal = N * M; // tổng số lessons accross các môn
    ll cnt = 0; // nếu lát cnt > maxtotal thì false

    l(1, N + 1, i) {
        //ll cur = 0; // cur knowledge of this subject
        bool pon; // môn này có đi học k, hay pon :D
        if (vecB[i] >= vecA[i]) pon = true;
        else pon = false;

        if (pon) {
            ll days = (X + vecB[i] - 1) / vecB[i];
            cnt += days;
        }

        else if (!pon) {
            ll schooldays = (X + vecA[i] - 1) / vecA[i];

            if (schooldays > M) {
                ll days = M;
                ll left = X - (M * vecA[i]);
                ll homedays = (left + vecB[i] - 1) / vecB[i];
                days += homedays;
                cnt += days;
            }

            else cnt += schooldays;
        }
    }

    return (cnt <= maxtotal);
}

int main() {
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);

    //freopen("01-14.txt", "r", stdin);
    //freopen("selfstudy.out", "w", stdout);

    ull N, M; cin >> N >> M; vector<ull> vecA(N + 1, 0), vecB(N + 1, 0);
    l(1, N + 1, i) cin >> vecA[i];
    l(1, N + 1, i) cin >> vecB[i];

    ull lo = 1, hi = 1e18, ans = -1;
    while (lo <= hi) {
        ull mid = (lo + hi) / 2;

        if (meow(mid, N, M, vecA, vecB)) {
            ans = mid;
            lo = mid + 1;
        }
        else hi = mid - 1;
    }

    cout << ans;
    
}

// Main idea: BSTA the min knowledge. 

/*
    1. Với mọi môn, chỉ đi lớp học nếu nó có tác dụng hơn tự học (vecA[i] > vecB[i]), else, pon, học nhà
    2. Nếu môn nào đi lớp học, chỉ được học max M buổi, còn sau M buổi mà vẫn chưa đạt min knowledge, phải học nhà
*/
