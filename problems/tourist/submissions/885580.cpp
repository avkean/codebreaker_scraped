#include <bits/stdc++.h>
using namespace std;
int main()
{
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);
  long long town,money;
  cin>>town>>money;
  long long a[town];
  for(int i=0;i<town;++i)
  {
    cin>>a[i];
  }
  long long happynow=0,happyhigh=0;
  priority_queue<long long,vector<long long>,greater<long long>>highest;
  for(int i=0;i<town;++i)
  {
    int temp=money-i;
    if(temp<=0)
    {
      break;
    }
    highest.push(a[i]);
    happynow+=a[i];
    while(highest.size()>temp)
    {
      happynow-=highest.top();
      highest.pop();
    }
    if(happynow>happyhigh)
    {
      happyhigh=happynow;
    }
  }
  cout<<happyhigh;
}