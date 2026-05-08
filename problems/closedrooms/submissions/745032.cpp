#include <bits/stdc++.h>

using namespace std;

void Init()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
}

int h,w,k;
const int maxh=8e2+5;
typedef pair<int,int> pii;
int a[maxh][maxh];
int x,y;

void Input()
{
    cin>>h>>w>>k;

    for (int i=0;i<=h+1;i++)
        for (int j=0;j<=w+1;j++)
            a[i][j]=1;


    for (int i=1;i<=h;i++)
        for (int j=1;j<=w;j++)
        {
            char c;
            cin>>c;
            if (c=='#') a[i][j]=1;
            else if (c=='.') a[i][j]=0;
            else x=i,y=j;
        }

}

int xuly(int i,int j)
{
    int Min=min(min(i-1,h-i),min(j-1,w-j));
    if (Min==0) return 1;
    return 1+(Min-1)/k+1;
}
int r[4]={-1,0,1,0}, c[4]={0,1,0,-1};

void Bai()
{
    int ans=xuly(x,y);
    queue <pii> q;
    q.push(pii(x,y));
    a[x][y]=1;
    while (!q.empty())
    {
        x=q.front().first,y=q.front().second;
        q.pop();
        if (a[x][y]>k+1)     continue;
        ans=min(ans,xuly(x,y));
        for (int i=0;i<4;i++)
        {
            if (a[x+r[i]][y+c[i]]==0)
            {
                a[x+r[i]][y+c[i]]=a[x][y]+1;;
                q.push({x+r[i],y+c[i]});
            }
        }
    }

    cout<<ans;
}


int main()
{
    Init();
    Input();
    Bai();
    return 0;
}
