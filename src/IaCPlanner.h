#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Resource {
    string name;
    string type;
    string status;
};

struct Dependency {
    string from;
    string to;
};

struct Planner {

    vector<Resource>   resources;
    vector<Dependency> deps;
    vector<string>     rollback;

    int find(string name) {
        for (int i = 0; i < resources.size(); i++)
            if (resources[i].name == name) return i;
        return -1;
    }

    vector<string> neighbors(string name) {
        vector<string> result;
        for (int i = 0; i < deps.size(); i++)
            if (deps[i].from == name)
                result.push_back(deps[i].to);
        return result;
    }

    void addResource(string name, string type) {
        if (find(name) != -1) {
            cout << "  Error: " << name << " already exists.\n";
            return;
        }
        Resource r;
        r.name = name; r.type = type; r.status = "pending";
        resources.push_back(r);
        cout << "  + Added: " << name << " (" << type << ")\n";
    }

    void addDependency(string from, string to) {
        if (find(from) == -1) { cout << "  Error: " << from << " not found.\n"; return; }
        if (find(to)   == -1) { cout << "  Error: " << to   << " not found.\n"; return; }
        Dependency d; d.from = from; d.to = to;
        deps.push_back(d);
        cout << "  -> " << from << " before " << to << "\n";
    }

    vector<string> topoSort() {
        vector<string> inZero;
        for (int i = 0; i < resources.size(); i++) {
            int count = 0;
            for (int j = 0; j < deps.size(); j++)
                if (deps[j].to == resources[i].name) count++;
            if (count == 0) inZero.push_back(resources[i].name);
        }

        vector<string> queue = inZero;
        vector<string> done;
        vector<string> order;

        while (!queue.empty()) {
            string curr = queue.front();
            queue.erase(queue.begin());
            order.push_back(curr);
            done.push_back(curr);

            vector<string> nb = neighbors(curr);
            for (int i = 0; i < nb.size(); i++) {
                int remaining = 0;
                for (int j = 0; j < deps.size(); j++) {
                    if (deps[j].to == nb[i]) {
                        bool found = false;
                        for (int k = 0; k < done.size(); k++)
                            if (done[k] == deps[j].from) found = true;
                        if (!found) remaining++;
                    }
                }
                if (remaining == 0) queue.push_back(nb[i]);
            }
        }

        if (order.size() != resources.size()) return vector<string>();
        return order;
    }

    bool dfs(string node, vector<string>& visited, vector<string>& recStack) {
        visited.push_back(node);
        recStack.push_back(node);
        vector<string> nb = neighbors(node);
        for (int i = 0; i < nb.size(); i++) {
            bool inVisited = false, inStack = false;
            for (int j = 0; j < visited.size();  j++) if (visited[j]  == nb[i]) inVisited = true;
            for (int j = 0; j < recStack.size(); j++) if (recStack[j] == nb[i]) inStack   = true;
            if (!inVisited && dfs(nb[i], visited, recStack)) return true;
            if (inStack) return true;
        }
        for (int i = 0; i < recStack.size(); i++)
            if (recStack[i] == node) { recStack.erase(recStack.begin()+i); break; }
        return false;
    }

    bool hasCycle() {
        vector<string> visited, recStack;
        for (int i = 0; i < resources.size(); i++) {
            bool seen = false;
            for (int j = 0; j < visited.size(); j++)
                if (visited[j] == resources[i].name) seen = true;
            if (!seen && dfs(resources[i].name, visited, recStack)) return true;
        }
        return false;
    }

    void plan() {
        vector<string> order = topoSort();
        if (order.empty()) { cout << "  PLAN FAILED: Cycle detected!\n"; return; }
        cout << "\n  Terraform Plan:\n";
        for (int i = 0; i < order.size(); i++) {
            resources[find(order[i])].status = "planned";
            cout << "  " << (i+1) << ". + " << order[i] << "\n";
        }
        cout << "  Plan: " << order.size() << " resource(s) to add.\n\n";
    }

    void apply() {
        vector<string> order = topoSort();
        if (order.empty()) { cout << "  APPLY FAILED: Cycle detected!\n"; return; }
        cout << "\n  Applying...\n";
        for (int i = 0; i < order.size(); i++) {
            resources[find(order[i])].status = "applied";
            rollback.push_back(order[i]);
            cout << "  + " << order[i] << " ... created\n";
        }
        cout << "  Apply complete!\n\n";
    }

    void doRollback() {
        if (rollback.empty()) { cout << "  Nothing to rollback.\n"; return; }
        string name = rollback.back();
        rollback.pop_back();
        resources[find(name)].status = "destroyed";
        cout << "  - " << name << " ... destroyed\n";
    }

    void destroy() {
        vector<string> order = topoSort();
        if (order.empty()) { cout << "  Cycle detected!\n"; return; }
        cout << "\n  Destroying...\n";
        for (int i = order.size()-1; i >= 0; i--) {
            resources[find(order[i])].status = "destroyed";
            cout << "  - " << order[i] << " ... destroyed\n";
        }
        rollback.clear();
        cout << "  Destroy complete.\n\n";
    }

    void impact(string start) {
        if (find(start) == -1) { cout << "  Not found.\n"; return; }
        vector<string> queue = {start};
        vector<string> visited = {start};
        cout << "\n  Impact from '" << start << "':\n";
        int step = 0;
        while (!queue.empty()) {
            string curr = queue.front();
            queue.erase(queue.begin());
            cout << "  " << step++ << ". " << curr << "\n";
            vector<string> nb = neighbors(curr);
            for (int i = 0; i < nb.size(); i++) {
                bool seen = false;
                for (int j = 0; j < visited.size(); j++)
                    if (visited[j] == nb[i]) seen = true;
                if (!seen) { visited.push_back(nb[i]); queue.push_back(nb[i]); }
            }
        }
        cout << "  " << (step-1) << " resource(s) affected.\n\n";
    }

    void cycleCheck() {
        if (hasCycle()) cout << "  CYCLE DETECTED!\n";
        else            cout << "  No cycles found.\n";
    }

    void list() {
        if (resources.empty()) { cout << "  No resources.\n"; return; }
        cout << "\n  NAME             TYPE        STATUS\n";
        cout << "  ─────────────────────────────────────\n";
        for (int i = 0; i < resources.size(); i++)
            printf("  %-16s %-12s %s\n",
                resources[i].name.c_str(),
                resources[i].type.c_str(),
                resources[i].status.c_str());
        cout << "\n";
    }

    void demo() {
        resources.clear(); deps.clear(); rollback.clear();

        addResource("vpc",           "VPC");
        addResource("subnet",        "Subnet");
        addResource("security_grp",  "SecurityGroup");
        addResource("rds",           "RDS");
        addResource("ec2_backend",   "EC2");
        addResource("ec2_frontend",  "EC2");
        addResource("s3_assets",     "S3");
        addResource("load_balancer", "ALB");
        addResource("dns",           "Route53");

        addDependency("vpc",           "subnet");
        addDependency("vpc",           "security_grp");
        addDependency("subnet",        "rds");
        addDependency("subnet",        "ec2_backend");
        addDependency("subnet",        "ec2_frontend");
        addDependency("security_grp",  "rds");
        addDependency("security_grp",  "ec2_backend");
        addDependency("rds",           "ec2_backend");
        addDependency("ec2_backend",   "load_balancer");
        addDependency("ec2_frontend",  "load_balancer");
        addDependency("s3_assets",     "ec2_frontend");
        addDependency("load_balancer", "dns");

        cout << "\n  Demo loaded! Try: plan, apply, impact load_balancer\n\n";
    }
};