#include <iostream>
#include <chrono>
#define int long long
using namespace std;

uint64_t safe_hash(uint64_t x, uint64_t seed) {
    x += 0x9e3779b97f4a7c15 + seed;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
    x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
    return x ^ (x >> 31);
}
inline int readLong() {
    int x=0;char ch = getchar_unlocked();
    while(ch<'0'||ch>'9')ch=getchar_unlocked();
    while(ch>='0'&&ch<='9') {x=(x<<3)+(x<<1)+(ch-'0');ch=getchar_unlocked(); }
    return x;
}

signed main() {
    int n=readLong();
    if(n%2){printf("U");return 0;}
    uint64_t seed = chrono::steady_clock::now().time_since_epoch().count();
    uint64_t X = 0;
    uint64_t A = 0;

    for (int i = 0; i < n; ++i) {
        uint64_t x = (uint64_t)readLong();
        uint64_t y = (uint64_t)readLong();
        uint64_t P=(x << 32)|(y&0xFFFFFFFFLL);
        uint64_t h=safe_hash(P,seed);
        X^=h;
        A^=P;
    }
    if (X==0&&(A==0))printf("A");else printf("U");}