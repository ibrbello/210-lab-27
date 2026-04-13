// COMSC-210 | Lab 27 | Ibrahim Bello
#include <iostream>
#include <map>
#include <vector>
#include <tuple>
#include <string>
using namespace std;

int main_menu();
// Modular implementation
void increase_friendship( map<string, tuple<int, string, string>> &);
void decrease_friendship( map<string, tuple<int, string, string>> &);
void add_villager( map<string, tuple<int, string, string>> &);
void delete_villager( map<string, tuple<int, string, string>> &);
void search_for_villager(const map<string, tuple<int, string, string>> &);
void display_villagers(const map<string, tuple<int, string, string>> &);

int main() {
    // declarations
    // Three values: Friendship level, species, and catchphrase
    map<string, tuple<int, string, string>> villagerData;

    // insert elements into the map
    // note how the right-hand side of the assignment are the vector elements
    villagerData["Audie"] = make_tuple(5, "Human", "Good morning!");
    villagerData["Raymond"] = make_tuple(9, "Cat", "Meow!");
    villagerData.insert({"Marshal", make_tuple(1, "Dog", "Woof!")});

    cout << "Original list:" << endl;
    display_villagers(villagerData);

    // Main menu logic
    int choice;
    do {
        choice = main_menu();

        switch (choice) {
            case 1:
                increase_friendship(villagerData);
                display_villagers(villagerData);
                break;
            case 2:
                decrease_friendship(villagerData);
                display_villagers(villagerData);
                break;
            case 3:
                search_for_villager(villagerData);
                break;
            case 4:
                add_villager(villagerData);
                display_villagers(villagerData);
                break;
            case 5: 
                delete_villager(villagerData);
                display_villagers(villagerData);
                break;
            case 6:
                cout << "Goodbye!" << endl;;
                break;
            default:
                cout << "Invalid choice. Try again." << endl;
        }

    } while (choice != 6);


    // // access the map using a range-based for loop
    // cout << "Villagers and their data (range-based for loop):" << endl;
    // for (auto pair : villagerData) {
    //     cout << pair.first << ": " << endl;
    //     cout << "Friendship level: " <<  get<0>(pair.second) << endl;
    //     cout << "Species: " <<  get<1>(pair.second) << endl;
    //     cout << "Catchphrase: " <<  get<2>(pair.second) << endl;
    //     cout << endl;
    // }

    // // access the map using iterators
    // cout << "\nVillagers and their data (iterators):" << endl;
    // for (map<string, tuple<int, string, string>>::iterator it = villagerData.begin(); 
    //                                            it != villagerData.end(); ++it) {
    //     cout << it->first << ": ";
    //     cout << "Friendship level: " <<  get<0>(it->second) << endl;
    //     cout << "Species: " <<  get<1>(it->second) << endl;
    //     cout << "Catchphrase: " <<  get<2>(it->second) << endl;
    //     cout << endl;
    // }

    // // delete an element
    // villagerData.erase("Raymond");

    // // search for an element using .find() to avoid errors
    // string searchKey = "Audie";
    // auto it = villagerData.find(searchKey);
    // if (it != villagerData.end()) {  // the iterator points to beyond the end of the map
    //                                    // if searchKey is not found
    //     cout << "\nFound " << searchKey << "'s data: " << endl;
    //     cout << "Friendship level: " <<  get<0>(it->second) << endl;
    //     cout << "Species: " <<  get<1>(it->second) << endl;
    //     cout << "Catchphrase: " <<  get<2>(it->second) << endl;
    //     cout << endl;
    // } else
    //     cout << endl << searchKey << " not found." << endl;

    // // report size, clear, report size again to confirm map operations
    // cout << "\nSize before clear: " << villagerData.size() << endl;
    // villagerData.clear();
    // cout << "Size after clear: " << villagerData.size() << endl;

    return 0;
}

