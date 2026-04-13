// COMSC-210 | Lab 27 | Ibrahim Bello
#include <iostream>
#include <map>
#include <vector>
#include <tuple>
#include <string>
using namespace std;

void main_menu();

void ();

int main() {
    // declarations
    // Three values: Friendship level, species, and catchphrase
    map<string, tuple<int, string, string>> villagerData;

    // insert elements into the map
    // note how the right-hand side of the assignment are the vector elements
    villagerData["Audie"] = make_tuple(5, "Human", "Good morning!");
    villagerData["Raymond"] = make_tuple(9, "Cat", "Meow!");
    villagerData.insert({"Marshal", make_tuple(1, "Dog", "Woof!")});

    // access the map using a range-based for loop
    cout << "Villagers and their data (range-based for loop):" << endl;
    for (auto pair : villagerData) {
        cout << pair.first << ": " << endl;
        cout << "Friendship level: " <<  get<0>(pair.second) << endl;
        cout << "Species: " <<  get<1>(pair.second) << endl;
        cout << "Catchphrase: " <<  get<2>(pair.second) << endl;
        cout << endl;
    }

    // access the map using iterators
    cout << "\nVillagers and their data (iterators):" << endl;
    for (map<string, tuple<int, string, string>>::iterator it = villagerData.begin(); 
                                               it != villagerData.end(); ++it) {
        cout << it->first << ": ";
        cout << "Friendship level: " <<  get<0>(it->second) << endl;
        cout << "Species: " <<  get<1>(it->second) << endl;
        cout << "Catchphrase: " <<  get<2>(it->second) << endl;
        cout << endl;
    }

    // delete an element
    villagerData.erase("Raymond");

    // search for an element using .find() to avoid errors
    string searchKey = "Audie";
    auto it = villagerData.find(searchKey);
    if (it != villagerData.end()) {  // the iterator points to beyond the end of the map
                                       // if searchKey is not found
        cout << "\nFound " << searchKey << "'s data: " << endl;
        cout << "Friendship level: " <<  get<0>(it->second) << endl;
        cout << "Species: " <<  get<1>(it->second) << endl;
        cout << "Catchphrase: " <<  get<2>(it->second) << endl;
        cout << endl;
    } else
        cout << endl << searchKey << " not found." << endl;

    // report size, clear, report size again to confirm map operations
    cout << "\nSize before clear: " << villagerData.size() << endl;
    villagerData.clear();
    cout << "Size after clear: " << villagerData.size() << endl;

    return 0;
}
