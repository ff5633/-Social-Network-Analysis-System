#pragma once

class CycleQueue
{
private:
	int m_capacity;
	int* m_data;
	int m_front;
	int m_rear;
public:
	CycleQueue(int capacity): m_capacity(capacity+1),m_data(new int[capacity+1]),m_front(0),m_rear(0) {}
	CycleQueue(const CycleQueue& other);
	CycleQueue& operator=(const CycleQueue& other);
	~CycleQueue();
	bool enqueue(int data);
	bool dequeue(int& data);
	bool getfront(int& data)const;
	bool isempty()const;
	bool isfull()const;
	int getsize()const;
	void clear();
};