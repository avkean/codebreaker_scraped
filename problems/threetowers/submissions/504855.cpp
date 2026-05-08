#include <iostream>
using namespace std;

const int N=1000013;
int n, ans=0;
int a[N]={0}, b[N]={0}, c[N]={0};

bool check(int fir, int sec, int thi)
{
	if (fir!=0) if (fir==sec || fir==thi) return 0;
	if (sec!=0) if (sec==thi || sec==fir) return 0;
	if (thi!=0) if (thi==fir || thi==sec) return 0;
	return 1;
}

int main()
{
    cin>>n;
    for (int i=1; i<=n; i++)
    {
        char t; cin>>t;
        a[i]=a[i-1]; b[i]=b[i-1]; c[i]=c[i-1];
        if (t=='B') a[i]++;
        else if (t=='S') b[i]++;
        else c[i]++;
    }
    for (int i=1; i<=min(n, (int)3); i++)
    {
        for (int j=i; j<=n; j++)
        {
            if (check(a[j]-a[i-1], b[j]-b[i-1], c[j]-c[i-1]))
            {
                ans=max(ans, j-i+1);
            }
        }
    }
    for (int i=max((int)1, n-2); i<=n; i++)
    {
        for (int j=1; j<=i; j++)
        {
            if (check(a[i]-a[j-1], b[i]-b[j-1], c[i]-c[j-1]))
            {
                ans=max(ans, i-j+1);
            }
        }
    }
    cout<<ans<<endl;
    return 0;
}