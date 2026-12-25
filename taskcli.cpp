#error "gate proof: this line must stop the build"
// TaskCLI - task manager in C++
#include <algorithm>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

struct Task {
    int id;
    string title;
    int priority;  // 1 high .. 3 low
    string due;    // YYYY-MM-DD
    bool done = false;
};

vector<Task> tasks;

string today() {
    time_t t = time(nullptr);
    tm* lt = localtime(&t);
    char buf[11];
    strftime(buf, sizeof buf, "%Y-%m-%d", lt);
    return buf;
}

void save() {
    ofstream out("taskcli.db");
    for (auto& t : tasks)
        out << t.id << '|' << t.title << '|' << t.priority << '|' << t.due << '|' << t.done << '\n';
}

void load() {
    ifstream in("taskcli.db");
    if (!in) return;
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string id, title, pri, due, done;
        getline(ss, id, '|');
        getline(ss, title, '|');
        getline(ss, pri, '|');
        getline(ss, due, '|');
        getline(ss, done, '|');
        if (id.empty() || title.empty()) continue;
        Task t;
        t.id = stoi(id);
        t.title = title;
        t.priority = pri.empty() ? 3 : stoi(pri);
        t.due = due;
        t.done = (done == "1");
        tasks.push_back(t);
    }
}

bool addTask(int id, const string& title, int p, const string& due) {
    for (auto& t : tasks)
        if (t.id == id) return false;
    tasks.push_back({id, title, p, due});
    return true;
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
    if (open.empty()) { cout << "No open tasks.\n"; return; }
    sort(open.begin(), open.end(), [](const Task& a, const Task& b) {
        if (a.priority != b.priority) return a.priority < b.priority;
        return a.due < b.due;
    });
    string now = today();
    cout << left << setw(4) << "PRI" << setw(5) << "ID" << setw(12) << "Due" << "Title\n";
    cout << "---------------------------------------------------------------\n";
    for (auto& t : open) {
        cout << left << setw(4) << ("P" + to_string(t.priority)) << setw(5) << t.id << setw(12) << t.due
             << t.title;
        if (!t.due.empty() && t.due < now) cout << "   [overdue]";
        cout << "\n";
    }
    cout << "---------------------------------------------------------------\n";
    cout << "Open: " << open.size() << "   Today: " << now << "\n";
}

void help() {
    cout << "TaskCLI - console task manager\n"
         << "Usage: ./taskcli <command> [arguments]\n"
         << "\n"
         << "Command  Arguments                     What it does\n"
         << "-------------------------------------------------------------------------------\n"
         << "add      <id> <title> <priority> <due> Adds a task. Priority 1 high, 2 normal, 3 low;\n"
         << "                                       due date YYYY-MM-DD\n"
         << "done     <id>                          Closes a task\n"
         << "list     -                             open tasks in fixed columns: priority, id,\n"
         << "                                       due date, title, sorted by priority then due\n"
         << "                                       date. Anything past its due date is marked\n"
         << "                                       [overdue]\n"
         << "help     -                             The command table (also --help)\n"
         << "-------------------------------------------------------------------------------\n"
         << "Data is kept in taskcli.db.\n";
}

int main(int argc, char** argv) {
    load();
    if (argc < 2) { help(); return 0; }
    string cmd = argv[1];
    if (cmd == "help" || cmd == "--help" || cmd == "-h") { help(); return 0; }
    if (cmd == "add") {
        if (argc < 6) { cout << "Usage: add <id> <title> <priority> <due>\n"; return 1; }
        int p = stoi(argv[4]);
        if (p < 1 || p > 3) { cout << "Refused: priority must be 1, 2 or 3\n"; return 1; }
        if (!addTask(stoi(argv[2]), argv[3], p, argv[5]))
            cout << "Refused: task id " << argv[2] << " already exists\n";
        else
            cout << "Added #" << argv[2] << " " << argv[3] << " (P" << p << ", due " << argv[5] << ")\n";
    } else if (cmd == "done") {
        if (argc < 3) { cout << "Usage: done <id>\n"; return 1; }
        if (markDone(stoi(argv[2]))) cout << "Closed #" << argv[2] << "\n";
        else cout << "No task with id " << argv[2] << "\n";
    } else if (cmd == "list") {
        listOpen();
    } else {
        cout << "Unknown command: " << cmd << "\n";
        help();
        return 1;
    }
    save();
    return 0;
}
