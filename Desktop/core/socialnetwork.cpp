#include"socialnetwork.h"
#include<iostream>
//朋友链表拷贝构造函数(深拷贝)
FriendList::FriendList(const FriendList& other)
{
	this->m_head = new FriendNode(other.m_head->friendid,NULL);
	this->m_size = other.m_size;
	FriendNode* cur = this->m_head;
	const FriendNode* othercur = other.m_head;
	while (othercur->next)
	{
		cur->next = new FriendNode(othercur->next->friendid,NULL,othercur->next->addtime);
		cur = cur->next;
		othercur = othercur->next;
	}

}
//朋友链表赋值运算符重载(深拷贝)
FriendList& FriendList::operator=(const FriendList& other)
{
	if (this != &other)
	{
		FriendNode* temp = new FriendNode(other.m_head->friendid, NULL);
		clear();
		delete this->m_head;
		this->m_head = temp;
		this->m_size = other.m_size;
		FriendNode* cur = this->m_head;
		const FriendNode* othercur = other.m_head;
		while (othercur->next)
		{
			cur->next = new FriendNode(othercur->next->friendid, NULL,othercur->next->addtime);
			cur = cur->next;
			othercur = othercur->next;
		}

	}
	return *this;
}

//获取好友节点数量
int FriendList::getsize() const
{
	return m_size;
}
//判断是有该好友节点
bool FriendList::isFriend(const std::string& id) const
{
	FriendNode* tem = m_head;
	while (tem)
	{
		tem = tem->next;
		if (tem && tem->friendid == id)
		{
			return true;
		}
	}
	return false;
}
//添加好友节点
bool FriendList::addFriend(const std::string& id,std::time_t addtime)
{
	if (id==m_head->friendid || isFriend(id))
	{
		return false;
	}
	FriendNode* tem = new FriendNode(id,NULL,addtime);
	tem->next = m_head->next;
	m_head->next = tem;
	++m_size;
	return true;
}
//删除好友节点
bool FriendList::removeFriend(const std::string& id)
{
	if (m_head->next == NULL )
	{
		return false;
	}
	FriendNode* temp = m_head;
	while (temp->next)
	{
		if (temp->next->friendid == id)
		{
			FriendNode* p = temp->next;
			temp->next = p->next;
			delete p;
			p = NULL;
			--m_size;
			return true;
		}
		temp = temp->next;
	}
	return false;
}

//清空链表
void FriendList::clear()
{
	FriendNode* temp = m_head->next;
	while (temp)
	{
		FriendNode* p = temp;
		temp = temp->next;
		delete p;
		p = NULL;
	}
	m_head->next = NULL;
	m_size = 0;
}

//朋友链表的析构函数
FriendList::~FriendList()
{
	clear();
	delete m_head;
	m_head = NULL;
}

//社交网络类的析构函数
SocialNetwork::~SocialNetwork()
{
	for(int i = 0;i<m_capacity;++i)
	{
		delete m_friends[i];
	}
	delete[] m_friends;
}

//社交网络的查找用户下表函数
int SocialNetwork::findIndex(const std::string& id)
{
	for (int i = 0; i < m_users.getsize(); ++i)
	{
		if (m_users.getUser(i)->getid() == id)
		{
			return i;
		}
	}
	return -1;
}
//指针数组扩容函数
void SocialNetwork::expand()
{
	FriendList** temp = new FriendList * [m_capacity * 2]();
	for (int i = 0; i < m_capacity; ++i)
	{
		temp[i] = m_friends[i];
	}
	delete[] m_friends;
	m_capacity *= 2;
	m_friends = temp;
}
//社交网络的添加用户函数
bool SocialNetwork::addUser(const User& user)
{
	if (m_users.getsize() == m_capacity)
	{
		expand();
	}
	if (!m_users.addUser(user))
	{
		return false;
	}
	FriendList* newuser = new FriendList(user.getid());
	m_friends[m_users.getsize() - 1] = newuser;
	return true;
}

// 只修改用户资料，用户 ID 和好友关系保持不变
bool SocialNetwork::modifyUserName(const std::string& id, const std::string& name)
{
	User* user = m_users.findUser(id);
	return user != NULL && user->modifyname(name);
}

