#pragma once
#include<string>
using namespace std;

//用户类
class User
{
private:
	string m_userid;
	string m_username;
	string m_personaloutline;
	string m_registertime;
public:
	//默认构造函数，初始化为空字符串
	User() : m_userid(""),m_username(""),m_personaloutline(""),m_registertime(""){}
	//有参构造函数，初始化为传入的值
	User(const string& userid,const string& username,const string& personaloutline,const string& registertime) : m_userid(userid),m_username(username),m_personaloutline(personaloutline),m_registertime(registertime){}
	string getid() const;
	string getname() const;
	string getoutline() const;
	string getregtime() const;
	bool modifyname(const string& name);
	void modifyoutline(const string& outline);

};