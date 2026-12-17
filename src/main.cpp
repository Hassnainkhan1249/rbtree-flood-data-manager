#include <iostream>
#include <string>
#include "RBTree.h"

using namespace std;

int main() {
    RBTree tree;
    tree.loadFromFile("flood_data.txt");

    int choice;
    while (true) {
        cout << "\n1. Insert\n2. Delete\n3. Display\n4. Save\n5. Exit\nEnter choice: ";
        cin >> choice;

        if (choice == 1) {
            FloodRecord r;
            cout << "Enter ZoneID District River Date FloodLevel DamageScore Casualties: ";
            cin >> r.zoneID >> r.district >> r.river >> r.date >> r.floodLevel >> r.damageScore >> r.casualties;
            tree.insert(r);
        } else if (choice == 2) {
            string zid, dt;
            cout << "Enter ZoneID and Date to delete: ";
            cin >> zid >> dt;
            tree.deleteRecord(zid, dt);
        } else if (choice == 3) {
            tree.inorder();
        } else if (choice == 4) {
            tree.saveToFile("flood_data.txt");
        } else if (choice == 5) {
            cout << "Saving data and exiting...\n";
            tree.saveToFile("flood_data.txt");
            break;
        } else {
            cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}
