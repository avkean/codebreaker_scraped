#include <bits/stdc++.h>
using namespace std;

// input:
// T (subtask number);
// Ax Ay Bx By Cx Cy (start)
// Xx Xy Yx Yy Zx Zy (end)
// 1. transform X,Y,Z to 00, 01, 10
// 1.1 vectors hmm
// 2. check a,b,c go to lattic points
// 3. check lattice points parity
// 4. check area
// 5. if possible, make triangle small by flipping across obtuse
// 6. translate to X,Y,Z
// 6.1: simple and direct way
// 6.2: complicated way w fibonacci



//absolute value
int ass(int a) { return (a > 0 ? a : -a); }

//Points
class point {
public:
    string name; //name of point
    int x, y; //x and y coords
    
};

int par(point p) {
    return 2 * (ass(p.y) % 2) + (ass(p.x) % 2); //parity of 2d point
}

point R[6]; //array is called R so I can do R[i]
vector<string> v;

//reflection of p across q
void flip(point& p, point& q) {
    p.x = 2 * q.x - p.x;
    p.y = 2 * q.y - p.y;
}

void filp(int i, int j) {
    flip(R[i], R[j]);
}

//area*2
int area2(point p, point q, point r) {
    return ass(p.x*q.y + q.x*r.y + r.x*p.y - p.y*q.x - q.y*r.x - r.y*p.x);
}

//cross multipling points
int x(point p, point q) {
    return p.x * q.y - p.y * q.x;
}

//check if integer
bool xcheck(point p, point q, point r) {
    return ((x(p, r) % x(p, q) == 0) && (x(q, r) % x(q, p) == 0));
}

//length^2
int L(point p, point q) {
    return ((p.x - q.x)*(p.x - q.x) + (p.y - q.y)*(p.y - q.y));
}

//check obtuse angle at q
bool obtuse(point p, point q, point r) {
    return (L(p, r) > L(p, q) + L(q, r));
}

//check if triangle is obtuse;
bool tobtuse(point p, point q, point r) {
    return obtuse(p, q, r) || obtuse(r, p, q) || obtuse(q, r, p);
}

//Note: check obtuse can be optimised slightly by simply checking if 2 of the lengths are 1



//pushback vector
void add(int i, int j) {
    v.push_back(R[i].name + R[j].name);
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    
    //subtask number
    int T;
    cin >> T;
    
    for (int i = 0; i < 6; i++) {
        cin >> R[i].x >> R[i].y;
    }
    R[0].name = "A";
    R[1].name = "B";
    R[2].name = "C";
    R[3].name = "X";
    R[4].name = "Y";
    R[5].name = "Z";
    /*
    cout << "\n";
    
    for (int i = 0; i < 6; i++) {
        cout << R[i].x << " " << R[i].y << "\n";
    }

    cout << "\n";
    */
    int aa = R[3].x;
    int bb = R[3].y;
    //translate so X=(0,0)
    for (int i = 0; i < 6; i++) {
        R[i].x = R[i].x - aa;
        R[i].y = R[i].y - bb;
    }

    /*
    for (int i = 0; i < 6; i++) {
        cout << R[i].x << " " << R[i].y << "\n";
    }
    cout << "\n";
    */

    //scale s.t. Y=(1,0) Z=(0,1)
    //check if scaling works
    if (xcheck(R[4], R[5], R[0]) == false || xcheck(R[4], R[5], R[1]) == false || xcheck(R[4], R[5], R[2]) == false) {
        cout << -1;
        return 0;
    }
    
    
    //actual scaling
   for (int i = 0; i < 3; i++) {
        int temp1 = x(R[5], R[i]) / x(R[5], R[4]);
        int temp2 = x(R[4], R[i]) / x(R[4], R[5]);
        R[i].x = temp1;
        R[i].y = temp2;
   }

   R[4].x = 1;
   R[4].y = 0;
   R[5].x = 0;
   R[5].y = 1;

   /*
   for (int i = 0; i < 6; i++) {
       cout << R[i].x << " " << R[i].y << "\n";
   }

   cout << "\n";
   */
    
    //checking if area matches
    if (area2(R[0], R[1], R[2]) != 1) {
        cout << -1;
        return 0;
    }
    

    /*
    for (int i = 0; i < 6; i++) {
        cout << par(R[i]) << "\n";
    }
    */
    //order by parity then check if match
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            if (par(R[i]) > par(R[i + 1])) {
                point temp = R[i];
                R[i] = R[i + 1];
                R[i + 1] = temp;
            }
        }
    }
    /*
    for (int i = 0; i < 6; i++) {
        cout << par(R[i]) << "\n";
    }
    */

    if (par(R[0]) != 0 ||
        par(R[1]) != 1 ||
        par(R[2]) != 2) {
        cout << -1;
        return 0;
    }
    
    
    
    
    /*
    for (int i = 0; i < 6; i++) {
        cout << par(R[i]) << "\n";
    }
    */

    /*
    for (int i = 0; i < 6; i++) {
        cout << R[i].x << " " << R[i].y << "\n";
    }

    cout << "\n";

    flip(R[0], R[1]);

    for (int i = 0; i < 6; i++) {
        cout << R[i].x << " " << R[i].y << "\n";
    }

    cout << "\n";

    filp(0, 1);

    for (int i = 0; i < 6; i++) {
        cout << R[i].x << " " << R[i].y << "\n";
    }

    cout << "\n";
    */

    //begin flips
    
    int count = 0;
    while (tobtuse(R[0], R[1], R[2]) == true) {
        count++;
        if (obtuse(R[0], R[1], R[2]) == true) {
            flip(R[0],R[1]);
            add(0,1);
        }
        else if (obtuse(R[1], R[2], R[0]) == true) {
            flip(R[1],R[2]);
            add(1,2);
        }
        else if (obtuse(R[2], R[0], R[1]) == true) {
            flip(R[2],R[0]);
            add(2,0);
        }
    }
    
    if (R[1].x == R[0].x - 1) {
        
        add(1,0);
        count++;
    }

    if (R[2].y == R[0].y - 1) {
        
        add(2,0);
        count++;
    }

    if (R[0].x > 0) {
        for (int i = 0; i < R[0].x / 2; i++) {
            add(1, 0); add(0, 1); add(2, 1); add(2, 0);
        }
    }
    else if (R[0].x < 0) {
        for (int i = 0; i < abs(R[0].x) / 2; i++) {
            add(0, 1); add(1, 0); add(2, 0); add(2, 1);
        }
    }

    if (R[0].y > 0) {
        for (int i = 0; i < R[0].y / 2; i++) {
            add(2, 0); add(0, 2); add(1, 2); add(1, 0);
        }
    }
    else if (R[0].y < 0) {
        for (int i = 0; i < abs(R[0].y) / 2; i++) {
            add(0, 2); add(2, 0); add(1, 0); add(1, 2);
        }
    }
    
    

    count += 2 * (ass(R[0].x) + ass(R[0].y));    

    cout << count << "\n";
    for (vector<string>::iterator i = v.begin(); i != v.end(); ++i) {
        cout << *i << "\n";
    }  
    
    
    
 
    return 0;
    
}