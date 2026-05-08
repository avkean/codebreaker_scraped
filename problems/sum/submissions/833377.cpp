#include <bits/stdc++.h>
using namespace std;

static const int BUFSIZE = 1 << 20;
char buf[BUFSIZE];
int bi = 0, bn = 0;

inline int readInt() {
    int x = 0, c;
    do {
        if (bi >= bn) {
            bn = fread(buf, 1, BUFSIZE, stdin);
            bi = 0;
            if (!bn) return -1;
        }
        c = buf[bi++];
    } while (c < '0');

    while (c >= '0') {
        x = x * 10 + (c - '0');
        if (bi >= bn) {
            bn = fread(buf, 1, BUFSIZE, stdin);
            bi = 0;
            if (!bn) break;
        }
        c = buf[bi++];
    }
    return x;
}


int main() {
    int N = readInt();
    long long sumX = 0, sumY = 0;

    for (int i = 0; i < N; i++) {
        sumX += readInt();
        sumY += readInt();
    }

    printf("%lld %lld\n", sumX, sumY);

}
