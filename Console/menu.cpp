#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include "menu.h"
#ifdef _WIN32
#include <windows.h>
#endif

#define ID_SIZE 256
#define NAME_SIZE 256
#define OUTLINE_SIZE 1024
static int saved = 1;  // 1 表示已保存，0 表示上次自动保存失败

// 一次读一整行。输入过长时丢弃整行，避免把截短的 ID 当成另一个人。
static int readLine(const char* prompt, char* text, int size)
{
	int ch;
	while (1)
	{
		printf("%s", prompt);
		fflush(stdout);
#ifdef _WIN32
		// 直接读取 Windows 控制台的宽字符，避免中文经过本地代码页。
		HANDLE input = GetStdHandle(STD_INPUT_HANDLE);
		DWORD mode;
		if (GetConsoleMode(input, &mode))
		{
			wchar_t line[OUTLINE_SIZE + 2];
			DWORD used = 0;
			int tooLong = 0;
			for (;;)
			{
				wchar_t part[256];
				DWORD count = 0;
				if (!ReadConsoleW(input, part, 256, &count, NULL) || !count)
					return 0;
				for (DWORD i = 0; i < count; ++i)
				{
					if (part[i] == L'\r' || part[i] == L'\n')
						continue;
					if (used < OUTLINE_SIZE)
						line[used++] = part[i];
					else
						tooLong = 1;
				}
				if (part[count - 1] == L'\n')
					break;
			}
			line[used] = L'\0';
			if (!tooLong && WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS,
				line, -1, text, size, NULL, NULL) > 0)
				return 1;
			puts("输入过长或包含无效字符，请重新输入。");
			continue;
		}
#endif
		// 文件或管道重定向时按原方式读取 UTF-8。
		if (fgets(text, size, stdin) == NULL)
			return 0;

		if (strchr(text, '\n') != NULL)
		{
			text[strcspn(text, "\n")] = '\0';
			return 1;
		}

		ch = getchar();
		if (ch == '\n' || ch == EOF)
			return 1;
		while (ch != '\n' && ch != EOF)
			ch = getchar();
		puts("输入过长，请重新输入。");
	}
}

static int inputChoice(int maxChoice)
{
	char text[32];
	char* end;
	long number;
	while (1)
	{
		printf("请输入数字（0-%d）：", maxChoice);
		if (!readLine("", text, sizeof(text)))
			return 0;
		errno = 0;
		number = strtol(text, &end, 10);
		if (text[0] >= '0' && text[0] <= '9' && *end == '\0'
			&& errno == 0 && number <= maxChoice)
			return (int)number;
		puts("输入无效，请重新输入。");
	}
}

static int inputId(const char* prompt, char* id)
{
	while (readLine(prompt, id, ID_SIZE))
	{
		if (id[0] != '\0' && strpbrk(id, " \t|") == NULL)
			return 1;
		puts("ID 不能为空，也不能包含空格或竖线。");
	}
	return 0;
}

static int confirm(const char* prompt)
{
	char answer[16];
	if (!readLine(prompt, answer, sizeof(answer)))
		return 0;
	return strcmp(answer, "y") == 0 || strcmp(answer, "Y") == 0;
}

// 添加和修改用户时使用相同的输入规则
static int inputName(const char* prompt, char* name)
{
	while (readLine(prompt, name, NAME_SIZE))
	{
		if (name[0] != '\0' && name[0] != ' ' && name[0] != '\t' && !strchr(name, '|'))
			return 1;
		puts("用户名不能为空、以空白开头或包含竖线。");
	}
	return 0;
}

static int inputOutline(const char* prompt, char* outline)
{
	while (readLine(prompt, outline, OUTLINE_SIZE))
	{
		if (!strchr(outline, '|'))
			return 1;
		puts("个人简介不能包含竖线 |，请重新输入。");
	}
	return 0;
}

static void createUser(void)
{
	char id[ID_SIZE], name[NAME_SIZE], outline[OUTLINE_SIZE];
	if (!inputId("请输入用户 ID：", id))
		return;
	if (!inputName("请输入用户名：", name))
		return;
	if (!inputOutline("请输入个人简介（可直接回车跳过）：", outline))
		return;
	if (addUser(id, name, outline))
	{
		puts("添加用户成功。");
		saved = saveNetwork();
	}
	else
		puts("添加用户失败：该 ID 已存在，请核对输入。");
}

