#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	int n,m; cin >> n >> m;
	int a[n][m]; for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) cin >> a[i][j];
	int b[n][m]; for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) cin >> b[i][j];
    vector<int> c[n],d[n];
    vector<int> empty(m+1); for (int i = 0 ;i < n; i++) c[i]=empty,d[i]=empty;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) c[i][j]=a[i][j], d[i][j]=b[i][j];
        c[i][m]=i;
        d[i][m]=i;
    }
    sort(c,c+n);
    sort(d,d+n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) if (c[i][j] != d[i][j]) {cout << -1; return 0;}
    }
    int ma[n];for (int i = 0; i < n; i++) ma[d[i][m]]=c[i][m];
    //for (int i = 0; i < n; i++) cout << ma[i] << ' ';
    //cout << '\n';
    int sorted[n-1][m]; 
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < m; j++) {
            if (a[ma[i]][j] < a[ma[i+1]][j]) sorted[i][j]=1;
            else if (a[ma[i]][j]==a[ma[i+1]][j]) sorted[i][j]=0;
            else sorted[i][j]=-1;
        }
    }
    int used[m]; memset(used,0,sizeof(used));
    int counts[m]; memset(counts,0,sizeof(counts));
    int arranged[n-1]; memset(arranged,0,sizeof(arranged));
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < m; j++) if (sorted[i][j]==-1) counts[j]++; //counts number of mistakes that will create
    }
    vector<int> cons;
    while (true) {
        bool finished=true;
        for (int i = 0; i < m; i++) {
            if (used[i])continue;
            if (counts[i]!=0) continue; //still will create mistakes.
            for (int j = 0; j < n-1; j++) {
                if (sorted[j][i]==1) {//will no longer create mistakes
                    //so now we wish to "rearrange" them
                    if (arranged[j]==1) continue;
                    for (int k = 0; k < m; k++) if (sorted[j][k]==-1) counts[k]--;
                    arranged[j]=1;
                }
            }
            cons.push_back(i);
            finished=false;
            used[i]=1;
        }
        if (finished)break;
    }
    //see if they are initially done
    for (int i = 0; i < n-1; i++) if (ma[i] < ma[i+1]) arranged[i]=1;
    int s=0; for (int i = 0; i < n-1; i++) s+=arranged[i];
    if (s==n-1) {
        cout << cons.size() << '\n';
        reverse(cons.begin(), cons.end());
        for (auto i:cons) {
            cout << i+1 << ' ';
        }
    }
    else cout << -1;
}