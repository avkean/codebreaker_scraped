#include <bits/stdc++.h>
using namespace std;

void Init()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
}

typedef long long ll;
ll n, d, dmax = 0, dmin = 0;
const int maxn = 1e6 + 5;
ll a[maxn];
int p[maxn];
vector<int> nodesAtLevel[maxn];

void Input()
{
    cin >> n >> d;
    
    dmax = n * (n - 1) / 2;
    
    ll remaining = n;
    ll level = 0;
    dmin = 0;
    
    while (remaining > 0) {
        ll nodesInLevel = min(remaining, 1LL << level);
        dmin += nodesInLevel * level;
        remaining -= nodesInLevel;
        level++;
    }
}

void Bai()
{
    if (d < dmin || d > dmax) {
        cout << "NO";
        return;
    }

    for (int i = 1; i < n; i++)
        a[i] = 1;
    
    ll currentSum = dmax;
    ll left = 1, right = n - 1;
    
    while (currentSum > d) {
        if (left >= right)
            break;
            
        ll reduction = right - left;
        
        if (currentSum - reduction >= d) {
            a[left]++;
            a[right]--;
            currentSum -= reduction;
            
            if (a[right] == 0)
                right--;
            if (a[left] == (1LL << left))
                left++;
        } else {
            ll needed = currentSum - d;
            
            for (; left <= right; left++) {
                if (right - left == needed) {
                    a[left]++;
                    a[right]--;
                    currentSum = d;
                    break;
                }
            }
            
            if (currentSum == d)
                break;
        }
    }
    
    if (currentSum != d) {
        cout << "NO";
        return;
    }
    
    nodesAtLevel[0].push_back(1);
    
    int nextNode = 2;
    
    for (int level = 1; level < n && nextNode <= n; level++) {
        if (a[level] == 0) continue;
        
        int parentIndex = 0;
        int nodesInPrevLevel = nodesAtLevel[level-1].size();
        
        for (int i = 0; i < a[level] && nextNode <= n; i++) {
            int parent = nodesAtLevel[level-1][parentIndex];
            p[nextNode] = parent;
            nodesAtLevel[level].push_back(nextNode);
            nextNode++;
            
            if ((i + 1) % 2 == 0) {
                parentIndex++;
                if (parentIndex >= nodesInPrevLevel)
                    parentIndex = nodesInPrevLevel - 1;
            }
        }
    }
    
    cout << "YES\n";
    for (int i = 2; i <= n; i++) {
        cout << p[i];
        if (i < n) cout << " ";
    }
}

int main()
{
    Init();
    Input();
    Bai();
    return 0;
}