bool SocialNetwork::modifyUserOutline(const std::string& id, const std::string& outline)
{
	User* user = m_users.findUser(id);
	if (user == NULL)
	{
		return false;
	}
	user->modifyoutline(outline);
	return true;
}

//社交网络添加好友函数
bool SocialNetwork::addFriend(const std::string& id1, const std::string& id2)
{
	return addFriend(id1, id2, std::time(NULL));
}

// 读档时保留原时间，双方使用同一个时间戳
bool SocialNetwork::addFriend(const std::string& id1, const std::string& id2, std::time_t addtime)
{
	if (id1 == id2 || addtime < 0)
	{
		return false;
	}
	int index1 = findIndex(id1);
	int index2 = findIndex(id2);
	if (index1 == -1 || index2 == -1)
	{
		return false;
	}
	if (!m_friends[index1]->addFriend(id2, addtime))
	{
		return false;
	}
	if (!m_friends[index2]->addFriend(id1, addtime))
	{
		m_friends[index1]->removeFriend(id2);
		return false;
	}
	return true;
}

//社交网络删除好友操作
bool SocialNetwork::removeFriend(const std::string& id1,const std::string& id2)
{
	if (id1 == id2)
	{
		return false;
	}
	int index1 = findIndex(id1);
	int index2 = findIndex(id2);
	if (index1 == -1 || index2 == -1)
	{
		return false;
	}
	if (m_friends[index1]->removeFriend(id2) && m_friends[index2]->removeFriend(id1))
	{
		return true;
	}
	return false;
}

//删除社交网络中的用户
bool SocialNetwork::removeUser(const std::string& id)
{
	int index = findIndex(id);
	if (index == -1)
	{
		return false;
	}
	FriendList* temp = m_friends[index];
	FriendNode* p = temp->m_head->next;
	while (p)
	{
		int friendindex = findIndex(p->friendid);
		if (friendindex != -1)
		{
			m_friends[friendindex]->removeFriend(id);
		}
		p = p->next;
	}
	delete temp;
	for (int i = index; i < m_users.getsize()-1; ++i)
	{
		m_friends[i] = m_friends[i + 1];
	}
	m_friends[m_users.getsize() - 1] = NULL;
	m_users.eraseUser(id);
	return true;
}
//社交网络判断是否为好友函数
bool SocialNetwork::isFriend(const std::string& id1,const std::string& id2) 
{
	if (id1 == id2)
	{
		return false;
	}
	int index1 = findIndex(id1);
	int index2 = findIndex(id2);
	if (index1 == -1 || index2 == -1)
	{
		return false;
	}
	return m_friends[index1]->isFriend(id2)&&m_friends[index2]->isFriend(id1);
}

//社交网络获取好友数量函数
int SocialNetwork::getFriendnum(const std::string& id)
{
	int index = findIndex(id);
	if (index == -1)
	{
		return -1;
	}
	return m_friends[index]->getsize();
}

//社交网络获取用户数量函数
int SocialNetwork::getUsernum()const
{
	return m_users.getsize();
}

const User* SocialNetwork::getUser(int index)
{
	return m_users.getUser(index);
}

int SocialNetwork::getFriendCount(int index) const
{
	if (index < 0 || index >= getUsernum())
	{
		return -1;
	}
	return m_friends[index]->getsize();
}

// k 从 0 开始，跳过头节点
bool SocialNetwork::getFriendAt(int index, int k, std::string& friendid, std::time_t& addtime) const
{
	if (k < 0 || k >= getFriendCount(index))
	{
		return false;
	}
	const FriendNode* cur = m_friends[index]->m_head->next;
	for (int i = 0; i < k; ++i)
	{
		cur = cur->next;
	}
	friendid = cur->friendid;
	addtime = cur->addtime;
	return true;
}