static void deleteUser(void)
{
	char id[ID_SIZE];
	if (!inputId("请输入要删除的用户 ID：", id))
		return;
	if (!userExists(id))
	{
		puts("删除失败：该用户不存在，请核对输入。");
		return;
	}
	puts("即将删除用户：");
	showUserInfo(id);
	if (!confirm("确认删除？(y/n)："))
	{
		puts("已取消删除。");
		return;
	}
	if (removeUser(id))
	{
		puts("删除用户成功。");
		saved = saveNetwork();
	}
	else
		puts("删除用户失败，请核对输入。");
}

static void editUser(int choice)
{
	char id[ID_SIZE], name[NAME_SIZE], outline[OUTLINE_SIZE];
	int ok;
	if (!inputId("请输入要修改的用户 ID：", id))
		return;
	if (!userExists(id))
	{
		puts("修改失败：该用户不存在。");
		return;
	}
	showUserInfo(id);
	if (choice == 4)
	{
		if (!inputName("请输入新用户名：", name))
			return;
		ok = modifyUserName(id, name);
	}
	else
	{
		if (!inputOutline("请输入新简介（直接回车清空）：", outline))
			return;
		ok = modifyUserOutline(id, outline);
	}
	if (ok)
	{
		puts("用户资料修改成功。");
		saved = saveNetwork();
	}
	else
		puts("修改失败，请核对输入。");
}

static void userMenu(void)
{
	int choice;
	while (1)
	{
		puts("\n========== 用户管理 ==========");
		puts("1. 添加用户");
		puts("2. 删除用户");
		puts("3. 查看所有用户");
		puts("4. 修改用户名");
		puts("5. 修改个人简介");
		puts("0. 返回上一级");
		choice = inputChoice(5);
		switch (choice)
		{
		case 1: createUser(); break;
		case 2: deleteUser(); break;
		case 3: showAllUsers(); break;
		case 4:
		case 5: editUser(choice); break;
		case 0: return;
		}
	}
}

static void friendMenu(void)
{
	char first[ID_SIZE], second[ID_SIZE];
	int choice;
	while (1)
	{
		puts("\n========== 好友管理 ==========");
		puts("1. 添加好友");
		puts("2. 删除好友");
		puts("3. 查看好友列表");
		puts("4. 查询好友关系");
		puts("0. 返回上一级");
		choice = inputChoice(4);
		if (choice == 0)
			return;
		if (choice == 3)
		{
			if (inputId("请输入用户 ID：", first))
				showFriends(first);
			continue;
		}

		if (!inputId("请输入第一个用户 ID：", first) ||
			!inputId("请输入第二个用户 ID：", second))
			return;
		if (choice == 4)
		{
			if (!userExists(first) || !userExists(second))
				puts("查询失败：用户不存在，请核对输入。");
			else if (strcmp(first, second) == 0)
				puts("请指定两个不同的用户。");
			else if (isFriend(first, second))
				printf("%s 和 %s 是好友。\n", first, second);
			else
				printf("%s 和 %s 不是好友。\n", first, second);
			continue;
		}
		if (choice == 1)
		{
			if (!addFriend(first, second))
			{
				puts("建立好友关系失败：请确认两个用户都存在且尚未成为好友。");
				continue;
			}
			puts("建立好友关系成功。");
		}
		else
		{
			if (!removeFriend(first, second))
			{
				puts("解除好友关系失败：请确认双方是好友关系。");
				continue;
			}
			puts("解除好友关系成功。");
		}
		saved = saveNetwork();
	}
}

