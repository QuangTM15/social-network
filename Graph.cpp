#include "Graph.h"
#include <fstream>
#include <iostream>
#include "json.hpp"
using json = nlohmann::json;

using namespace std;
Graph::Graph()
{
}

void Graph::setFile(const string& fname) {
	this->filename=fname;
}

bool Graph::isDulicate(string _id) {
	for (auto u:v) {
		if (u.getId()==_id) return true;
	}
	return false;
}
void Graph::addUser(string id, string name, int age){
	User new_user(id,name,age);
	if (isDulicate(id)) {
		cout<<"This user id has alreadly exist!"<<endl;
	}
	else {
		v.push_back(new_user);
	}
	if (!filename.empty()) saveToFile();
}

void Graph::display() {
	for (int i=0;i<v.size();i++) {
		v[i].print();
	}
}

void Graph::addFriendShip(string id1, string id2) {
	if (id1==id2) {
		cout<<"Can not addFriend with yourself"<<endl;
	}
	int vt1=getPos(id1);
	int vt2=getPos(id2);
	if (vt1==-1 || vt2==-1) {
		cout<<"Users do not exsist!"<<endl;
	}
	else {
		v[vt1].addFriend(vt2);
		v[vt2].addFriend(vt1);
		cout<<"Add FriendShip successfully!"<<endl;
	}
	if (!filename.empty()) saveToFile();
}
int Graph::getPos(string id) {
	for (int i=0;i<v.size();i++) {
		if (v[i].getId()==id) return i;
	}
	return -1;
}
void Graph::showFriend(string id) {
	int vt=getPos(id);
	if (vt==-1) {
		cout<<"User do not exisit!"<<endl;
		return;
	}
	cout<<"Friend lists of "<<v[vt].getName()<<" is: "<<endl;
	for (int i=0;i<v.size();i++) {
		if (v[vt].isFriend(i)) v[i].print();
	}
}
void Graph::removeUser(string id) {
    int pos = getPos(id);
    if (pos == -1) {
        cout << "User does not exist!" << endl;
        return;
    }
    for (int i = 0; i < v.size(); i++) {
        v[i].removeFriend(pos);
    }
    v.erase(v.begin() + pos);
    for (int i = 0; i < v.size(); i++) {
        list<int> newAdj;
        for (int fr : v[i].adj) {
            if (fr > pos) newAdj.push_back(fr - 1);
            else if (fr < pos) newAdj.push_back(fr);
        }
        v[i].adj = newAdj;
    }
    cout << "User removed successfully." << endl;
	if (!filename.empty()) saveToFile();
}

void Graph::removeFriendShip(string id1, string id2) {
	int vt1=getPos(id1);
	int vt2=getPos(id2);
	if (vt1!=-1 && vt2!=-1) {
		v[vt1].removeFriend(vt2);
		v[vt2].removeFriend(vt1);
	}
	if (!filename.empty()) saveToFile();
}

void Graph::findPathByBFS(string id1, string id2) {
	vector<bool> check(v.size(),false);
	vector<int> path(v.size(),0);
	queue<int>q;
	int sr=getPos(id1);
	int des=getPos(id2);
	if (sr==-1 || des==-1) {
		cout<<"User do not exsist!"<<endl;
		return;
	}
	q.push(sr);
	check[sr]=true;
	int x;
	while (!q.empty()) {
		x=q.front();
		q.pop();
		for (int j:v[x].adj) {
			if (!check[j]) {
				q.push(j);
				check[j]=true;
				path[j]=x;
			}
		}
	}
	if (!check[des]) {
		cout<<"Do not have connection"<<endl;
		return;
	}
	while (des!=sr) {
		cout<<v[des].getName()<<"<-";
		des=path[des];
	}
	cout<<v[sr].getName()<<endl;
}

int Graph::countNumberOfFriend(string id) {
	int vt=getPos(id);
	if (vt==-1) {
		return -1;
	}
	else {
		return v[vt].numberOfFriend();
	}
}

void Graph::indirecConnection(string id1, string id2){
	vector<bool> check(v.size(),false);
	vector<int> path(v.size(),0);
	queue<int>q;
	int sr=getPos(id1);
	int des=getPos(id2);
	if (sr==-1 || des==-1) {
		cout<<"User do not exsist!"<<endl;
		return;
	}
	q.push(sr);
	check[sr]=true;
	int x;
	while (!q.empty()) {
		x=q.front();
		q.pop();
		for (int j:v[x].adj) {
			if (!check[j]) {
				q.push(j);
				check[j]=true;
				path[j]=x;
			}
		}
	}
	if (!check[des]) {
		cout<<v[sr].getName()<<" and "<<v[des].getName()<< " have no connection!"<<endl;
	}
	else {
		cout<<v[sr].getName()<<" and "<<v[des].getName()<< " have connection!"<<endl;
	}
}

