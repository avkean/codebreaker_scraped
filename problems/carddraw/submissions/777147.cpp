#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main(){
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    ll tc;
    cin >> tc;
    ll total = 0;
    while (tc--){
        ll p,n;
        cin >> p >> n;
        deque<pair<ll,ll>> card;
        for (int i=0;i<n;i++){
            ll a;
            cin >> a;
            if (!card.empty() && card.back().first == a){
                ll num = card.back().second;
                card.pop_back();
                card.push_back({a,num+1});
            }
            else card.push_back({a,1});
        }
        priority_queue<ll> hand;
        if (card.front().second > 1){
            ll a = card.front().first, num = card.front().second;
            hand.push(a);
            card.pop_front();
            card.push_front({a,num-1});
        }
        else{
            hand.push(card.front().first);
            card.pop_front();
        }
        while (!card.empty()){
            ll num = hand.top();
            if (p==1) {
                while (!card.empty() && num > 0){
                    if (card.front().second > 1){
                        ll a = card.front().first, nm = card.front().second;
                        hand.push(a);
                        card.pop_front();
                        card.push_front({a,nm-1});
                    }
                    else{
                        hand.push(card.front().first);
                        card.pop_front();
                    }
                    num--;
                }
                total++;
            }
            else if (num != 1 || card.front().first != 1) {
                hand.pop();
                if (!card.empty() && card.back().first == num){
                    ll nm = card.back().second;
                    card.pop_back();
                    card.push_back({num,nm+1});
                }
                else card.push_back({num,1});
                while (!card.empty() && num > 0){
                    if (card.front().second > 1){
                        ll a = card.front().first, nm = card.front().second;
                        hand.push(a);
                        card.pop_front();
                        card.push_front({a,nm-1});
                    }
                    else{
                        hand.push(card.front().first);
                        card.pop_front();
                    }
                    num--;
                }
                total++;
            }
            else{
                if (card.front().first==1){
                    total += card.front().second;
                    card.push_back(card.front());
                    card.pop_front();
                }
                else {
                    cout << "die";
                }
            }
        }
    }
    cout << total;
}