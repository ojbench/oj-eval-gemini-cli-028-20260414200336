#include <iostream>
#include <string>
#include <unordered_map>
#include <set>
#include <vector>

using namespace std;

struct Student {
    string name;
    char gender;
    int cls;
    int scores[9];
    int avg_score;
    int rank;
};

struct CompareStudent {
    bool operator()(const Student* a, const Student* b) const {
        if (a->avg_score != b->avg_score) return a->avg_score > b->avg_score;
        for (int i = 0; i < 9; ++i) {
            if (a->scores[i] != b->scores[i]) return a->scores[i] > b->scores[i];
        }
        return a->name < b->name;
    }
};

unordered_map<string, Student*> nameMap;
set<Student*, CompareStudent> studentSet;
vector<Student*> rankList;
bool started = false;

void addStudent() {
    string name;
    char gender;
    int cls;
    int scores[9];
    cin >> name >> gender >> cls;
    int sum = 0;
    for (int i = 0; i < 9; ++i) {
        cin >> scores[i];
        sum += scores[i];
    }
    
    if (started) {
        cout << "[Error]Cannot add student now.\n";
        return;
    }
    
    if (nameMap.count(name)) {
        cout << "[Error]Add failed.\n";
        return;
    }
    
    Student* s = new Student();
    s->name = name;
    s->gender = gender;
    s->cls = cls;
    for (int i = 0; i < 9; ++i) s->scores[i] = scores[i];
    s->avg_score = sum / 9;
    s->rank = 0;
    
    nameMap[name] = s;
    studentSet.insert(s);
}

void flushRankList() {
    rankList.clear();
    int r = 1;
    for (auto s : studentSet) {
        s->rank = r++;
        rankList.push_back(s);
    }
}

void startStatistics() {
    started = true;
    flushRankList();
}

void updateStudent() {
    string name;
    int code, score;
    cin >> name >> code >> score;
    
    if (!nameMap.count(name)) {
        cout << "[Error]Update failed.\n";
        return;
    }
    
    Student* s = nameMap[name];
    studentSet.erase(s);
    s->scores[code] = score;
    int sum = 0;
    for (int i = 0; i < 9; ++i) sum += s->scores[i];
    s->avg_score = sum / 9;
    studentSet.insert(s);
}

void printList() {
    for (auto s : rankList) {
        cout << s->rank << " " << s->name << " " 
             << (s->gender == 'M' ? "male" : "female") << " " 
             << s->cls << " " << s->avg_score << "\n";
    }
}

void queryStudent() {
    string name;
    cin >> name;
    if (!nameMap.count(name)) {
        cout << "[Error]Query failed.\n";
        return;
    }
    cout << "STUDENT " << name << " NOW AT RANKING " << nameMap[name]->rank << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    string cmd;
    while (cin >> cmd) {
        if (cmd == "ADD") {
            addStudent();
        } else if (cmd == "START") {
            startStatistics();
        } else if (cmd == "UPDATE") {
            updateStudent();
        } else if (cmd == "FLUSH") {
            flushRankList();
        } else if (cmd == "PRINTLIST") {
            printList();
        } else if (cmd == "QUERY") {
            queryStudent();
        } else if (cmd == "END") {
            break;
        }
    }
    
    for (auto pair : nameMap) {
        delete pair.second;
    }
    
    return 0;
}
