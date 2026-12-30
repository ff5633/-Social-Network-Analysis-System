#include<iostream>
#include"user.h"


//获取id
std::string User::getid() const
{
	return m_userid;
}
//获取用户名
std::string User::getname() const
{
	return m_username;
}
//获取个人简介
std::string User::getoutline() const
{
	return m_personaloutline;
}
//获取注册时间
std::string User::getregtime() const
{
	return m_registertime;
}
//修改用户名
bool User::modifyname(const std::string& name)
{
	if (name.empty() || name.front() == ' ')
	{
		return false;
	}
	else
	{
		m_username = name;
		return true;
	}
}
//修改个人简介
void User::modifyoutline(const std::string& outline)
{
	m_personaloutline = outline;
}