 IaC Dependency Planner
Simulating Terraform's Infrastructure Planning Engine
 A Data Structures course project built in C++ that simulates how Terraform plans and applies cloud infrastructure changes safely.



 What is This Project?

When building cloud applications, services like databases, servers, and networks must be created in a specific order. Creating them in the wrong order crashes the system.

This project simulates how **Terraform** (a real cloud tool) solves this problem using core Data Structures and Algorithms.



   What It Does

 Add cloud resources and their dependencies
 Automatically find the safe creation order
 Detect circular dependencies before they cause problems
 Apply resources one by one in correct order
 Undo the last created resource (rollback)
 Destroy all resources in reverse order
 Analyze which resources are affected by one failure



 Data Structures Used

| Data Structure | How It Is Used |
|---|---|
| **Array / Vector** | Stores all resources and dependencies |
| **Stack** | Rollback — undo the last applied resource |
| **Queue** | BFS traversal inside topological sort |
| **Graph** | Resources = nodes, dependencies = edges |
| **DFS** | Detects circular dependencies |
| **BFS** | Impact analysis and topological sort |

## ▶️ How to Run

### C++ CLI

First open your terminal in VS Code and go into the src folder:
```bash
cd src
```

Then compile the project:
```bash
g++ -std=c++17 -o iac_planner main.cpp
```

Then run it:
```bash
.\iac_planner.exe
```

You will see the `iac>` prompt — now you can start typing commands.

### GUI

Just double click `gui/index.html` and it opens in your browser.
No installation, no setup — works instantly.

---

## 💻 Commands You Can Use

Once the program is running, here are all the commands you can type:

- `demo` — loads a ready-made AWS infrastructure with 9 resources and 12 dependencies so you can test everything immediately
- `plan` — shows you the safe order to create all resources using Topological Sort
- `apply` — actually creates all resources one by one in the correct order
- `rollback` — undoes the last created resource using a Stack
- `destroy` — removes all resources in reverse order
- `impact <name>` — uses BFS to show which resources will be affected if this one fails
- `cycle` — uses DFS to check if any circular dependency exists
- `list` — shows all your resources and their current status
- `add <name> <type>` — adds a new resource, for example `add mydb RDS`
- `dep <from> <to>` — adds a dependency, for example `dep vpc subnet`
- `help` — shows all available commands
- `exit` — closes the program
