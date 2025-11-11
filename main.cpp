#include <iostream>
#include <string>
#include "Graph.h"
using namespace std;


void showMenu();  // khai báo trước main

int main() {
    Graph NetWork;
	NetWork.setFile("social_network.json"); 
	NetWork.loadFromFile();

    int choice;

    do {
        showMenu();   
        cin >> choice;
        cin.ignore();

        switch(choice) {
            case 1: {
                string id, name;
                int age;
                cout << "Enter user ID: ";
                getline(cin, id);
                cout << "Enter name: ";
                getline(cin, name);
                cout << "Enter age: ";
                cin >> age;
                cin.ignore();
                NetWork.addUser(id, name, age);
                break;
            }

            case 2: {
                string id;
                cout << "Enter user ID to remove: ";
                getline(cin, id);
                NetWork.removeUser(id);
                break;
            }

            case 3: {
                string id1, id2;
                cout << "Enter first user ID: ";
                getline(cin, id1);
                cout << "Enter second user ID: ";
                getline(cin, id2);
                NetWork.addFriendShip(id1, id2);
                break;
            }

            case 4: {
                string id1, id2;
                cout << "Enter first user ID: ";
                getline(cin, id1);
                cout << "Enter second user ID: ";
                getline(cin, id2);
                NetWork.removeFriendShip(id1, id2);
                break;
            }

            case 5: {
                string id;
                cout << "Enter user ID: ";
                getline(cin, id);
                NetWork.showFriend(id);
                break;
            }

            case 6: {
                string id1, id2;
                cout << "Enter start user ID: ";
                getline(cin, id1);
                cout << "Enter end user ID: ";
                getline(cin, id2);
                NetWork.findPathByBFS(id1, id2);
                break;
            }

            case 7: {
                string id;
                cout << "Enter user ID: ";
                getline(cin, id);
                int cnt = NetWork.countNumberOfFriend(id);
                if(cnt == -1) cout << "User does not exist!\n";
                else cout << "Number of friends: " << cnt << endl;
                break;
            }

            case 8: {
                string id1, id2;
                cout << "Enter first user ID: ";
                getline(cin, id1);
                cout << "Enter second user ID: ";
                getline(cin, id2);
                NetWork.indirecConnection(id1, id2);
                break;
            }

            case 9:
                NetWork.connectedComponents();
                break;

            case 10:
                cout << "Number of isolated groups: " << NetWork.countIsolatedGroups() << endl;
                break;

            case 11:
                if(NetWork.hasCycle()) cout << "Graph has cycle.\n";
                else cout << "Graph does NOT have cycle.\n";
                break;

            case 12: {
                string id;
                cout << "Enter user ID: ";
                getline(cin, id);
                NetWork.friendSuggestion(id);
                break;
            }
			
            case 0:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while(choice != 0);

    return 0;
}

void showMenu() {
    cout << "======= SOCIAL NETWORK SYSTEM =======\n";
    cout << "1. Add user\n";
    cout << "2. Remove user\n";
    cout << "3. Add friendship\n";
    cout << "4. Remove friendship\n";
    cout << "5. Show friends of user\n";
    cout << "6. Find shortest connection (BFS)\n";
    cout << "7. Count friends of a user\n";
    cout << "8. Check indirect connection\n";
    cout << "9. List all connected groups\n";
    cout << "10. Count isolated groups\n";
    cout << "11. Check if cycles exist\n";
    cout << "12. Suggest friends\n";
    cout << "0. Exit\n";
    cout << "=====================================\n";
    cout << "Enter your choice: ";
}