void Graph::connectedComponents() {
	vector<bool> check(v.size(),false);
	vector<int> path(v.size(),0);
	cout<<"Connected components: ";
	for(int i=0;i<v.size(); ++i){
		if(check[i]==false) cout<<endl;
		else continue;
		queue<int>q;
		q.push(i);
		check[i]=true;
		int x;
		while (!q.empty()) {
			x=q.front();
			q.pop();
			cout<<v[x].getName()<<" --- ";
			for (int j:v[x].adj) {
				if (!check[j]) {
					q.push(j);
					check[j]=true;
					path[j]=x;
				}
			}
		}
	}
	cout<<endl;
}

int Graph::countIsolatedGroups() {
	vector<bool> check(v.size(),false);
	vector<int> path(v.size(),0);
	int cnt=0;
	for(int i=0;i<v.size(); ++i){
		if(check[i]==false) cnt++;
		else continue;
		queue<int>q;
		q.push(i);
		check[i]=true;
		int x;
		while (!q.empty()) {
			x=q.front();
			q.pop();
			for (int j:v[x].adj) {
				if (!check[j]) {
					q.push(j);
					check[j]=true;
					path[j]=x;
				}
			}
		}
	}
	return cnt;
}

bool Graph::hasCycle() {
    int n = v.size();
    vector<bool> visited(n, false);
    vector<int> parent(n, -1);

    for (int start = 0; start < n; start++) {
        if (!visited[start]) {
            queue<int> q;
            q.push(start);
            visited[start] = true;
            while (!q.empty()) {
                int x = q.front();
                q.pop();
                for (int y : v[x].adj) {
                    if (!visited[y]) {
                        visited[y] = true;
                        parent[y] = x;
                        q.push(y);
                    }
                    else if (y != parent[x]) {
                        return true; 
                    }
                }
            }
        }
    }
    return false;
}

void Graph::friendSuggestion(string id) {
    int u = getPos(id);
    if (u == -1) {
        cout << "User does not exist!" << endl;
        return;
    }
    int n = v.size();
    vector<bool> directFriend(n,false);
    for (int fr:v[u].adj)
        directFriend[fr]=true;
    directFriend[u]=true;
    vector<int> result;

    for (int other=0;other<n;other++) {
        if (!directFriend[other]) {
            int mutual = 0;
            for (int fr:v[u].adj) {
                if (v[fr].isFriend(other)) {
                    mutual++;
                }
            }
            if (mutual>=2) {
                result.push_back(other);
            }
        }
    }

    if (result.empty()) {
        cout << "No suggestions for " << v[u].getName() << endl;
        return;
    }

    cout << "Friend suggestions for " << v[u].getName() << ": ";
    for (int idx : result) {
        cout << v[idx].getName() << " ";
    }
    cout << endl;
}

void Graph::saveToFile() {
     if (filename.empty()) return;

    json j; 

    for (int i = 0; i < v.size(); i++) {
        json u;
        u["id"] = v[i].getId();
        u["name"] = v[i].getName();
        u["age"] = v[i].getAge();

        // friends list theo ID
        vector<string> friends;
        for (int idx : v[i].adj)
            friends.push_back(v[idx].getId());
        u["friends"] = friends;

        j.push_back(u);
    }
    ofstream out(filename);
    out << j.dump(4);
    out.close();
}

void Graph::loadFromFile() {
    if (filename.empty()) return;
    ifstream in(filename);
    if (!in) return;
    v.clear();
    json j;
    in >> j;
    unordered_map<string,int> idToIndex;
    for (int i = 0; i < j.size(); i++) {
        auto &u = j[i];
        User user(u["id"], u["name"], u["age"]);
        v.push_back(user);
        idToIndex[u["id"]] = i;
    }
    for (int i = 0; i < j.size(); i++) {
        auto &friends = j[i]["friends"];
        for (auto &fid : friends) {
            int idx = idToIndex[fid.get<string>()];
            v[i].adj.push_back(idx);
        }
    }
    in.close();
}