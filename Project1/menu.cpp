#include <iostream>
#include <cstring>
#include <cstdlib>
#include <cerrno>
#include <ctime>
#include "menu.h"
#include "tools.h"

// 读取一行输入到 char 缓冲
bool Menu::readInput(char* buffer, int size)
{
	while (!std::cin.getline(buffer, size))
	{
		if (std::cin.eof() || std::cin.bad())
		{
			buffer[0] = '\0';
			return false;
		}
		// 丢弃整行，避免把过长的 ID 截断成另一个用户的 ID
		std::cin.clear();
		while (std::cin.get() != '\n' && !std::cin.eof())
		{
		}
		std::cout << "输入过长，请重新输入：";
	}
	return true;
}

// 读取并校验用户 ID
bool Menu::inputId(const char* prompt, char* id, int size)
{
	while (true)
	{
		std::cout << prompt;
		if (!readInput(id, size))
		{
			return false;
		}
		if (id[0] == '\0' || std::strpbrk(id, " \t|") != NULL)
		{
			std::cout << "ID 不能为空，也不能包含空格或竖线。" << std::endl;
			continue;
		}
		return true;
	}
}

// 读取并校验用户名
bool Menu::inputName(const char* prompt, char* name, int size)
{
	while (true)
	{
		std::cout << prompt;
		if (!readInput(name, size))
		{
			return false;
		}
		if (name[0] == '\0' || name[0] == ' ' || name[0] == '\t' || std::strchr(name, '|') != NULL)
		{
			std::cout << "用户名不能为空、以空白开头或包含竖线。" << std::endl;
			continue;
		}
		return true;
	}
}

// 菜单选项和目标社区数都可以是多位整数
int Menu::inputChoice(int maxChoice)
{
	char temp[32];
	while (true)
	{
		std::cout << "请输入数字（0-" << maxChoice << "）：";
		if (!readInput(temp, sizeof(temp)))
		{
			return 0;
		}
		char* end;
		errno = 0;
		long value = std::strtol(temp, &end, 10);
		if (temp[0] >= '0' && temp[0] <= '9' && *end == '\0' && errno == 0 && value <= maxChoice)
		{
			return (int)value;
		}
		std::cout << "输入无效，请重新输入。" << std::endl;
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
		std::cout << "3. 查看所有用户" << std::endl;
		std::cout << "0. 返回上一级" << std::endl;
		int choice = inputChoice(3);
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
			if (std::strchr(outline, '|') != NULL)
			{
				std::cout << "添加失败：个人简介不能包含竖线 |，请重试。" << std::endl;
				continue;
			}
			std::string regtime = formatTime(std::time(NULL));
			if (m_network.addUser(User(id, name, outline, regtime)))
			{
				std::cout << "添加用户成功。" << std::endl;
				saveChanges();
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
					std::cout << "删除用户成功。" << std::endl;
					saveChanges();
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
		else if (choice == 3)
		{
			int n = m_network.getUsernum();
			std::cout << "用户总数：" << n << std::endl;
			for (int i = 0; i < n; ++i)
			{
				const User* user = m_network.getUser(i);
				std::cout << user->getid() << "  " << user->getname()
					<< "  好友数：" << m_network.getFriendCount(i)
					<< "  简介：" << user->getoutline()
					<< "  注册时间：" << user->getregtime() << std::endl;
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
				std::cout << "建立好友关系成功。" << std::endl;
				saveChanges();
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
				std::cout << "解除好友关系成功。" << std::endl;
				saveChanges();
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
			if (std::strcmp(id1, id2) == 0)
			{
				std::cout << "请指定两个不同的用户。" << std::endl;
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
		std::cout << "2. GN 社区划分和社区间连接密度" << std::endl;
		std::cout << "0. 返回上一级" << std::endl;
		int choice = inputChoice(2);
		if (choice == 0)
		{
			return;
		}
		int n = m_network.getUsernum();
		if (n == 0)
		{
			std::cout << "当前网络没有用户，无法分析。" << std::endl;
			continue;
		}
		if (choice == 1)
		{
			m_analyzer.connectedComponents();
		}
		else
		{
			std::cout << "目标社区数（0 取消）" << std::endl;
			int target = inputChoice(n);
			if (target > 0)
			{
				m_analyzer.girvanNewman(target);
			}
		}
	}
}

void Menu::saveChanges()
{
	m_saved = m_filemanager.save();
	if (!m_saved)
	{
		std::cout << "修改仍在内存中，请在数据管理中重试保存。" << std::endl;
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
			if (!m_saved)
			{
				std::cout << "重新加载会丢失未保存的修改，确认加载？(y/n)：";
				char answer[16];
				if (!readInput(answer, sizeof(answer)) ||
					(std::strcmp(answer, "y") != 0 && std::strcmp(answer, "Y") != 0))
				{
					continue;
				}
			}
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
	if (m_filemanager.dataFilesExist() && !m_filemanager.load())
	{
		// 不用空网络覆盖读取失败的文件
		std::cout << "请检查 users.txt 和 friends.txt 后重新启动。原文件已保留。" << std::endl;
		return;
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
