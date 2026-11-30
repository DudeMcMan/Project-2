#ifndef FACILITIESMANAGER_H
#define FACILITIESMANAGER_H

#include "facilitiesHashTable.h"

class FacilitiesManager{
    
    private:
        vector<Facilities> facilities;

        FacilitiesHashTable hashTable;

        vector<string> categories;

    public:
        string trim(string value);
        
        string normalize(string value);

        bool validID(string id);

        string findBuilding(string building, const vector<string>& acceptedBuildings);

        void loadFacilities(string fileName, const vector<string>& acceptedBuildings);

        void displayFacilities();

        void searchByID(string id);

        void searchByName(string name);

        void searchByCatagory(string category);

        void displayHashStatistics();

        int getFacilityCount();

        vector<Facilities> getFacilities();
};







#endif