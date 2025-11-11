#ifndef USER_H
#define USER_H
#include <iostream>
#include <bits/stdc++.h>
using namespace std;

class User
{
	private:
		string id;
		string name;
		int age;
	public:
		list <int> adj;
		User();
		User(string id, string name, int age);
		string getId();
		string getName();
		int getAge();
		void setId(string id);
		void setName (string name);
		void setAge(int age);
		void print();
		bool isFriend(int user);
		void removeFriend(int user);
		void addFriend(int user);
		int numberOfFriend();
};

#endif