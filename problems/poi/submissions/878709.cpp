#include <bits/stdc++.h>
using namespace std;
struct person
{
    int score = 0;
    int solved = 0;
    int id;
} arr[2005];
int tasks[2005][2005];
vector<int> unsolved(2005,0);

bool cmp(person x, person y)
{
    if(x.score == y.score)
    {
        if(x.solved == y.solved)
        {
            return(x.id < y.id);
        }else
        {
            return(x.solved > y.solved);
        }
    }else
    {
        return (x.score > y.score);
    }
}
int main() {
	// your code goes here
    int n, t, p;
    cin>>n>>t>>p;
    for(int i = 1; i <= n; i++)
    {
        arr[i].id = i;
        for(int j = 1; j <= t; j++)
        {
            int x;
            cin>>x;
            if(x == 0) unsolved[j]++;
            else arr[i].solved++;
            tasks[i][j] = x;
        }
    }
    
    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= t; j++)
        {
            if(tasks[i][j] == 1)
            {
                arr[i].score += unsolved[j];
            }
        }
    }
    
    sort(arr+1, arr + n+1, cmp);
    for(int i = 1; i <= n; i++)
    {
        if(arr[i].id == p)
        {
            cout<<arr[i].score<<" "<<i<<endl;   
        }
    }
}
