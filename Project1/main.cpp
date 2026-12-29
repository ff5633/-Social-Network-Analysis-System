#include <cstdio>
#include <cstdlib>
#include <ctime>
#include "menu.h"
#include "filemanager.h"
#include "networkanalyzer.h"
#include "tools.h"

// 在这里把菜单的普通函数接到已有的 C++ 模块，所有操作共用同一份数据。
static SocialNetwork network;
static NetworkAnalyzer analyzer(network);

int loadNetwork(void) { return loadData(&network); }
int saveNetwork(void) { return saveData(&network); }
int userCount(void) { return network.getUsernum(); }
int userExists(const char* id) { return network.findIndex(id) != -1; }

int addUser(const char* id, const char* name, const char* outline)
{
	return network.addUser(User(id, name, outline, formatTime(std::time(NULL))));
}

int removeUser(const char* id)
{
	return network.removeUser(id);
}

int modifyUserName(const char* id, const char* name)
{
	return network.modifyUserName(id, name);
}

int modifyUserOutline(const char* id, const char* outline)
{
	return network.modifyUserOutline(id, outline);
}

void showUserInfo(const char* id)
{
	int index = network.findIndex(id);
	if (index >= 0)
	{
		const User* user = network.getUser(index);
		printf("  用户 ID：%s\n  用户名：%s\n", id, user->getname().c_str());
	}
}

void showAllUsers(void)
{
	int count = userCount();
	printf("用户总数：%d\n", count);
	for (int i = 0; i < count; i++)
	{
		const User* user = network.getUser(i);
		printf("%s  %s  好友数：%d  简介：%s  注册时间：%s\n",
			user->getid().c_str(), user->getname().c_str(), network.getFriendCount(i),
			user->getoutline().c_str(), user->getregtime().c_str());
	}
}

int addFriend(const char* first, const char* second)
{
	return network.addFriend(first, second);
}

int removeFriend(const char* first, const char* second)
{
	return network.removeFriend(first, second);
}

int isFriend(const char* first, const char* second)
{
	return network.isFriend(first, second);
}

void showFriends(const char* id) { network.showFriends(id); }

void shortestPath(const char* first, const char* second)
{
	analyzer.shortestPath(first, second);
}

void commonFriends(const char* first, const char* second)
{
	analyzer.commonFriends(first, second);
}

void recommendFriends(const char* id) { analyzer.recommendFriends(id); }
void connectedComponents(void) { analyzer.connectedComponents(); }
void girvanNewman(int target) { analyzer.girvanNewman(target); }
void breadthFirst(const char* id) { network.BFS(id); }
void depthFirst(const char* id) { network.DFS(id); }

int main()
{
#ifdef _WIN32
	std::system("chcp 65001 <nul >nul");
#endif
	runMenu();
	return 0;
}
