#include "User.h"

User::User()
{
	this->id="";
	this->name="";
	this->age=-1;
}

User::User(string id, string name, int age) {
	this->id=id;
	this->name=name;
	this->age=age;
}

string User::getId() {
	return this->id;
}
string User::getName() {
	return this->name;
}
int User::getAge(){
	return this->age;
}
void User::setId(string id){
	this->id=id;
}

void User::setName(string name) {
	this->name=name;
}

void User::setAge(int age) {
	this->age=age;
}

void User::print() {
	cout<<"ID: "<<id<<" Name: "<<name<<" Age: "<<age<<endl;
}

bool User::isFriend(int user) {
	auto it = std::find(adj.begin(), adj.end(), user);

    if (it != adj.end())
		return true;
    else return false;
}

void User::addFriend(int user) {
	if (!isFriend(user)) {
		adj.push_back(user);
	}
}

void User::removeFriend(int user) {
	adj.remove(user);
}

int User::numberOfFriend() {
	return adj.size();
}