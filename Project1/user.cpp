#include<iostream>
#include"user.h"


//获取id
string User::getid() const
{
	return m_userid;
}
//获取用户名
string User::getname() const
{
	return m_username;
}
//获取个人简介
string User::getoutline() const
{
	return m_personaloutline;
}
//获取注册时间
string User::getregtime() const
{
	return m_registertime;
}
//修改用户名
bool User::modifyname(const string& name)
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
void User::modifyoutline(const string& outline)
{
	m_personaloutline = outline;
}