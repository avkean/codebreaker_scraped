#include "lampposts.h"
#include <bits/stdc++.h>
using namespace std;

static int L, N, A[100005], userans[100005], Q, userQ;

void find_lampposts(int L, int N, int A[])
{
    A[0]=0;
	int anss[L+1];
	fill(anss,anss+L+1,-1);
    for (int i = 1; i < N; i++)
    {
        int last = A[i-1];
        int l = 0, r = L;
        int mid, ans = r;
        while (l<=r)
        {
          mid = (l+r)/2;
		  int cur;
		  if (anss[mid]!=-1) cur = anss[mid];
		  else
		  {
			cur = nearest_lamppost(mid);
			anss[mid]=cur;
		  }
          if (cur<=i-1) 
		  {
			  ans = mid;
			  l = mid+1;
          }
          else 
		  {
			  r = mid-1;
		  }
        }
        A[i]=(ans-last)*2+last;
        
    }
}
