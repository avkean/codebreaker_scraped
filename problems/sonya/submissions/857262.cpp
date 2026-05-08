#include <iostream>
#include <queue>
using namespace std;
using ll=long long;

const int MN=1e6+13;
int N;
ll A[MN];

int main()
{
    cin>>N;
    priority_queue<ll> q;
    ll ans=0;
    for (int i=1; i<=N; i++)
    {
        cin>>A[i]; A[i]-=i;
        q.push(A[i]);
        if (i>1 && q.top()>A[i])
        {
            ans+=q.top()-A[i];
            q.pop();
            q.push(A[i]);
        }
    }
    cout<<ans<<endl;
    return 0;
}