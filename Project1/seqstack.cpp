#include"seqstack.h"
//Ë³ĞòÕ»µÄÎö¹¹º¯Êı
Stack::~Stack()
{
	delete[] m_data;
}
//Ë³ĞòÕ»ÅĞ¶ÏÕ»ÊÇ·ñÂú
bool Stack::isfull()const
{
	return m_top == m_capacity - 1;
}
//Ë³ĞòÕ»ÅĞ¶ÏÕ»ÊÇ·ñ¿Õ
bool Stack::isempty() const
{
	return m_top == -1;
}
//Ë³ĞòÕ»ÈëÕ»²Ù×÷
bool Stack::push(int val)
{
	if (isfull())
	{
		return false;
	}
	m_data[++m_top] = val;
	return true;
}
//Ë³ĞòÕ»³öÕ»²Ù×÷
bool Stack::pop(int& val)
{
	if (isempty())
	{
		return false;
	}
	val = m_data[m_top--];
	return true;
}
//Ë³ĞòÕ»»ñÈ¡Õ»¶¥ÔªËØ²Ù×÷
bool Stack::gettop(int& val) const
{
	if (isempty())
	{
		return false;
	}
	val =  m_data[m_top];
	return true;
}
//Ë³ĞòÕ»»ñÈ¡Õ»µÄ´óĞ¡²Ù×÷
int Stack::getsize() const
{
	return m_top + 1;
}

void Stack::clear()
{
	m_top = -1;
}
//Ë³ĞòÕ»µÄ¿½±´¹¹Ôìº¯Êı
Stack::Stack(const Stack& other)
{
	this->m_capacity = other.m_capacity;
	this->m_top = other.m_top;
	this->m_data = new int[other.m_capacity]();
	for (int i = 0; i < other.getsize(); ++i)
	{
		this->m_data[i] = other.m_data[i];
	}
}
//Ë³ĞòÕ»µÄ¸³Öµ²Ù×÷·ûÖØÔØ
Stack& Stack::operator=(const Stack& other)
{
	if (this == &other)
	{
		return *this;
	}
	int* temp = new int[other.m_capacity]();
	for (int i = 0; i < other.getsize(); ++i)
	{
		temp[i] = other.m_data[i];
	}
	delete[] this->m_data;
	this->m_data = temp;
	this->m_capacity = other.m_capacity;
	this->m_top = other.m_top;
	return *this;
}