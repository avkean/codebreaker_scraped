#include <bits/stdc++.h>
#include "attackofthelitlosers.h"
std::map<std::wstring, std::vector<std::vector<std::wstring>>> answers;
std::vector<std::wstring> quotes = {
    L"911, calling, calling\n끈적인 sweaty, sweaty\n지친 도시 속 널 깨워낼 my siren",
    L"너이기에 I'm not afraid, 더 달콤하지\n들켜버린 비밀",
    L"보고 싶어도 매일 꾹 참고 있어도\n나는 네가 안아주기만 하면 사르르르르 녹아, yeah",
    L"서로 느낄 수만 있다면\n작은 용기가 필요한 걸",
    L"포동포동한 내 배짤 (후웅!)",
    L"한 번쯤은 꼭 놀러 와\nFiesta",
    L"To be or not to be—that is the question",
    L"Double, double toil and trouble;\nFire burn, and cauldron bubble.",
    L"If Hercules and Lychas play at dice\nWhich is the better man, the greater throw\nMay turn by fortune from the weaker hand",
    L"Is now the two hours' traffic of our stage;\nThe which, if you with patient ears attend,\nWhat here shall miss, our toil shall strive to mend.",
    L"With the help of a surgeon he might yet recover and yet prove an ass.",
    L"I will kiss thy foot",
    L"You blocks, you stones, you worse than senseless things!",
    L"Butterfingers",
    L"Life's more painless for the brainless",
    L"Oh, happy, merry, Mele Kaliki, holly jolly, happy tappy",
    L"朝、目が覚めると、なぜか泣いている。そういうことが時々ある",
    L"According to all known laws of aviation, there is no way a bee should be able to fly. Its wings are too small to get its fat little body off the ground. The bee, of course, flies anyway because bees don't care what humans think is impossible."
};

void fillAnswers(){
    answers[quotes[0]] = {
        {L"Supersonic",},
        {L"fromis_9", L"프로미스나인"},
        {L"Roh Ji Sun", L"노지선"}
    };
    answers[quotes[1]] = {
        {L"Your Eyes Only",},
        {L"Enhypen", L"엔하이픈"},
        {L"Ni Ki", L"西村 力", L"Nishimura Riki", L"니키", L"ニキ"}
    };
    answers[quotes[2]] = {
        {L"You(=I)",},
        {L"BOL4", L"Blushing Youth", L"赤頬思春期", L"Bolbbalgan4", L"볼빨간사춘기"},
        {L"Ahn Ji young", L"안지영"}
    };
    answers[quotes[3]] = {
        {L"하얀마음", L"White"},
        {L"Gfriend", L"여자친구"},
        {L"Jung Yerin", L"정예린"}
    };
    answers[quotes[4]] = {
        {L"Yum Yum Song", L"얌얌송"},
        {L"Oh My Girl", L"오마이걸"},
        {L"Choi Hyo Jung", L"최효정"}
    };
    answers[quotes[5]] = {
        {L"FIESTA"},
        {L"IZ*ONE", L"아이즈원", L"アイズワン"},
        {L"Sakura Miyawaki", L"Miyawaki Sakura", L"宮脇 咲良"}
    };
    answers[quotes[6]] = {
        {L"Hamlet",},
        {L"Hamlet",},
        {L"3",},
        {L"1",},
        {L"64",}
    };
    answers[quotes[7]] = {
        {L"The Three Witches", L"Weïrd Sisters", L"Weird Sisters", L"Weyward Sisters", L"Wayward Sisters"},
        {L"Macbeth",},
        {L"4",},
        {L"1",},
        {L"10-11", L"20-21", L"35-36", L"10,11", L"20,21", L"35,36"}
    };
    answers[quotes[8]] = {
        {L"Prince of Morocco",},
        {L"The Merchant of Venice",},
        {L"2",},
        {L"1",},
        {L"33-35", L"33,34,35"}
    };
    answers[quotes[9]] = {
        {L"Chorus",},
        {L"Romeo and Juliet",},
        {L"",},
        {L"Prologue",},
        {L"12-14", L"12,13,14"}
    };
    answers[quotes[10]] = {
        {L"Theseus",},
        {L"A Midsummer Night's Dream",},
        {L"5",},
        {L"1",},
        {L"327-328", L"327,328"}
    };
    answers[quotes[11]] = {
        {L"Caliban",},
        {L"The Tempest",},
        {L"2",},
        {L"2",},
        {L"158",}
    };
    answers[quotes[12]] = {
        {L"Murellus",},
        {L"Julius Caesar",},
        {L"1",},
        {L"1",},
        {L"39-40", L"39,40"}
    };
    answers[quotes[13]] = {
        {L"Doctor Octopus",},
        {L"Spider-Man 2",}
    };
    answers[quotes[14]] = {
        {L"Fiyero",},
        {L"Wicked",}
    };
    answers[quotes[15]] = {
        {L"Olaf",},
        {L"Olaf's Frozen Adventure",}
    };
    answers[quotes[16]] = {
        {L"宮水 三葉", L"Miyamizu Mitsuha", L"Mitsuha Miyamizu"},
        {L"君の名は", L"Your Name"}
    };
    answers[quotes[17]] = {
        {L"503242",},
    };
}

void solve(std::wstring quote) {
    if (answers.empty()) fillAnswers();
    std::vector<std::wstring> ans;
    for (auto x: answers[quote]){
        ans.push_back(x[0]);
    }
    bool verdict = answer(ans);
    if (!verdict) exit(1);
}