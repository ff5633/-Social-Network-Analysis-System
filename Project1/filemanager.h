#pragma once
#include <cstdio>
#include "socialnetwork.h"

// 文件读写管理类（C 语言风格文件操作）
// 底层网络数据由 SocialNetwork（C++ 类）提供，
// 本类负责用 C 风格文件函数 fopen/fgets/fprintf/fclose/rename 完成持久化。
class FileManager
{
private:
	SocialNetwork& m_network;   // 关联的网络数据（引用，与菜单共享同一份数据）
	char m_usersPath[256];      // 用户文件名
	char m_friendsPath[256];    // 好友文件名

	// 读取一行并去掉行尾换行符；返回 1=读到完整一行，0=到文件尾，-1=行过长未读全
	static int readLine(char* buffer, int size, FILE* fp, int& lineNo);
	// 按 | 拆分一行，返回字段个数（空字段也保留），fields 指向 buffer 内部
	static int splitLine(char* line, char* fields[], int maxFields);
	// 判断字符串是否全部由数字组成（非空）
	static bool isAllDigits(const char* s);
	// 判断文件是否存在
	static bool fileExists(const char* path);
	// 将用户数据写入指定文件
	bool writeUsersToFile(const char* path);
	// 将好友数据写入指定文件（每条无向边只保存一次）
	bool writeFriendsToFile(const char* path);

public:
	FileManager(SocialNetwork& network,
		const char* usersPath = "users.txt",
		const char* friendsPath = "friends.txt");

	// 数据文件是否存在（用于启动时判断是否需要加载）
	bool dataFilesExist() const;
	// 从文件加载数据（先读用户再读好友），全部合法才替换当前网络，否则保留原网络
	bool load();
	// 保存数据到文件（先写临时文件，成功后替换旧文件，失败时恢复备份）
	bool save();
};
