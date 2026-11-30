// main.cpp
// Purpose: load data files and run the Milestone 1 menu.
// Author: All members - Jake, Shreyas, Samuel 

#include <iostream>
#include <string>
#include "CampusGraph.h"
#include "Utils.h"
// Member A --- #include facility / hash table headers here
#include "HashTable.h"
#include "DepartmentTree.h"

using namespace std;

//Our final menu
static void printMenu() {
    cout << "\n===== Campus Menu =====\n"
        << "1. View all facilities\n"
        << "2. Search facility by ID\n"
        << "3. Search facility by name\n"
        << "4. Search facility by category\n"
        << "5. View campus graph\n"
        << "6. Display graph counts and degrees\n"
        << "7. Find reachable buildings (BFS)\n"
        << "8. Find shortest path (BFS)\n"
        << "9. Add department\n"
        << "10. Search department\n"
        << "11. Display department hierarchy\n"
        << "12. Run preorder traversal\n"
        << "13. Postorder traversal\n"
        << "14. Level-order traversal\n"
        << "15. Deaprtment statistics\n"
        << "16. Facility Category report\n"
        << "17. Graph connectivity report\n"
        << "18. Exit\n"
        << "Choice: ";
}

// read choice 0-18; -1 invalid, -2 EOF
static int readChoice() {
    string line;
    if (!getline(cin, line)) return -2;
    line = trim(line);
    if (line.empty() || line.size() > 2) return -1;
    for (size_t i = 0; i < line.size(); ++i) {
        if (line[i] < '0' || line[i] > '9') return -1;
    }
    int n = stoi(line);
    return (n >= 0 && n <= 18) ? n : -1;
}

// prompt for a name; false + error if blank
// Member A --- use for ID prompt
static bool readName(const string& prompt, string& out) {
    cout << prompt;
    if (!getline(cin, out)) {
        out.clear();
        return false;
    }
    out = trim(out);
    if (out.empty()) {
        cout << "Error: name cannot be blank.\n";
        return false;
    }
    return true;
}

int main(int argc, char* argv[]) {
    // NFR-10: optional data dir
    string dir = (argc > 1) ? argv[1] : "data";
    if (dir.empty()) dir = "data";
    char last = dir[dir.size() - 1];
    if (last != '/' && last != '\\') dir += '/';

    CampusGraph graph;
    // Member A --- declare facility list + HashTable here
    HashTable facilities;
    DepartmentTree tree;

    // load order: buildings, connections, facilities, departments
    graph.loadBuildings(dir + "buildings.txt");
    graph.loadConnections(dir + "connections.txt");
    // Member A --- load dir + "facilities.txt" here (pass graph for building checks)
    facilities.loadFacilities(dir + "facilities.txt", graph);
    tree.loadDepartments(dir + "departments.txt");

    while (true) {
        printMenu();
        int choice = readChoice();
        if (choice == -2) {  // EOF
            cout << "\nGoodbye.\n";
            break;
        }

        string name;
        switch (choice) {
            case 1:
                // Member A --- view all facilities
                facilities.displayAll();
                break;
            case 2:
                // Member A --- search facility by ID
                if (readName("Enter facility ID: ", name))
                    facilities.findID(name);
                break;
            case 3:
                // Member A -- search facility by name
                if (readName("Enter facility Name: ", name))
                    facilities.findFacName(name);
                break;            
            case 4:
                // Member A -- search facility by category
                if (readName("Enter facility Category: ", name))
                    facilities.findCat(name);
                break;
            case 5:
                graph.displayGraph();
                break;
            case 6:
                graph.displayCounts();
                break;
            case 7:
                if (readName("Enter starting building: ", name))
                    graph.displayReachable(name);
                break;
            case 8:
                if (readName("Enter starting building: ", name)) {
                    string dest;
                    if (readName("Enter destination building: ", dest))
                        graph.displayShortestPath(name, dest);
                }
                break;
            case 9:
                if (readName("Enter department name: ", name)) {
                    string parent, error;
                    bool isRoot = tree.isEmpty();
                    // empty tree, new department becomes the root, parent is not prompted
                    if (isRoot || readName("Enter parent department: ", parent)) {
                        if (tree.addDepartment(name, parent, error))
                            cout << "Added department \"" << name
                                 << (isRoot ? "\" as the root.\n" : "\" under \"" + parent + "\".\n");
                        else
                            cout << "Error: " << error << "\n";
                    }
                }
                break;
            case 10:
                if (readName("Enter department name: ", name)){
                    tree.displayDepartment(name);
                }
                break;
            case 11:
                tree.displayHierarchy();
                break;
            case 12:
                tree.displayPreorder();
                break;
            case 13:
                tree.displayPostorder();
                break;
            case 14:
                tree.displayLevelorder();
                break;
            case 15:
                tree.displayStatistics();
                break;
            case 16:
                //Member A --- facility category report
                facilities.FacCatReport();
                break;
            case 17:
                graph.displayConnectivity();
                break;
            case 0: //I know it seems off but the instructions say option 0 also exits
            case 18:
                cout << "Goodbye.\n";
                return 0;
            default:
                cout << "Error: invalid choice. Enter a number from 0 to 18.\n";
                break;
        }
    }
    return 0;
}
