#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Student {
    int height;
    int class_id;
};

bool compareStudents(const Student& a, const Student& b) {
    return a.height < b.height;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, s;
    if (!(cin >> n >> s)) return 0;

    vector<Student> all_students;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < s; j++) {
            int h;
            cin >> h;
            all_students.push_back({h, i});
        }
    }

    sort(all_students.begin(), all_students.end(), compareStudents);

    vector<int> class_counts(n, 0);
    int distinct_classes = 0;
    int min_diff = 2e9;
    int left = 0;

    for (int right = 0; right < all_students.size(); right++) {
        int r_class = all_students[right].class_id;
        if (class_counts[r_class] == 0) {
            distinct_classes++;
        }
        class_counts[r_class]++;

        // While all n classes are represented in the window
        while (distinct_classes == n) {
            int current_diff = all_students[right].height - all_students[left].height;
            if (current_diff < min_diff) {
                min_diff = current_diff;
            }

            int l_class = all_students[left].class_id;
            class_counts[l_class]--;
            if (class_counts[l_class] == 0) {
                distinct_classes--;
            }
            left++;
        }
    }

    cout << min_diff << endl;

    return 0;
}
