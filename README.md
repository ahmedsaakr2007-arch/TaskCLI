# TaskCLI

A task list in the terminal for one person's own work: add a task with a priority and a due date, close it, and see the open work sorted so the urgent things come first. Written as a small C++17 exercise in sorting and plain-text storage.

## Build and run

```
g++ -std=c++17 -O2 -o taskcli taskcli.cpp
./taskcli --help
```

Single source file, no dependencies.

## Commands

This is the same table `./taskcli --help` prints:

| Command | Arguments | What it does |
|---|---|---|
| `add` | `<id> <title> <priority> <due>` | Adds a task. Priority 1 high, 2 normal, 3 low; due date `YYYY-MM-DD` |
| `done` | `<id>` | Closes a task |
| `list` | - | Open tasks in fixed columns: priority, id, due date, title, sorted by priority then due date. Anything past its due date is marked `[overdue]` |
| `help` | - | The command table (also `--help`) |

The help screen itself, real output of the build above:

```
TaskCLI - console task manager
Usage: ./taskcli <command> [arguments]

Command  Arguments                     What it does
-------------------------------------------------------------------------------
add      <id> <title> <priority> <due> Adds a task. Priority 1 high, 2 normal, 3 low;
                                       due date YYYY-MM-DD
done     <id>                          Closes a task
list     -                             open tasks in fixed columns: priority, id,
                                       due date, title, sorted by priority then due
                                       date. Anything past its due date is marked
                                       [overdue]
help     -                             The command table (also --help)
-------------------------------------------------------------------------------
Data is kept in taskcli.db.
```

## Worked example

Real output of the build above, run in an empty folder on 2026-12-10, which is why two tasks show as overdue:

```
$ ./taskcli add 1 "Finish portfolio site" 1 2026-12-02
Added #1 Finish portfolio site (P1, due 2026-12-02)
$ ./taskcli add 2 "Reply to client" 1 2026-12-20
Added #2 Reply to client (P1, due 2026-12-20)
$ ./taskcli add 3 "Refactor parser" 2 2026-12-05
Added #3 Refactor parser (P2, due 2026-12-05)
$ ./taskcli done 2
Closed #2
$ ./taskcli list
PRI ID   Due         Title
---------------------------------------------------------------
P1  1    2026-12-02  Finish portfolio site   [overdue]
P2  3    2026-12-05  Refactor parser   [overdue]
---------------------------------------------------------------
Open: 2   Today: 2026-12-10
```

## Data

Saved to `taskcli.db` next to the program, one line per task. Delete the file to start clean. Overdue is judged against the date on the machine that runs it, so the same file marks more tasks overdue tomorrow.

## What it does not do

No reminders, no tags or projects, no editing a task after it is added, and one user per file.

## Licence

MIT, in [LICENSE](LICENSE).

## Author

Ahmed Sakr - [GitHub](https://github.com/ahmedsaakr2007-arch) - [LinkedIn](https://www.linkedin.com/in/ahmed-sakr-b8b1473a2)
