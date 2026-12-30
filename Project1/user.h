#pragma once
#include<string>

//用户类
class User
{
private:
	std::string m_userid;
	std::string m_username;
	std::string m_personaloutline;
	std::string m_registertime;
public:
	//默认构造函数，初始化为空字符串
	User() : m_userid(""),m_username(""),m_personaloutline(""),m_registertime(""){}
	//有参构造函数，初始化为传入的值
	User(const std::string& userid,const std::string& username,const std::string& personaloutline,const std::string& registertime) : m_userid(userid),m_username(username),m_personaloutline(personaloutline),m_registertime(registertime){}
	std::string getid() const;
	std::string getname() const;
	std::string getoutline() const;
	std::string getregtime() const;
	bool modifyname(const std::string& name);
	void modifyoutline(const std::string& outline);

};