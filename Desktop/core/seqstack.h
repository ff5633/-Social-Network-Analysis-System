#pragma once


class Stack
{
private:
	int m_capacity;
	int* m_data;
	int m_top;

public:
	Stack(int capacity):m_capacity(capacity),m_data(new int[capacity]()),m_top(-1){}
	Stack(const Stack& other);
	Stack& operator=(const Stack& other);
	~Stack();
	bool push(int val);
	bool pop(int& val);
	bool gettop(int& val) const;
	bool isempty() const;
	bool isfull() const;
	int getsize()const;
	void clear();

};
