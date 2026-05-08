#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> st;                  // stack of topics
    vector<bool> deleted;            // deletion flag
    unordered_map<int,int> pos;      // value -> index in stack

    for(int i = 0; i < n; i++)
    {
        int type;
        cin >> type;

        if(type == 1)
        {
            int x;
            cin >> x;
            st.push_back(x);
            deleted.push_back(false);
            pos[x] = st.size() - 1;
        }

        else if(type == 2)
        {
            int x;
            cin >> x;
            deleted[pos[x]] = true;
        }

        else if(type == 3)
        {
            // remove current topic
            while(!st.empty() && deleted.back())
            {
                st.pop_back();
                deleted.pop_back();
            }

            if(!st.empty())
            {
                deleted.back() = true;
            }
        }

        else if(type == 4)
        {
            // clean top
            while(!st.empty() && deleted.back())
            {
                st.pop_back();
                deleted.pop_back();
            }

            if(st.empty())
                cout << -1 << '\n';
            else
                cout << st.back() << '\n';
        }
    }
}