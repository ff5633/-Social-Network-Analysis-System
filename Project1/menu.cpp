#include <iostream>
#include <cstring>
#include <cstdio>
#include <ctime>
#include "menu.h"
#include "tools.h"

// 读取一行输入到 char 缓冲
bool Menu::readInput(char* buffer, int size)
{
	std::cin.getline(buffer, size);
	if (std::cin.fail())
	{
		if (std::cin.eof())
		{
			buffer[0] = '\0';
			return false;
		}
		// 输入过长：清空残留并截断处理
		std::cin.clear();
		while (std::cin.get() != '\n' && !std::cin.eof())
		{
		}
	}
	return true;
}

// 判断字符串是否包含字符 ch
static bool containsChar(const char* s, char ch)
{
	if (s == NULL)
	{
		return false;
	}
	for (const char* p = s; *p != '\0'; ++p)
	{
		if (*p == ch)
		{
			return true;
		}
	}
	return false;
}

// 读取并校验用户 ID
bool Menu::inputId(const char* prompt, char* id, int size)
{
	char temp[256];
	while (true)
	{
		std::cout << prompt;
		if (!readInput(temp, 256))
		{
			return false;
		}
		if (temp[0] == '\0')
		{
			std::cout << "ID 不能为空，请重新输入。" << std::endl;
			continue;
		}
		if (containsChar(temp, '|'))
		{
			std::cout << "ID 不能包含竖线 |，请重新输入。" << std::endl;
			continue;
		}
		std::strncpy(id, temp, size - 1);
		id[size - 1] = '\0';
		return true;
	}
}

// 读取并校验用户名
bool Menu::inputName(const char* prompt, char* name, int size)
{
	char temp[256];
	while (true)
	{
		std::cout << prompt;
		if (!readInput(temp, 256))
		{
			return false;
		}
		if (temp[0] == '\0')
		{
			std::cout << "用户名不能为空，请重新输入。" << std::endl;
			continue;
		}
		if (temp[0] == ' ')
		{
			std::cout << "用户名不能以空格开头，请重新输入。" << std::endl;
			continue;
		}
		if (containsChar(temp, '|'))
		{
			std::cout << "用户名不能包含竖线 |，请重新输入。" << std::endl;
			continue;
		}
		std::strncpy(name, temp, size - 1);
		name[size - 1] = '\0';
		return true;
	}
}

// 读取并校验菜单选项
int Menu::inputChoice(int maxChoice)
{
	char temp[256];
	while (true)
	{
		std::cout << "请输入选项（0-" << maxChoice << "）：";
		if (!readInput(temp, 256))
		{
			return 0;  // EOF 视为返回/退出
		}
		if (std::strlen(temp) == 1 && temp[0] >= '0' && temp[0] <= '9')
		{
			int c = temp[0] - '0';
			if (c >= 0 && c <= maxChoice)
			{
				return c;
			}
		}
		std::cout << "无效的菜单项，请重新输入。" << std::endl;
	}
}

// 用户管理子菜单
void Menu::userMenu()
{
	while (true)
	{
		std::cout << std::endl;
		std::cout << "========== 用户管理 ==========" << std::endl;
		std::cout << "1. 添加用户" << std::endl;
		std::cout << "2. 删除用户" << std::endl;
		std::cout << "0. 返回上一级" << std::endl;
		int choice = inputChoice(2);
		if (choice == 0)
		{
			return;
		}
		else if (choice == 1)
		{
			char id[256];
			char name[256];
			char outline[1024];
			if (!inputId("请输入用户 ID：", id, 256))
			{
				return;
			}
			if (!inputName("请输入用户名：", name, 256))
			{
				return;
			}
			std::cout << "请输入个人简介（可直接回车跳过）：";
			if (!readInput(outline, 1024))
			{
				return;
			}
			if (containsChar(outline, '|'))
			{
				std::cout << "添加失败：个人简介不能包含竖线 |，请重试。" << std::endl;
				continue;
			}
			std::string regtime = formatTime(std::time(NULL));
			if (m_network.addUser(User(id, name, outline, regtime)))
			{
				m_saved = false;
				std::cout << "添加用户成功。" << std::endl;
			}
			else
			{
				std::cout << "添加用户失败：该 ID 已存在，请核对输入。" << std::endl;
			}
		}
		else if (choice == 2)
		{
			char id[256];
			if (!inputId("请输入要删除的用户 ID：", id, 256))
			{
				return;
			}
			int index = m_network.findIndex(id);
			if (index == -1)
			{
				std::cout << "删除失败：该用户不存在，请核对输入。" << std::endl;
				continue;
			}
			const User* user = m_network.getUser(index);
			std::cout << "即将删除用户：" << std::endl;
			std::cout << "  用户 ID：" << user->getid() << std::endl;
			std::cout << "  用户名：" << user->getname() << std::endl;
			std::cout << "确认删除？(y/n)：";
			char confirm[16];
			readInput(confirm, 16);
			if (std::strcmp(confirm, "y") == 0 || std::strcmp(confirm, "Y") == 0)
			{
				if (m_network.removeUser(id))
				{
					m_saved = false;
					std::cout << "删除用户成功。" << std::endl;
				}
				else
				{
					std::cout << "删除用户失败，请核对输入。" << std::endl;
				}
			}
			else
			{
				std::cout << "已取消删除。" << std::endl;
			}
		}
	}
}