static void queryMenu(void)
{
	char first[ID_SIZE], second[ID_SIZE];
	int choice;
	while (1)
	{
		puts("\n========== 关系查询 ==========");
		puts("1. 最短好友链");
		puts("2. 共同好友");
		puts("3. 好友推荐");
		puts("0. 返回上一级");
		choice = inputChoice(3);
		if (choice == 0)
			return;
		if (!inputId("请输入用户 ID：", first))
			return;
		if (!userExists(first))
		{
			puts("查询失败：用户不存在，请核对输入。");
			continue;
		}
		if (choice == 3)
		{
			recommendFriends(first);
			continue;
		}
		if (!inputId("请输入目标用户 ID：", second))
			return;
		if (!userExists(second))
			puts("查询失败：用户不存在，请核对输入。");
		else if (choice == 1)
			shortestPath(first, second);
		else if (strcmp(first, second) == 0)
			puts("请指定两个不同的用户。");
		else
			commonFriends(first, second);
	}
}

static void analysisMenu(void)
{
	int choice, count, target;
	char id[ID_SIZE];
	while (1)
	{
		puts("\n========== 网络分析 ==========");
		puts("1. 连通分量分析");
		puts("2. GN 社区划分和社区间连接密度");
		puts("3. 广度优先遍历（BFS）");
		puts("4. 深度优先遍历（DFS）");
		puts("0. 返回上一级");
		choice = inputChoice(4);
		if (choice == 0)
			return;
		count = userCount();
		if (count == 0)
			puts("当前网络没有用户，无法分析。");
		else if (choice == 1)
			connectedComponents();
		else if (choice == 2)
		{
			puts("目标社区数（0 取消）");
			target = inputChoice(count);
			if (target > 0)
				girvanNewman(target);
		}
		else
		{
			if (!inputId("请输入起点用户 ID：", id))
				return;
			if (!userExists(id))
			{
				puts("遍历失败：该用户不存在。");
				continue;
			}
			if (choice == 3)
			{
				puts("广度优先遍历（BFS）：");
				breadthFirst(id);
			}
			else
			{
				puts("深度优先遍历（DFS）：");
				depthFirst(id);
			}
		}
	}
}

static void dataMenu(void)
{
	while (1)
	{
		puts("\n========== 数据管理 ==========");
		puts("1. 保存数据");
		puts("2. 加载数据");
		puts("0. 返回上一级");
		switch (inputChoice(2))
		{
		case 1:
			if (saveNetwork())
				saved = 1;
			break;
		case 2:
			if (!saved && !confirm("重新加载会丢失未保存的修改，确认加载？(y/n)："))
				break;
			if (loadNetwork() == 1)
				saved = 1;
			else
				puts("未加载数据，已保留当前网络。");
			break;
		case 0:
			return;
		}
	}
}

static int confirmExit(void)
{
	char answer[16];
	while (!saved)
	{
		if (!readLine("存在未保存的修改，是否保存？(y=保存并退出 / n=不保存直接退出 / c=取消退出)：",
			answer, sizeof(answer)))
			return 1;
		if (strcmp(answer, "n") == 0 || strcmp(answer, "N") == 0)
			return 1;
		if (strcmp(answer, "c") == 0 || strcmp(answer, "C") == 0)
			return 0;
		if (strcmp(answer, "y") == 0 || strcmp(answer, "Y") == 0)
		{
			saved = saveNetwork();
			if (!saved)
				puts("保存失败，可重新输入 y 重试，或输入 c 取消退出。");
		}
		else
			puts("请输入 y、n 或 c。");
	}
	return 1;
}

// 主菜单：循环显示选项，进入子菜单后按 0 返回这里。
void runMenu(void)
{
	if (loadNetwork() < 0)
	{
		puts("请检查 users.txt 和 friends.txt 后重新启动。原文件已保留。");
		return;
	}
	while (1)
	{
		puts("\n========== 社交网络分析系统 ==========");
		puts("1. 用户管理");
		puts("2. 好友管理");
		puts("3. 关系查询");
		puts("4. 网络分析");
		puts("5. 数据管理");
		puts("0. 退出系统");
		switch (inputChoice(5))
		{
		case 1: userMenu(); break;
		case 2: friendMenu(); break;
		case 3: queryMenu(); break;
		case 4: analysisMenu(); break;
		case 5: dataMenu(); break;
		case 0:
			if (confirmExit())
			{
				puts("感谢使用，再见！");
				return;
			}
			break;
		}
	}
}
