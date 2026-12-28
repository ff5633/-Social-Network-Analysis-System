#include"cyclequeue.h"

//循环队列析构函数
CycleQueue::~CycleQueue()
{
	delete[] m_data;
	m_front = m_rear = 0;
	m_capacity = 0;
}
//判断循环队列是否为空
bool CycleQueue::isempty() const
{
	return m_rear == m_front;
}
//判断循环队列是否已满
bool CycleQueue::isfull() const
{
	return (m_rear + 1) % m_capacity == m_front;
}
//向循环队列中添加数据
bool CycleQueue::enqueue(int data)
{
	if (isfull())
	{
		return false;
	}
	m_data[m_rear] = data;
	m_rear = (m_rear + 1) % m_capacity;
	return true;
}
//从循环队列中删除数据
bool CycleQueue::dequeue(int& data)
{
	if (isempty())
	{
		return false;
	}
	data = m_data[m_front];
	m_front = (m_front + 1) % m_capacity;
	return true;
}

//获取循环队列的队首元素
bool CycleQueue::getfront(int& data) const
{
	if (isempty())
	{
		return false;
	}
	data = m_data[m_front];
	return true;
}

//获取循环队列的大小
int CycleQueue::getsize() const
{
	return (m_rear - m_front + m_capacity) % m_capacity;
}

//清空循环队列
void CycleQueue::clear()
{
	m_front = m_rear = 0;
}

//循环队列的拷贝构造函数
CycleQueue::CycleQueue(const CycleQueue& other)
{
	this->m_data = new int[other.m_capacity]();
	for (int i = 0; i < other.m_capacity; ++i)
	{
		this->m_data[i] = other.m_data[i];
	}
	this->m_front = other.m_front;
	this->m_rear = other.m_rear;
	this->m_capacity = other.m_capacity;
}
//循环队列的赋值运算符
CycleQueue& CycleQueue::operator=(const CycleQueue& other)
{
	if (this == &other)
	{
		return *this;
	}
	int* temp = new int[other.m_capacity]();
	for (int i = 0; i < other.m_capacity; ++i)
	{
		temp[i] = other.m_data[i];
	}
	delete[] this->m_data;
	this->m_data = temp;
	this->m_front = other.m_front;
	this->m_rear = other.m_rear;
	this->m_capacity = other.m_capacity;
	return *this;
}