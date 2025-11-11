#ifndef GRAPH_H
#define GRAPH_H
#include "User.h"

class Graph
{
	private:
		vector <User> v;
		int getPos(string id);
		string filename;
	public:
		Graph();
		void addUser(string id, string name, int age);
		void setFile(const string& fname);
		void display();
		void addFriendShip(string id1, string id2);
		bool isDulicate (string _id);
		void showFriend(string id);
		void removeUser(string id);
		void removeFriendShip(string id1, string id2);
		void findPathByBFS(string id1,string id2);
		int countNumberOfFriend(string id);
		void indirecConnection(string id1, string id2);
		void connectedComponents();
		int countIsolatedGroups();
		bool hasCycle();
		void friendSuggestion(string id);
		void saveToFile();
		void loadFromFile();
};

#endif