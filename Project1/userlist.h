#pragma once
#include"user.h"

//用户顺序表类，用于存储用户信息
class Userlist
{
private:
	User* m_users;
	int m_num;
	int m_capacity;
	void expand();
public:
	//默认构造函数，初始化用户顺序表，容量为10个用户
	Userlist() : m_users(new User[10]), m_num(0), m_capacity(10) {}
	//拷贝构造函数，用于创建一个用户顺序表的副本,深拷贝
	Userlist(const Userlist& other);
	//拷贝赋值运算符，用于创建一个用户顺序表的副本,深拷贝
	Userlist& operator=(const Userlist& other);
	~Userlist();
	bool addUser(const User& user);
	bool eraseUser(const string& id);
	User* findUser(const string& id);
	User* getUser(int index);
	int getsize()const;
	bool isempty()const;
};