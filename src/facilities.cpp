#include "facilities.h"

Facilities::Facilities(string facilityID, string facilityName, string facilityBuilding, string facilityCategory){
    id = facilityID;
    name = facilityName;
    building = facilityBuilding;
    category = facilityCategory;
}

string Facilities::getID() const{
    return id;
}

string Facilities::getName() const{
    return name;
}

string Facilities::getBuilding() const{
    return building;
}

string Facilities::getCategory() const{
    return category;
}

void Facilities::display() const{
    cout << "Facility ID: " << id << endl;
    cout << "Facility Name: " << name << endl;
    cout << "Building: " << building << endl;
    cout << "Category: " << category << endl;
    cout << "-----------------------------" << endl;
}