int main_menu() {
    int choice;
    cout << endl;
    cout << "Main Menu:" << endl;
    cout << "[1] Increase Friendship" << endl;
    cout << "[2] Decrease Friendship" << endl;
    cout << "[3] Search for a Villager" << endl;
    cout << "[4] Add a Villager" << endl;
    cout << "[5] Delete a Villager" << endl;
    cout << "[6] Exit" << endl;
    cout << "Choice --> ";
    cin >> choice;
    return choice; 

}

void increase_friendship( map<string, tuple<int, string, string>> & villagers) {
    // Assuming that the task is to increment all friendship levels by 1
    // Bounds checking
    bool hasTen = any_of(villagers.begin(), villagers.end(), [](auto& pair){ return get<0>(pair.second) >= 10;});
    if (hasTen) {
        cout << "One of the villagers has reached maximum friendship level, so it can't be increased further. "
        << endl;
        return;
    }

    for_each(villagers.begin(), villagers.end(), [](auto& pair){ get<0>(pair.second) += 1;});
}

void decrease_friendship( map<string, tuple<int, string, string>> & villagers) {
    // Assuming that the task is to decrease all friendship levels by 1
    // Bounds checking
    bool hasZero = any_of(villagers.begin(), villagers.end(), [](auto& pair){ return get<0>(pair.second) <= 0;});
    if (hasZero) {
        cout << "One of the villagers has reached minimum friendship level, so it can't be decreased further. "
        << endl;
        return;
    }
    for_each(villagers.begin(), villagers.end(), [](auto& pair){ get<0>(pair.second) -= 1;});
}

void add_villager( map<string, tuple<int, string, string>> & villagers) {
    tuple<int, string, string> newVillager;
    cout << "Adding villager: " << endl;
    cout << "Villager name: " << endl;
    string name;
    cin >> name;
    cout << "Friendship Level: " << endl;
    int fLevel;
    cin >> fLevel;
    cout << "Species: " << endl;
    string species;
    cin >> species;
    cin.ignore();
    cout << "Catchphrase " << endl;
    string catchphrase;
    getline(cin, catchphrase);

    // Create tuple and assign to newVillager, then insert into the map
    newVillager = make_tuple(fLevel, species, catchphrase);
    villagers.insert({name, newVillager});

}
void delete_villager( map<string, tuple<int, string, string>> & villagers) {
    // Ask the user which villager to remove, then remove by value if found

    // Make sure the map isn't empty
    int size = villagers.size();
    if (size == 0) {
        cout << "The map is empty." << endl;
        return;
    }
    
    string searchKey;
    cout << "Who do you want to delete from the map? ";
    cin >> searchKey;
    auto it = villagers.find(searchKey);
    if (it != villagers.end()) {  
        villagers.erase(searchKey);                               
        cout << searchKey << "has been deleted." << endl;
    } else
        cout << endl << searchKey << " not found." << endl;
}


void search_for_villager( const map<string, tuple<int, string, string>> & villagers) {
    string searchKey;
    cout << "Who do you want to search for? ";
    cin >> searchKey;
    auto it = villagers.find(searchKey);
    if (it != villagers.end()) {  // the iterator points to beyond the end of the map
                                       // if searchKey is not found
        cout << "\nFound " << searchKey << "'s data: " << endl;
        cout << "Friendship level: " <<  get<0>(it->second) << endl;
        cout << "Species: " <<  get<1>(it->second) << endl;
        cout << "Catchphrase: " <<  get<2>(it->second) << endl;
        cout << endl;
    } else
        cout << endl << searchKey << " not found." << endl;
}

void display_villagers(const map<string, tuple<int, string, string>> & villagers) {
    cout << endl;
    cout << "Villagers and their data (range-based for loop):" << endl;
    for (auto pair : villagers) {
        cout << pair.first << ": " << endl;
        cout << "Friendship level: " <<  get<0>(pair.second) << endl;
        cout << "Species: " <<  get<1>(pair.second) << endl;
        cout << "Catchphrase: " <<  get<2>(pair.second) << endl;
        cout << endl;
    }
    return;
}
