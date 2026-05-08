#include <bits/stdc++.h>
//#define getchar_unlocked _getchar_nolock
using namespace std;
inline int read() {
	int x = 0;
	char ch = getchar_unlocked();
	while (ch < '0' || ch > '9') ch = getchar_unlocked();
	while (ch >= '0' && ch <= '9'){
		x = (x << 3) + (x << 1) + ch - '0';
		ch = getchar_unlocked();
	}
	return x;
}
struct model{
    string song;
    string date;
    model(string song, string date): song(song), date(date){}
};
 
vector<model> answers;
 
void populateAnswers(){
    answers.push_back(model("lycheeoolong"s, "tienkai"s)); // dummy
    answers.push_back(model("Magnetic"s, "2024.03.20"s));
    answers.push_back(model("If You Know You Know"s, "2024.10.24"s));
    answers.push_back(model("Do the Dance"s, "2025.06.21"s));
    answers.push_back(model("Cherish (My Love)"s, "2025.10.26"s));
    answers.push_back(model("Lucky Girl Syndrome"s, "2025.04.24"s));
    answers.push_back(model("Almond Chocolate"s, "2025.03.21"s));
    answers.push_back(model("Do the Dance"s, "2025.06.18"s));
    answers.push_back(model("Pre-debut"s, "2023.08.04"s));
    answers.push_back(model("Do the Dance"s, "2025.06.21"s));
    answers.push_back(model("Do the Dance"s, "2025.06.19"s));
    answers.push_back(model("Pre-debut"s, "2025.03.03"s));
    answers.push_back(model("Pre-debut"s, "2023.09.18"s));
    answers.push_back(model("See U Tonight"s, "2025.05.10"s));
    answers.push_back(model("See U Tonight"s, "2025.05.14"s));
    answers.push_back(model("Tick-Tack"s, "2025.01.15"s));
    answers.push_back(model("Lucky Girl Syndrome"s, "2024.07.29"s));
}
 
main(){
    ios_base::sync_with_stdio(0); cin.tie(0);
    populateAnswers();
    int n = read();
    for (int i = 0; i < n; i++){
        int x = read();
        model ans = answers[x];
        cout << ans.song << ' ';
        cout << ans.date << '\n';
    }
}
