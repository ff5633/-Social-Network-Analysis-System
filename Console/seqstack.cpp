#include"seqstack.h"
//顺序栈的析构函数
Stack::~Stack()
{
	delete[] m_data;
}
//顺序栈判断栈是否满
bool Stack::isfull()const
{
	return m_top == m_capacity - 1;
}
//顺序栈判断栈是否空
bool Stack::isempty() const
{
	return m_top == -1;
}
//顺序栈入栈操作
bool Stack::push(int val)
{
	if (isfull())
	{
		return false;
	}
	m_data[++m_top] = val;
	return true;
}
//顺序栈出栈操作
bool Stack::pop(int& val)
{
	if (isempty())
	{
		return false;
	}
	val = m_data[m_top--];
	return true;
}
//顺序栈获取栈顶元素操作
bool Stack::gettop(int& val) const
{
	if (isempty())
	{
		return false;
	}
	val =  m_data[m_top];
	return true;
}
//顺序栈获取栈的大小操作
int Stack::getsize() const
{
	return m_top + 1;
}

void Stack::clear()
{
	m_top = -1;
}
//顺序栈的拷贝构造函数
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
//顺序栈的赋值操作符重载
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