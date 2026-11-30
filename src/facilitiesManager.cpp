
#include <sstream>
#include <fstream>
#include <iomanip>
#include "faclilitiesManager.h"

string FacilitiesManager::trim(string value){
    size_t start = value.find_first_not_of(" \t\r\n");

    if(start == string::npos){
        return "";
    }

    size_t end = value.find_last_not_of(" \t\r\n");

    return value.substr(start, end - start + 1);
}

string FacilitiesManager::normalize(string value){
    value = trim(value);

    for(char& c : value){
        c = toupper(static_cast<unsigned char>(c));
    }

    return value;
}

//facility IDs must have F followed by 3 digits
bool FacilitiesManager::validID(string id){
    id = normalize(id);

    if(id.length() != 4 || id[0] != 'F'){
        return false;
    }

    for(int i = 1; i < 4; i++){
        if(!isdigit(static_cast<unsigned char>(id[i]))){
            return false;
        }
    }

    return true;
}

//find accept building and return its official spelling
string FacilitiesManager::findBuilding(string building, const vector<string>& acceptedBuildings){
    string target = normalize(building);
    
    for(string accepted : acceptedBuildings){
        if(normalize(accepted) == target){
            return accepted;
        }
    }

    return "";
}

void FacilitiesManager::loadFacilities(string fileName, const vector<string>& acceptedBuildings){
    ifstream file(fileName);

    int accepted = 0;
    int rejected = 0;

    if(!file.is_open()){
        cout << "ERROR: Could not open file: " << fileName << endl;

        cout << "Load Summary: " << fileName << " | Accepted: 0 | Rejected: 0" << " | Capacity: " << hashTable.getCapacity() << " | Entries: " << hashTable.getEntries() << " | Collisions: " << hashTable.getCollisions() << endl;

        return;
    }

    string line;
    int lineNumber = 0;

    while (getline(file, line)){
        lineNumber++;

        line = trim(line);

        //ignor blank lines and comments
        if(line.empty() || line[0] == '#'){
            continue;
        }

        vector<string> fields;
        string field;
        stringstream ss(line);

        while(getline(ss, field, '|')){
            fields.push_back(trim(field));
        }

        //Check for exactly four fields
        if(fields.size() != 4){
            cout << "WARNING: " << fileName << " line " << lineNumber << ": Incorrect number of fields" << endl;

            rejected++;
            continue;
        }

        string id = normalize(fields[0]);
        string name = fields[1];
        string building = fields[2];
        string category = fields[3];

        //validate ID format
        if(!validID(id)){
            cout << "WARNING: " << fileName << " line " << lineNumber << ": Invlaid facility ID" << endl;

            rejected++;
            continue;
        }

        //check for duplicate IDs
        if(hashTable.contains(id, facilities)){
            cout << "WARNING: " << fileName << " line " << lineNumber << ": Duplicate facility ID " << id << endl;

            rejected++;
            continue;
        }

        //validate building reference
        string acceptedBuilding = findBuilding(building, acceptedBuildings);

        if(acceptedBuilding.empty()){
            cout << "WARNING: " << fileName << " line " << lineNumber << ": Building does not exist" << endl;

            rejected++;
            continue;
        }

        //create facility
        Facilities newFacility(id, name, acceptedBuilding, category);

        //preserve accepted file order
        int facilityIndex = facilities.size();
        facilities.push_back(newFacility);

        //insert into has table
        hashTable.insert(id, facilityIndex, facilities);

        //record category spelling only for accepted records
        bool categoryExists = false;

        for(string existing : categories){
            if(normalize(existing) == normalize(category)){
                categoryExists = true;
                break;
            }
        }

        if(!categoryExists){
            categories.push_back(category);
        }

        accepted++;
    }

    file.close();

    //LOAD-4 and HASH-7 su,,ary
    cout << "Load Summary: " << fileName << " | Accepted: " << accepted << " | Rejected: " << rejected << " | Capacity: " << hashTable.getCapacity() << " | Entries: " << hashTable.getEntries() << " | Collisions: " << hashTable.getCollisions() << endl;
}

//display all accepted facilities
void FacilitiesManager::displayFacilities(){
    cout << endl << "========== FACILITIES DATABASE ==========" << endl;

    if(facilities.empty()){
        cout << "No facilities are currently loaded" << endl;
        return;
    }

    for(Facilities facility : facilities){
        facility.display();
    }

    cout << "Total Facilities: " << facilities.size() << endl;
}

//search by facility ID
void FacilitiesManager::searchByID(string id){
    id = normalize(id);

    cout << endl << "========== FACILITY SEARCH ==========" << endl;

    if(!validID(id)){
        cout << "Invalid facility ID format" << endl;
        cout << "Expected format: F followed by 3 digits" << endl;
        return;
    }

    int index = hashTable.search(id, facilities);

    if(index == -1){
        cout << "Facility " << id << " was not found" << endl;
        return;
    }

    cout << "Facility Found" << endl;

    facilities[index].display();
}

void FacilitiesManager::searchByName(string name){
    name = normalize(name);

    cout << endl << "========== SEARCH BY FACILITY NAME ==========" << endl;

    if(name.empty()){
        cout << "Facility name cannot be empty" << endl;
        return;
    }

    int matchCount = 0;

    //scan facilitiesin origional file order
    for(const Facilities& facility : facilities){
        if(normalize(facility.getName()) == name){
            facility.display();
            matchCount++;
        }
    }

    if(matchCount == 0){
        cout << "No facilities found with that exact name" << endl;
    }

    cout << "Total Matcges: " << matchCount << endl;
}

void FacilitiesManager::searchByCatagory(string category){
    category = normalize(category);

    cout << endl << "========== SEARCH BY CATEGORY ==========" << endl;

    if(category.empty()){
        cout << "Category cannot be empty" << endl;
        return;
    }

    int matchCount = 0;

    for(const Facilities& facility : facilities){
        if(normalize(facility.getCategory()) == category){
            facility.display();
            matchCount++;
        }
    }

    if(matchCount == 0){
        cout << "No facilities found in that exact category" << endl;
    }

    cout << "Total Matches: " << matchCount << endl;
}

void FacilitiesManager::displayHashStatistics(){
    cout << endl << "========== HASH TABLE STATISTICS ==========" << endl;

    cout << "Capacity: " << hashTable.getCapacity() << endl;
    cout << "Entries: " << hashTable.getEntries() << endl;
    cout << "Collisions: " << hashTable.getCollisions() << endl;
}

int FacilitiesManager::getFacilityCount(){
    return facilities.size();
}

vector<Facilities> FacilitiesManager::getFacilities(){
    return facilities;
}
void FacilitiesManager::displayCategoryReport(){
    cout << endl << "========== FACILITY CATEGORY REPORT ==========" << endl;

    if(facilities.empty()){
        cout << "No facilities are available" << endl;
        cout << "Total: 0" << endl;
        return;
    }

    int total = facilities.size();

    cout << left << setw(28) << "Category" << setw(8) << "Count" << "Percentage" << endl;

    for(const string& category : categories){
        int count = 0;

        for(const Facilities& facility : facilities){
            if(normalize(facility.getCategory()) == normalize(category)){
                count++;
            }
        }

        double percent = 100.0 * count / total;

        cout << left << setw(28) << category << setw(8) << count
             << fixed << setprecision(1) << percent << "%" << endl;
    }

    cout << left << setw(28) << "Total" << setw(8) << total << "100.0%" << endl;
}
