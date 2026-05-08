#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll mod = 998244353;
int n,m;
int a[200005];
int h[200005];
int t[200005];
int ARR[200005];
char s[10070000];
ll H[200005][51];
int K = 50;
int nxt[60000005][6];
int cnt[60000005];
int ct = 1;
inline int gonxt(int cur, int k){
    if (nxt[cur][k] == 0){
        nxt[cur][k] = ct++;
    }
    return nxt[cur][k];
}
int read() {
    int k = 0;
    char c = getchar();

    while (!(c >= '0' and c <= '9' or c == '-'))
        c = getchar();

    while (c >= '0' and c <= '9')
        k = (k << 3) + (k << 1) + (c ^ 48), c = getchar();

    return k;
}
inline void recalc(int st){
	int cur = st;
	for (int i = 1; i <= K; i++){
		int cur2 = t[st];
		ll ha = H[cur][i];
		for (int j = i+1; j <= K; j++){
			ha = gonxt(ha, a[cur2]);
			if (ha != H[cur][j]){
                ///printf("updating H[%d][%d] %d (%lld -> %lld)\n",cur,j,cur2,H[cur][j], ha);
				cnt[H[cur][j]]--;
				H[cur][j] = ha;
				cnt[ha]++;
			}
			if (cur2 == t[cur2]) break;
			cur2 = t[cur2];
		}
		if (cur == h[cur]) return;
		cur = h[cur];
	}
}
inline void recalcdie(int st){
	int cur = st;
	for (int i = 1; i <= K; i++){
		int cur2 = t[st];
		for (int j = i+1; j <= K; j++){
            cnt[H[cur][j]]--;
            H[cur][j] = 0;
			if (cur2 == t[cur2]) break;
			cur2 = t[cur2];
		}
		if (cur == h[cur]) return;
		cur = h[cur];
	}
}
int main(){
	n = read(); m = read();
	for (int i = 1; i <= n; i++){
		a[i] = read();
		a[i]--;
		H[i][1] = gonxt(0, a[i]);
		cnt[H[i][1]]++;
		h[i] = t[i] = i;
	}

	for (int i = 0; i < m; i++){
		int q = read();
		if (q == 1){
			int a = read(), b = read();
			t[a] = b;
			h[b] = a;
			recalc(a);
		}
		else if (q == 2){
			int a = read(), b = t[a];
			recalcdie(a);
            t[a] = a;
			h[b] = b;
		}
		else if (q == 3){
			scanf("%s",s);
			int k = read();
			ll ans = 1;
			ll H = 0;
			for (int j = 0; j < strlen(s); j++){
                ARR[j] = s[j]-'1';
			}
            for (int j = 0; j+k <= strlen(s); j++){
                int H = 0;
                for (int l = 0; l < k; l++){
                    H = gonxt(H, ARR[j+l]);
                }
                ///printf("at %d, cnt %d\n",H,cnt[H]);
                ans = (ans*cnt[H])%mod;
			}
			printf("%lld\n",ans);
		}
	}

}
