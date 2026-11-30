#include <iostream>
#include <string>

#include "../include/CampusGraph.h"
#include "../include/DepartmentTree.h"
#include "../include/faclilitiesManager.h"
#include "../include/Utils.h"

using namespace std;

static bool inputClosed = false;

static string promptLine(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) {
        inputClosed = true;
        return "";
    }
    return Utils::trim(line);
}

static bool readChoice(int& choice) {
    string text = promptLine("Enter choice: ");
    if (inputClosed) return false;
    if (text.empty()) {
        cout << "Error: please enter a number from the menu." << endl;
        return false;
    }
    if (text.size() > 6) {
        cout << "Error: '" << text << "' is not a valid menu choice." << endl;
        return false;
    }
    for (size_t i = 0; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') {
            cout << "Error: '" << text << "' is not a valid number. Enter a number from the menu." << endl;
            return false;
        }
    }
    choice = stoi(text);
    return true;
}

static void printMenu() {
    cout << endl;
    cout << "===== Smart Campus Navigation and Facility Analytics =====" << endl;
    cout << "1. View all facilities" << endl;
    cout << "2. Search facility by ID" << endl;
    cout << "3. Search facility by name" << endl;
    cout << "4. Search facility by category" << endl;
    cout << "5. View campus graph" << endl;
    cout << "6. Display graph counts and degrees" << endl;
    cout << "7. Find reachable buildings (BFS)" << endl;
    cout << "8. Find shortest path (BFS)" << endl;
    cout << "9. Add department" << endl;
    cout << "10. Search department" << endl;
    cout << "11. Display department hierarchy" << endl;
    cout << "12. Preorder traversal" << endl;
    cout << "13. Postorder traversal" << endl;
    cout << "14. Level-order traversal" << endl;
    cout << "15. Department statistics" << endl;
    cout << "16. Facility category report" << endl;
    cout << "17. Graph connectivity report" << endl;
    cout << "0. Exit" << endl;
}

static string joinPath(const string& dir, const string& file) {
    if (dir.empty()) return file;
    char last = dir[dir.size() - 1];
    return (last == '/' || last == '\\') ? dir + file : dir + "/" + file;
}

static void printSummary(const string& file, int accepted, int rejected) {
    cout << "Load Summary: " << file << " | Accepted: " << accepted
         << " | Rejected: " << rejected << endl;
}

static void addDepartmentFromMenu(DepartmentTree& tree) {
    string name = promptLine("Enter new department name: ");
    if (name.empty()) {
        if (!inputClosed) cout << "Error: department name cannot be blank." << endl;
        return;
    }
    string parent;
    if (tree.isEmpty()) {
        cout << "The tree is empty, so '" << name << "' will become the root." << endl;
    } else {
        parent = promptLine("Enter parent department name: ");
        if (parent.empty()) {
            if (!inputClosed) cout << "Error: parent name cannot be blank." << endl;
            return;
        }
    }
    string reason;
    if (tree.addDepartment(name, parent, reason)) {
        cout << "Added department: " << name << endl;
    } else {
        cout << "Error: could not add department: " << reason << endl;
    }
}

int main(int argc, char* argv[]) {

    string dataDir = (argc > 1) ? argv[1] : "data";

    CampusGraph graph;
    FacilitiesManager facilities;
    DepartmentTree departments;
    int accepted = 0, rejected = 0;

    cout << "Loading data from '" << dataDir << "'..." << endl;

    graph.loadBuildings(joinPath(dataDir, "buildings.txt"));
    graph.loadConnections(joinPath(dataDir, "connections.txt"));
    facilities.loadFacilities(joinPath(dataDir, "facilities.txt"), graph.getBuildings());

    departments.loadFromFile(joinPath(dataDir, "departments.txt"), accepted, rejected);
    printSummary(joinPath(dataDir, "departments.txt"), accepted, rejected);

    int choice = -1;
    while (!inputClosed) {
        printMenu();
        if (!readChoice(choice)) continue;

        switch (choice) {
        case 1:
            facilities.displayFacilities();
            break;
        case 2: {
            string id = promptLine("Enter facility ID: ");
            if (!inputClosed) facilities.searchByID(id);
            break;
        }
        case 3: {
            string name = promptLine("Enter facility name: ");
            if (inputClosed) break;
            if (name.empty()) cout << "Error: facility name cannot be blank." << endl;
            else facilities.searchByName(name);
            break;
        }
        case 4: {
            string category = promptLine("Enter facility category: ");
            if (inputClosed) break;
            if (category.empty()) cout << "Error: category cannot be blank." << endl;
            else facilities.searchByCatagory(category);
            break;
        }
        case 5:
            graph.displayGraph();
            break;
        case 6:
            graph.displayStatistics();
            break;
        case 7: {
            string start = promptLine("Enter starting building: ");
            if (inputClosed) break;
            if (start.empty()) cout << "Error: building name cannot be blank." << endl;
            else graph.breadthFirstSearch(start);
            break;
        }
        case 8: {
            string start = promptLine("Enter starting building: ");
            if (inputClosed) break;
            if (start.empty()) {
                cout << "Error: building name cannot be blank." << endl;
                break;
            }
            string destination = promptLine("Enter destination building: ");
            if (inputClosed) break;
            if (destination.empty()) cout << "Error: building name cannot be blank." << endl;
            else graph.findShortestPath(start, destination);
            break;
        }
        case 9:
            addDepartmentFromMenu(departments);
            break;
        case 10: {
            string name = promptLine("Enter department name to search: ");
            if (inputClosed) break;
            if (name.empty()) cout << "Error: department name cannot be blank." << endl;
            else departments.displaySearchResult(name);
            break;
        }
        case 11:
            departments.displayHierarchy();
            break;
        case 12:
            departments.displayPreorder();
            break;
        case 13:
            departments.displayPostorder();
            break;
        case 14:
            departments.displayLevelOrder();
            break;
        case 15:
            departments.displayStatistics();
            break;
        case 16:
            facilities.displayCategoryReport();
            break;
        case 17:
            graph.displayConnectivityReport();
            break;
        case 0:
            cout << "Goodbye." << endl;
            return 0;
        default:
            cout << "Error: " << choice << " is not on the menu. Enter a number from 0 to 17." << endl;
        }
    }
    return 0;
}