// 好友管理子菜单
void Menu::friendMenu()
{
	while (true)
	{
		std::cout << std::endl;
		std::cout << "========== 好友管理 ==========" << std::endl;
		std::cout << "1. 添加好友" << std::endl;
		std::cout << "2. 删除好友" << std::endl;
		std::cout << "3. 查看好友列表" << std::endl;
		std::cout << "0. 返回上一级" << std::endl;
		int choice = inputChoice(3);
		if (choice == 0)
		{
			return;
		}
		else if (choice == 1)
		{
			char id1[256];
			char id2[256];
			if (!inputId("请输入第一个用户 ID：", id1, 256))
			{
				return;
			}
			if (!inputId("请输入第二个用户 ID：", id2, 256))
			{
				return;
			}
			if (m_network.addFriend(id1, id2))
			{
				m_saved = false;
				std::cout << "建立好友关系成功。" << std::endl;
			}
			else
			{
				std::cout << "建立好友关系失败：请确认两个用户都存在且尚未成为好友。" << std::endl;
			}
		}
		else if (choice == 2)
		{
			char id1[256];
			char id2[256];
			if (!inputId("请输入第一个用户 ID：", id1, 256))
			{
				return;
			}
			if (!inputId("请输入第二个用户 ID：", id2, 256))
			{
				return;
			}
			if (m_network.removeFriend(id1, id2))
			{
				m_saved = false;
				std::cout << "解除好友关系成功。" << std::endl;
			}
			else
			{
				std::cout << "解除好友关系失败：请确认双方是好友关系。" << std::endl;
			}
		}
		else if (choice == 3)
		{
			char id[256];
			if (!inputId("请输入用户 ID：", id, 256))
			{
				return;
			}
			m_network.showFriends(id);
		}
	}
}

// 关系查询子菜单
void Menu::queryMenu()
{
	while (true)
	{
		std::cout << std::endl;
		std::cout << "========== 关系查询 ==========" << std::endl;
		std::cout << "1. 最短好友链" << std::endl;
		std::cout << "2. 共同好友" << std::endl;
		std::cout << "3. 好友推荐" << std::endl;
		std::cout << "0. 返回上一级" << std::endl;
		int choice = inputChoice(3);
		if (choice == 0)
		{
			return;
		}
		else if (choice == 1)
		{
			char id1[256];
			char id2[256];
			if (!inputId("请输入起始用户 ID：", id1, 256))
			{
				return;
			}
			if (!inputId("请输入目标用户 ID：", id2, 256))
			{
				return;
			}
			if (m_network.findIndex(id1) == -1 || m_network.findIndex(id2) == -1)
			{
				std::cout << "查询失败：用户不存在，请核对输入。" << std::endl;
				continue;
			}
			m_analyzer.shortestPath(id1, id2);
		}
		else if (choice == 2)
		{
			char id1[256];
			char id2[256];
			if (!inputId("请输入第一个用户 ID：", id1, 256))
			{
				return;
			}
			if (!inputId("请输入第二个用户 ID：", id2, 256))
			{
				return;
			}
			if (m_network.findIndex(id1) == -1 || m_network.findIndex(id2) == -1)
			{
				std::cout << "查询失败：用户不存在，请核对输入。" << std::endl;
				continue;
			}
			m_analyzer.commonFriends(id1, id2);
		}
		else if (choice == 3)
		{
			char id[256];
			if (!inputId("请输入用户 ID：", id, 256))
			{
				return;
			}
			if (m_network.findIndex(id) == -1)
			{
				std::cout << "查询失败：用户不存在，请核对输入。" << std::endl;
				continue;
			}
			m_analyzer.recommendFriends(id);
		}
	}
}

