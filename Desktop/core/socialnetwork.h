#pragma once
#include"userlist.h"
#include"cyclequeue.h"
#include<string>
#include<iostream>
#include"tools.h"

//链表朋友节点
struct FriendNode
{
	std::string friendid;
	FriendNode* next;
	std::time_t addtime;
	FriendNode(const std::string& id,FriendNode* next=NULL,std::time_t t=0) : friendid(id),next(next),addtime(t) {}
};
class FriendList;
//社交网络类(无向图的综合操作)
class SocialNetwork
{
	friend class NetworkAnalyzer;
private:
	Userlist m_users;
	FriendList** m_friends;
	int m_capacity;
	void DFSHelper(int index, int* visited, std::ostream& out);
public:
	SocialNetwork() : m_friends(new FriendList* [10]()), m_capacity(10) {}
	SocialNetwork(const SocialNetwork& other);
	SocialNetwork& operator=(const SocialNetwork& other);
	~SocialNetwork();
	void expand();
	int findIndex(const std::string& id);
	bool addUser(const User& user);
	bool modifyUserName(const std::string& id, const std::string& name);
	bool modifyUserOutline(const std::string& id, const std::string& outline);
	bool addFriend(const std::string& id1, const std::string& id2);
	bool addFriend(const std::string& id1, const std::string& id2, std::time_t addtime);
	bool removeFriend(const std::string& id1, const std::string& id2);
	bool removeUser(const std::string& id);
	bool isFriend(const std::string& id1, const std::string& id2);
	int getFriendnum(const std::string& id);
	int getUsernum()const;
	// 菜单和文件管理按下标读取用户及好友记录
	const User* getUser(int index);
	int getFriendCount(int index) const;
	bool getFriendAt(int index, int k, std::string& friendid, std::time_t& addtime) const;
	void showFriends(const std::string& id);
	int getEdgeCount() const;
	void BFS(const std::string& id, std::ostream& out = std::cout);
	void DFS(const std::string& id, std::ostream& out = std::cout);
};

//朋友链表类,用于操作邻接表中的节点
class FriendList
{
	friend class SocialNetwork;
	friend class NetworkAnalyzer;
private:
	FriendNode* m_head;
	int m_size;
public:
	FriendList(const std::string& userid): m_head(new FriendNode(userid)),m_size(0) {}
	FriendList(const FriendList& other);
	FriendList& operator=(const FriendList& other);
	~FriendList();
	bool addFriend(const std::string& id,std::time_t addtime);
	bool isFriend(const std::string& id) const;
	bool removeFriend(const std::string& id);
	int getsize() const;
	void clear();
};

