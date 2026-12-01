// TaskCLI - task manager in C++
#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Task {
    int id;
    string title;
    int priority; // 1 high .. 3 low
    string due;
    bool done = false;
};

vector<Task> tasks;

void addTask(int id, const string& t, int p, const string& due) {
    tasks.push_back({id, t, p, due});
}

bool markDone(int id) {
    for (auto& t : tasks)
        if (t.id == id) { t.done = true; return true; }
    return false;
}

void listOpen() {
    vector<Task> open;
    for (auto& t : tasks)
        if (!t.done) open.push_back(t);
    sort(open.begin(), open.end(),
         [](const Task& a, const Task& b) { return a.priority < b.priority; });
    cout << "Open tasks (by priority):\n";
    for (auto& t : open)
        cout << "  P" << t.priority << " #" << t.id << " " << t.title << " (due " << t.due << ")\n";
}

int main() {
    addTask(1, "Finish portfolio site", 1, "2026-12-02");
    addTask(2, "Reply to client", 1, "2026-12-01");
    addTask(3, "Refactor parser", 2, "2026-12-05");
    addTask(4, "Read C++ chapter 12", 3, "2026-12-10");
    markDone(2);
    listOpen();
    ofstream out("taskcli.db");
    for (auto& t : tasks) out << t.id << '|' << t.title << '|' << t.done << '\n';
    cout << "Saved to taskcli.db\n";
    return 0;
}
