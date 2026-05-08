#include <bits/stdc++.h>

using namespace std;

void Init()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
}

typedef pair<int,int> pii;
int n,c;
const int maxn=2e5+5;
typedef pair<pii,int> tri;
tri a[maxn];

bool cmp(tri x,tri y)
{
  //  if (max(x.first.first,x.first.second)-x.first.second==max(y.first.first,y.first.second)-y.first.second) return x.first.second<y.first.second;
    return max(x.first.first,x.first.second)-x.first.second>max(y.first.first,y.first.second)-y.first.second;
}

int s[maxn],d[maxn],id[maxn];
void Input()
{
    cin>>n>>c;
    for (int i=1;i<=n;i++)  cin>>a[i].first.first>>a[i].first.second,a[i].second=i;
    sort(a+1,a+n+1,cmp);

    for (int i=1;i<=n;i++)
    {
        s[i]=a[i].first.second;
        d[i]=a[i].first.first;
        id[i]=a[i].second;
    }
}


vector <int> ans;
bool check[maxn];
priority_queue <pii> pq;
void Bai()
{
    for (int i=1;i<=n;i++)
    {

        if (c-max(s[i],d[i])>=0)
        {
            pq.push({s[i],id[i]});
            ans.push_back(id[i]);
            check[id[i]]=1;
            c-=s[i];
        }
        else if (!pq.empty())
        {
            pii x=pq.top();
            if (x.first>s[i]&&c+x.first>=max(s[i],d[i]))
            {
                pq.pop();
                check[x.second]=0;
                c+=x.first;
                pq.push({s[i],id[i]});
                ans.push_back(id[i]);
                check[id[i]]=1;
                c-=s[i];
            }
        }
    }
    int dem=0;
    for (int i=0;i<ans.size();i++)
    {
        if (check[ans[i]])
            dem++;
    }
    cout<<dem<<"\n";
    for (int i=0;i<ans.size();i++)
    {
        if (check[ans[i]])
            cout<<ans[i]<<" ";
    }

}


int main()
{
    Init();
    Input();
    Bai();
    return 0;
}
