#include"userlist.h"

//拷贝构造函数(深拷贝)
Userlist::Userlist(const Userlist& other)
{
	this->m_users = new User[other.m_capacity];
	this->m_num = other.m_num;
	this->m_capacity = other.m_capacity;
	for(int i = 0; i < this->m_num; ++i)
	{
		this->m_users[i] = other.m_users[i];
	}
}

//拷贝赋值运算符重载(深拷贝)
Userlist& Userlist::operator=(const Userlist& other)
{
	//判断是否为自赋值
	if (this == &other)
	{
		return *this;
	}
	User* temp = new User[other.m_capacity];
	for (int i = 0; i < other.m_num; ++i)
	{
		temp[i] = other.m_users[i];
	}
	delete[] this->m_users;
	this->m_users = temp;
	this->m_num = other.m_num;
	this->m_capacity = other.m_capacity;
	return *this;
}

//析构函数
Userlist::~Userlist()
{
	
	delete[] m_users;
	
}
//获取用户数量
int Userlist::getsize() const
{
	return m_num;
}
//判断是否为空
bool Userlist::isempty() const
{
	return m_num == 0;
}
//获取指定位置的用户
User* Userlist::getUser(int index)
{
	if (index < 0 || index >= m_num)
	{
		return NULL;
	}
	return &m_users[index];
}
//查找用户
User* Userlist::findUser(const string& id)
{
	for (int i = 0; i < m_num; ++i)
	{
		if (m_users[i].getid() == id)
		{
			return &m_users[i];
		}
	}
	return NULL;
}
//扩容函数
void Userlist::expand()
{
		User* newusers = new User[m_capacity * 2];
		for (int i = 0; i < m_num; ++i)
		{
			newusers[i] = m_users[i];
		}
		delete[] m_users;
		m_users = newusers;
		m_capacity *= 2;
}
//添加用户
bool Userlist::addUser(const User& user)
{
	if (findUser(user.getid()))
	{
		return false;
	}
	if (m_num == m_capacity)
	{
		expand();
	}
	m_users[m_num++]=user;
	return true;
}
//删除用户
bool Userlist::eraseUser(const string& id)
{
	User* p = findUser(id);
	if (p == NULL)
	{
		return false;
	}
	int index = (int)(p - m_users);
	
	for (int j = index; j < m_num - 1; ++j)
	{
		m_users[j] = m_users[j + 1];
	}
	--m_num;
	return true;
}