// 网络分析子菜单
void Menu::analysisMenu()
{
	while (true)
	{
		std::cout << std::endl;
		std::cout << "========== 网络分析 ==========" << std::endl;
		std::cout << "1. 连通分量分析" << std::endl;
		std::cout << "0. 返回上一级" << std::endl;
		int choice = inputChoice(1);
		if (choice == 0)
		{
			return;
		}
		else if (choice == 1)
		{
			if (m_network.getUsernum() == 0)
			{
				std::cout << "当前网络没有用户，无法分析。" << std::endl;
				continue;
			}
			m_analyzer.connectedComponents();
		}
	}
}

// 数据管理子菜单
void Menu::dataMenu()
{
	while (true)
	{
		std::cout << std::endl;
		std::cout << "========== 数据管理 ==========" << std::endl;
		std::cout << "1. 保存数据" << std::endl;
		std::cout << "2. 加载数据" << std::endl;
		std::cout << "0. 返回上一级" << std::endl;
		int choice = inputChoice(2);
		if (choice == 0)
		{
			return;
		}
		else if (choice == 1)
		{
			if (m_filemanager.save())
			{
				m_saved = true;
			}
		}
		else if (choice == 2)
		{
			if (m_filemanager.load())
			{
				m_saved = true;
			}
			else
			{
				std::cout << "加载失败，已保留当前网络数据。" << std::endl;
			}
		}
	}
}

// 退出前的保存确认
bool Menu::confirmSaveBeforeExit()
{
	if (m_saved)
	{
		return true;
	}
	char ans[16];
	while (true)
	{
		std::cout << "存在未保存的修改，是否保存？(y=保存并退出 / n=不保存直接退出 / c=取消退出)：";
		if (!readInput(ans, 16))
		{
			return true;  // EOF 视为直接退出
		}
		if (std::strcmp(ans, "y") == 0 || std::strcmp(ans, "Y") == 0)
		{
			if (m_filemanager.save())
			{
				m_saved = true;
				return true;
			}
			std::cout << "保存失败，可重新输入 y 重试，或输入 c 取消退出。" << std::endl;
		}
		else if (std::strcmp(ans, "n") == 0 || std::strcmp(ans, "N") == 0)
		{
			return true;
		}
		else if (std::strcmp(ans, "c") == 0 || std::strcmp(ans, "C") == 0)
		{
			return false;
		}
		else
		{
			std::cout << "请输入 y、n 或 c。" << std::endl;
		}
	}
}

// 构造：关联网络与分析器，并创建文件管理器
Menu::Menu(SocialNetwork& network, NetworkAnalyzer& analyzer)
	: m_network(network), m_analyzer(analyzer), m_filemanager(network), m_saved(true)
{
}

// 启动并进入主循环
void Menu::run()
{
	// 启动时自动加载已有数据（首次运行无数据文件则跳过）
	if (m_filemanager.dataFilesExist())
	{
		if (m_filemanager.load())
		{
			m_saved = true;
		}
	}

	while (true)
	{
		std::cout << std::endl;
		std::cout << "========== 社交网络分析系统 ==========" << std::endl;
		std::cout << "1. 用户管理" << std::endl;
		std::cout << "2. 好友管理" << std::endl;
		std::cout << "3. 关系查询" << std::endl;
		std::cout << "4. 网络分析" << std::endl;
		std::cout << "5. 数据管理" << std::endl;
		std::cout << "0. 退出系统" << std::endl;
		int choice = inputChoice(5);
		switch (choice)
		{
		case 0:
			if (confirmSaveBeforeExit())
			{
				std::cout << "感谢使用，再见！" << std::endl;
				return;
			}
			break;
		case 1:
			userMenu();
			break;
		case 2:
			friendMenu();
			break;
		case 3:
			queryMenu();
			break;
		case 4:
			analysisMenu();
			break;
		case 5:
			dataMenu();
			break;
		default:
			break;
		}
	}
}
