#include <bits/stdc++.h>
using namespace std;
using i64 = int64_t;
#ifdef LOCAL
#define ifloc if(1)
#else
#define ifloc if(0)
#endif

int n;
const int MAX_N = 100'005;
int pref_a[3][MAX_N], pref_b[3][MAX_N];
int grp[6][MAX_N];

#define sum(x, a, b) x[b+1] - x[a]

int dna_to_int(char a){
    if (a == 'A') return 0;
    if (a == 'T') return 1;
    if (a == 'C') return 2;
}

int pair_to_int(char a, char b){
    if (a == 'A' && b == 'T') return 0;
    if (a == 'T' && b == 'C') return 1;
    if (a == 'C' && b == 'A') return 2;
    if (a == 'T' && b == 'A') return 3;
    if (a == 'C' && b == 'T') return 4;
    if (a == 'A' && b == 'C') return 5;
}

void init(string a, string b){
    n = a.size();

    for (int i=0;i<n;i++){
        for (int j=0;j<3;j++){
            pref_a[j][i+1] = pref_a[j][i] + (dna_to_int(a[i]) == j);
            pref_b[j][i+1] = pref_b[j][i] + (dna_to_int(b[i]) == j);
        }

        for (int j=0;j<6;j++){
            grp[j][i+1] = grp[j][i] + (a[i] != b[i] && pair_to_int(a[i], b[i]) == j);
        }
    }
}

int get_distance(int x, int y){
    for (int t=0;t<3;t++){
        if (sum(pref_a[t], x, y) != sum(pref_b[t], x, y)){
            return -1;
        }
    }

    int ans = 0;
    vector<int> vals(6);
    for (int i=0;i<6;i++){
        vals[i] = sum(grp[i], x, y);
    }
    for (int i=0;i<3;i++){
        int norm = vals[i];
        int rev = vals[i+3];
        int rem = min(norm, rev);
        ans += rem;
        vals[i] -= rem, vals[i+3] -= rem;
    }
    for (int i=0;i<6;i++){
        if (vals[i] != 0){
            ans += vals[i] << 1;
            break;
        }
    }
    return ans;
}

/*
int main(){
    int n,q;
    cin >> n >> q;
    string x,y;
    cin >> x >> y;
    init(x,y);
    for (int i=0;i<q;i++){
        int l,r;
        cin >> l >> r;
        cout << get_distance(l,r) << '\n';
    }
}
*/