#include <iostream>
#include <bits/stdc++.h>
using namespace std;

int main()
{

    int r, c;
    cin >> r >> c;

    vector<vector<int>> N(r, vector<int>(c, 0));
    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
        {
            char x;
            cin >> x;
            if (x == 'H')
            {
                N[i][j] = 1;
            }
        }
    }


    int count = 0;
    queue<pair<int, int>> q;
    vector<vector<int>> vis(r, vector<int>(c, 0));
    int dx[] = {0, 0, -1, 1};
    int dy[] = {1, -1, 0, 0};

    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
        {
            if (N[i][j] == 1 && vis[i][j] == 0)
            {
                q.push({i,j}); count++;
                while (!q.empty())
                {
                    pair<int, int> p = q.front();
                    q.pop();
                    for (int dir = 0; dir < 4; dir++)
                    {
                        pair<int, int> neighbour = {p.first + dx[dir], p.second + dy[dir]};
                        if(neighbour.second >= 0 && neighbour.second < c && neighbour.first >= 0 && neighbour.first < r)
                        {
                            if(vis[neighbour.first][neighbour.second] == 1) continue; 
                              if(N[neighbour.first][neighbour.second] == 0) continue; 
                                vis[neighbour.first][neighbour.second] = 1;
                                q.push({neighbour.first,neighbour.second});
                        }
                    }
                }

            }
        }



    }
            cout << "Oh, bother. There are " << count << " pools of hunny.";

        return 0;
}