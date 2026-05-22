#include <iostream>
#include <string>
#include "IaCPlanner.h"

using namespace std;

void printBanner() {
    cout << "\n";
    cout << "=========================================\n";
    cout << "     Cloud Infrastructure Planner\n";
    cout << "=========================================\n";
}

void printHelp() {
    cout << "  Commands:\n";
    cout << "  demo               Load sample infrastructure\n";
    cout << "  add  <name> <type> Add a new resource\n";
    cout << "  dep  <from> <to>   Add a dependency\n";
    cout << "  plan               Show safe creation order\n";
    cout << "  apply              Create all resources\n";
    cout << "  rollback           Undo last created resource\n";
    cout << "  destroy            Destroy all resources\n";
    cout << "  impact <name>      Show affected resources\n";
    cout << "  cycle              Check circular dependencies\n";
    cout << "  list               Show all resources\n";
    cout << "  help               Show this menu\n";
    cout << "  exit               Quit the program\n";
}

int main() {

    Planner planner;

    printBanner();
    printHelp();

    string command;

    while (true) {

        cout << "iac> ";
        cin >> command;

        if (command == "exit") {
            cout << "\n  Goodbye!\n\n";
            break;

        } else if (command == "help") {
            printHelp();

        } else if (command == "demo") {
            planner.demo();

        } else if (command == "add") {
            string name, type;
            cin >> name >> type;
            planner.addResource(name, type);

        } else if (command == "dep") {
            string from, to;
            cin >> from >> to;
            planner.addDependency(from, to);

        } else if (command == "plan") {
            planner.plan();

        } else if (command == "apply") {
            planner.apply();

        } else if (command == "rollback") {
            planner.doRollback();

        } else if (command == "destroy") {
            planner.destroy();

        } else if (command == "impact") {
            string name;
            cin >> name;
            planner.impact(name);

        } else if (command == "cycle") {
            planner.cycleCheck();

        } else if (command == "list") {
            planner.list();

        } else {
            cout << "  Unknown command. Type 'help' to see all commands.\n";
        }
    }

    return 0;
}