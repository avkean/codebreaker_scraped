// ans.cpp 29 Oct 17, 00:33:30 100 0.05 Judging completed in 5.137s on AWS Oregon.
#include <iostream>
#include <algorithm>
using namespace std;

typedef pair<int, int> pi;
int N;
int A, U, B, W, V;
pi L[100005], R[100005]; // Node, Diameter
int PAR[100005], PARVAL[100005];
bool MARKED[100005];

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> N;
    for (int a = 1; a <= N; ++a) {
        cin >> A >> U >> B >> W;
        L[a] = {A, U};
        R[a] = {B, W};
        PAR[A] = PAR[B] = a;
        PARVAL[A] = U;
        PARVAL[B] = W;
    }
    cin >> V;
    long long ans = 1;
    for (; V; V = PAR[V]) {
        MARKED[V] = true;
        if (L[V].first && R[V].first) { // Has both children
            if (MARKED[L[V].first]) { // On left
                ans += max(R[V].second - (L[V].second - ans) - 1, 0LL);
            } else if (MARKED[R[V].first]) { // On right
                ans += max(L[V].second - (R[V].second - ans), 0LL);
            }
        }
        if (V != 1 && PARVAL[V] < ans) {
            ans = -1;
            break;
        }
    }
    if (ans == -1) cout << "-1\n";
    else cout << ans << "\n";
    return 0;
}