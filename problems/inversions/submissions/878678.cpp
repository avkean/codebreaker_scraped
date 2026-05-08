#include <bits/stdc++.h>
using namespace std;
vector<int> v;
long long merge(int left, int right, int mid)
{
    int cnt = 0;
    int n1 = mid-left + 1;
    int n2 = right-mid;
    
    vector<int> L(n1), R(n2);
    for(int i = 0; i < n1; i++) L[i] = v[left+i];
    for(int i = 0; i < n2; i++) R[i] = v[mid+1+i];
    
    int i = 0, j = 0, k = left;
    while(i < n1 && j < n2)
    {
        if(L[i] <= R[j])
        {
            v[k++] = L[i++];
        }else
        {
            cnt += (n1-i);
            v[k++] = R[j++];
        }
    }
    
    while (i < n1) v[k++] = L[i++];
    while (j < n2) v[k++] = R[j++];
    return cnt;
}
long long cntinv(int left, int right)
{
    if(left >= right) return 0;
    
    int mid = (left+right)/2;
    long long d1 = cntinv(left, mid);
    long long d2 = cntinv(mid+1, right);
    return(d1 + d2 + merge(left, right, mid));
}
int main() {
	// your code goes here
    int t;
    cin>>t;
    while(t--)
    {
        int n;
        cin>>n;
        v.resize(0);
        for(int i = 0; i < n; i++)
        {
            int x;
            cin>>x;
            v.push_back(x);
        }
        
        cout<<cntinv(0, v.size()-1)<<endl;
    }
}