//社交网络展示好友用信息函数
void SocialNetwork::showFriends(const std::string& id)
{
	int index = findIndex(id);
	if (index == -1)
	{
		std::cout << "用户不存在" << std::endl;
		return;
	}
	std::cout << "当前用户:" << m_users.getUser(index)->getname() << std::endl;
	std::cout << "用户ID:" << id << std::endl;
	std::cout << "\n";
	FriendNode* p = m_friends[index]->m_head->next;
	if (p == NULL)
	{
		std::cout<<"当前用户暂时没有好友"<<std::endl;
		std::cout << "好友总数:0" << std::endl;
		return;
	}
	std::cout << "好友ID    " << " 用户名    " << " 建立好友关系时间    " << std::endl;
	while (p) {
		User* user = m_users.findUser(p->friendid);
		if (user != NULL)
		{
			std::cout << p->friendid << "\t " << user->getname() << "\t" << formatTime(p->addtime) << std::endl;
		}
		p = p->next;
		
	}
	std::cout << "\n";
	std::cout << "好友总数:" << getFriendnum(id) << std::endl;
}

//获取社交网络的边数量函数
int SocialNetwork::getEdgeCount()const
{
	int sum = 0;
	for (int i = 0; i < m_users.getsize(); ++i)
	{
		sum += m_friends[i]->getsize();
	}
	return sum / 2;
}


//社交网络的拷贝构造函数(深拷贝)
SocialNetwork::SocialNetwork(const SocialNetwork& other): m_users(other.m_users),m_capacity(other.m_capacity)
{
	this->m_friends = new FriendList * [other.m_capacity]();
	for (int i = 0; i < other.m_users.getsize(); ++i)
	{
		FriendList* tem = new FriendList(*other.m_friends[i]);
		this->m_friends[i] = tem;
	}
	
}

//社交网络的赋值运算符重载(深拷贝)
SocialNetwork& SocialNetwork::operator=(const SocialNetwork& other)
{
	if (this == &other)
	{
		return *this;
	}
	FriendList** temp = new FriendList * [other.m_capacity]();
	for (int i = 0; i < other.m_users.getsize(); ++i)
	{
		FriendList* tem = new FriendList(*other.m_friends[i]);
		temp[i] = tem;
	}
	for (int i = 0; i < this->m_users.getsize(); ++i)
	{
		delete this->m_friends[i];
	}
	delete[] this->m_friends;
	this->m_users = other.m_users;
	this->m_capacity = other.m_capacity;
	this->m_friends = temp;
	return *this;
}

//社交网络的广度优先搜索
void SocialNetwork::BFS(const std::string& id, std::ostream& out)
{
	int index = findIndex(id);
	if (index == -1)
	{
		return;
	}
	int* visited = new int[m_users.getsize()]();
	CycleQueue cq(m_users.getsize());
	visited[index] = 1;
	cq.enqueue(index);
	while (!cq.isempty())
	{
		int front;
		cq.dequeue(front);
		out << "用户ID:" << m_users.getUser(front)->getid() << " 用户名:" << m_users.getUser(front)->getname() << " 个人简介:" << m_users.getUser(front)->getoutline() << " 注册日期:" << m_users.getUser(front)->getregtime() << std::endl;
		const FriendNode* temp = m_friends[front]->m_head->next;
		while (temp)
		{
			std::string friendid = temp->friendid;
			int friendindex = findIndex(friendid);
			if (friendindex != -1 && visited[friendindex] == 0)
			{
				visited[friendindex] = 1;
				cq.enqueue(friendindex);
			}
			temp = temp->next;
		}
	}
	delete[] visited;
}
//社交网络的深度优先搜索辅助函数
void SocialNetwork::DFSHelper(int index, int* visited, std::ostream& out)
{
	visited[index] = 1;
	out << "用户ID:" << m_users.getUser(index)->getid() << " 用户名:" << m_users.getUser(index)->getname() << " 个人简介:" << m_users.getUser(index)->getoutline() << " 注册日期:" << m_users.getUser(index)->getregtime() << std::endl;
	FriendNode* temp = m_friends[index]->m_head->next;
	while (temp)
	{
		const std::string& friendid = temp->friendid;
		int friendindex = findIndex(friendid);
		if (friendindex != -1 && visited[friendindex] == 0)
		{
			DFSHelper(friendindex, visited, out);
		}
		temp = temp->next;
	}
}
//社交网络的深度优先搜索函数
void SocialNetwork::DFS(const std::string& id, std::ostream& out)
{
	int index = findIndex(id);
	if (index == -1)
	{
		return;
	}
	int* visited = new int[m_users.getsize()]();
	DFSHelper(index, visited, out);
	delete[]visited;
}