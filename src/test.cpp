#include "faclilitiesManager.h"


int main(){

    FacilitiesManager manager;

    //replace this list with accepted buildings from Buildings Manager
    vector<string> acceptedBuildings = {"Library", "Student Union", "Science Building", "Engineering Building", "Business Building", "Gym"};

    //load facilities
    manager.loadFacilities("data/facilities.txt", acceptedBuildings);

    int choice;
    string searchInput;

    do{
        cout << endl << "========== CAMPUS FACILITY SYSTEM ==========" << endl;
        cout << "1. Display All Facilities" << endl;
        cout << "2. Search Facility by ID" << endl;
        cout << "3. Display Hash Table Statistics" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter choice: ";

        cin >> choice;

        switch (choice) {

            case 1:
                manager.displayFacilities();
                break;

            case 2:
                cout << "Enter Facility ID: ";
                getline(cin, searchInput);

                manager.searchByID(searchInput);
                break;

            case 3:
                cout << "Enter Complete Facility Name: ";
                getline(cin, searchInput);

                manager.searchByID(searchInput);
                break;

            case 4:
                cout << "Enter Complete Category: ";
                getline(cin, searchInput);

                manager.searchByID(searchInput);
                break;

            case 5:
                manager.displayHashStatistics();
                break;

            case 6:
                cout << "Exiting program.\n";
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }

    }while(choice != 6);

    return 0;
}