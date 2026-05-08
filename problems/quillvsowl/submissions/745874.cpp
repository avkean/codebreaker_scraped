#include <bits/stdc++.h>
using namespace std;
typedef int ll;
#define l(a, b, i) for (ll i = a; i < b; i++)
#define rl(a, b, i) for (ll i = a; i >= b; i--)
#define vpair vector<pair<ll, ll>>
#define inf LLONG_MAX
#define ninf LLONG_MIN

const int MAX_N = 10000001;
int N, M, K, H, L; 
pair<ll, ll> hh[MAX_N];
ll owl[MAX_N];
bool curled[MAX_N];

inline void read(int& x) {
    x = 0;
    char ch = getchar_unlocked();
    while (ch < '0' || ch > '9') ch = getchar_unlocked();
    while (ch >= '0' && ch <= '9' ) {
        x = (x << 3) + (x << 1) + (ch & 15);
        ch = getchar_unlocked();
    }
}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    read(N); read(M); read(K); read(H); read(L); 
    // no. of Hedgehogs >> no. of Owls >> constant >> no. of curled-up Hedgehogs >> conditional constant

    l(1, N+1, i) {
        read(hh[i].first);
        hh[i].second = 0;
    }
    l(1, M+1, i) read(owl[i]);
    l(1, H+1, i) {
        ll x; read(x);
        curled[x] = true;
    }

    ll l = 1, r = 1;
    l(1, N+1, i) {
        ll pos = hh[i].first;
        
        while (l <= M && owl[l] + K < pos) l++; // chỉnh l pointer đến khi con owl[l] có thể ăn được con hh này
        while (r <= M && owl[r] - K <= pos) r++; // same, chỉnh r đến khi con owl[r] là con owl đầu tiên KHÔNG ăn được con hh này 
                                                 // (aka, con owl[r-1] thì ăn được con hh này, còn owl[r] thì không :D)
        hh[i].second = r - l;
    }

    ll eaten = 0;
    l(1, N+1, i) {
        if (curled[i]) {
            if (hh[i].second > L) eaten++;
        }
        else {
            if (hh[i].second > 0) eaten++;
        }
    }

    printf("%d", eaten);
}

/*
    Main idea: 
        1. [Xử lý input]
            a) Hedgehogs: Dùng vector<pair<ll, ll>> để store {pos, no. of owl that wanna it eat}
            b) Owl: Dùng vector<ll> bthg thui
            c) Curled: Dùng vector<bool> để lát check xem con nào curled con nào không
        
        2. [Two pointer]
            a) Iterate hết qua các con hedgehogs để xem với mỗi con hh[i] thì có bao nhiêu owl đang nhăm nhe :D
            b) Dùng l r as index của owl. owl[l] là owl có pos nhỏ nhất mà có thể ăn được hh[i], whereas owl[r] là owl có pos nhỏ nhất mà KHÔNG ăn được hh[i]
                => Số owl đang nhăm nhe con hh[i] là r - l :D
            c) Update l r mỗi lần iterate cho đến khi valid. Validity của owl[j] để ăn được hh[i] là owl[j] - K <= hh[i].first <= owl[j] + K
*/
