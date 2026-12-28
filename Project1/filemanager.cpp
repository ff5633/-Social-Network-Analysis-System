#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cerrno>
#include <iostream>
#include "filemanager.h"

// 构造：关联网络并记录文件名
FileManager::FileManager(SocialNetwork& network, const char* usersPath, const char* friendsPath)
	: m_network(network)
{
	std::snprintf(m_usersPath, sizeof(m_usersPath), "%s", usersPath);
	std::snprintf(m_friendsPath, sizeof(m_friendsPath), "%s", friendsPath);
}

// 读取一行并去掉行尾换行符：返回 1=读到完整一行，0=到文件尾，-1=行过长未读全
int FileManager::readLine(char* buffer, int size, FILE* fp, int& lineNo)
{
	++lineNo;
	if (std::fgets(buffer, size, fp) == NULL)
	{
		return std::ferror(fp) ? -1 : 0;
	}
	// 兼容记事本保存的带 UTF-8 BOM 的文件
	if (lineNo == 1 && std::strncmp(buffer, "\xEF\xBB\xBF", 3) == 0)
	{
		std::memmove(buffer, buffer + 3, std::strlen(buffer + 3) + 1);
	}
	size_t len = std::strlen(buffer);
	if (len > 0 && buffer[len - 1] == '\n')
	{
		buffer[len - 1] = '\0';
		if (len >= 2 && buffer[len - 2] == '\r')
		{
			buffer[len - 2] = '\0';
		}
		return 1;
	}
	// 未读到换行：若已到文件尾则是最后一行（无换行），否则说明行过长未读全
	if (std::feof(fp))
	{
		return 1;
	}
	return -1;
}

// 按 | 拆分一行，空字段也保留
int FileManager::splitLine(char* line, char* fields[], int maxFields)
{
	int count = 0;
	char* start = line;
	char* p = line;
	while (*p != '\0' && count < maxFields)
	{
		if (*p == '|')
		{
			*p = '\0';
			fields[count++] = start;
			start = p + 1;
		}
		++p;
	}
	if (count < maxFields)
	{
		fields[count++] = start;
	}
	return count;
}

// 判断字符串是否全部由数字组成（非空）
bool FileManager::isAllDigits(const char* s)
{
	if (s == NULL || *s == '\0')
	{
		return false;
	}
	for (const char* p = s; *p != '\0'; ++p)
	{
		if (*p < '0' || *p > '9')
		{
			return false;
		}
	}
	return true;
}

// 判断文件是否存在
bool FileManager::fileExists(const char* path)
{
	FILE* fp = NULL;
	int error = fopen_s(&fp, path, "rb");
	if (fp != NULL)
	{
		std::fclose(fp);
	}
	// 没有读取权限也不能当成首次运行
	return error != ENOENT;
}

// 数据文件是否存在
bool FileManager::dataFilesExist() const
{
	return fileExists(m_usersPath) || fileExists(m_friendsPath);
}

// 将用户数据写入文件（ID|用户名|简介|注册时间）
bool FileManager::writeUsersToFile(const char* path)
{
	FILE* fp = NULL;
	if (fopen_s(&fp, path, "w") != 0)
	{
		return false;
	}
	bool ok = true;
	int num = m_network.getUsernum();
	for (int i = 0; i < num; ++i)
	{
		const User* user = m_network.getUser(i);
		if (std::fprintf(fp, "%s|%s|%s|%s\n",
			user->getid().c_str(), user->getname().c_str(),
			user->getoutline().c_str(), user->getregtime().c_str()) < 0)
		{
			ok = false;
			break;
		}
	}
	if (std::fclose(fp) != 0)
	{
		ok = false;
	}
	return ok;
}

// 将好友数据写入文件（ID1|ID2|时间戳，每条无向边只保存一次）
bool FileManager::writeFriendsToFile(const char* path)
{
	FILE* fp = NULL;
	if (fopen_s(&fp, path, "w") != 0)
	{
		return false;
	}
	bool ok = true;
	int num = m_network.getUsernum();
	for (int i = 0; i < num; ++i)
	{
		const User* user = m_network.getUser(i);
		int friendCount = m_network.getFriendCount(i);
		for (int k = 0; k < friendCount; ++k)
		{
			std::string friendid;
			std::time_t addtime = 0;
			if (!m_network.getFriendAt(i, k, friendid, addtime))
			{
				ok = false;
				break;
			}
			int j = m_network.findIndex(friendid);
			if (j == -1)
			{
				ok = false;
				break;
			}
			if (i >= j)
			{
				continue;  // 只保存 i < j 的无向边一次
			}
			if (std::fprintf(fp, "%s|%s|%lld\n",
				user->getid().c_str(), friendid.c_str(), (long long)addtime) < 0)
			{
				ok = false;
				break;
			}
		}
		if (!ok)
		{
			break;
		}
	}
	if (std::fclose(fp) != 0)
	{
		ok = false;
	}
	return ok;
}

// 从文件加载数据
bool FileManager::load()
{
	// 先加载到临时网络，全部合法后再替换，失败则保留原网络
	SocialNetwork temp;

	// 第一步：读用户
	FILE* fusers = NULL;
	if (fopen_s(&fusers, m_usersPath, "r") != 0)
	{
		std::cout << "加载失败：无法打开用户文件 " << m_usersPath << std::endl;
		return false;
	}
	char line[4096];
	int lineNo = 0;
	bool ok = true;
	int r = 0;
	while ((r = FileManager::readLine(line, 4096, fusers, lineNo)) == 1)
	{
		if (line[0] == '\0')
		{
			continue;  // 跳过空行
		}
		char* fields[8];
		int n = FileManager::splitLine(line, fields, 8);
		if (n != 4)
		{
			std::cout << "加载失败：文件 " << m_usersPath << " 第 " << lineNo
				<< " 行字段数错误（应为 4 个字段）" << std::endl;
			ok = false;
			break;
		}
		const char* id = fields[0];
		const char* name = fields[1];
		const char* outline = fields[2];
		const char* regtime = fields[3];
		if (id[0] == '\0' || std::strpbrk(id, " \t") != NULL || std::strlen(id) >= 256 ||
			name[0] == '\0' || name[0] == ' ' || name[0] == '\t' || regtime[0] == '\0')
		{
			std::cout << "加载失败：文件 " << m_usersPath << " 第 " << lineNo
				<< " 行的 ID、用户名或注册时间无效" << std::endl;
			ok = false;
			break;
		}
		// 由 char* 构造 std::string 交给网络层
		if (!temp.addUser(User(id, name, outline, regtime)))
		{
			std::cout << "加载失败：文件 " << m_usersPath << " 第 " << lineNo
				<< " 行存在重复 ID：" << id << std::endl;
			ok = false;
			break;
		}
	}
	std::fclose(fusers);
	if (!ok)
	{
		return false;  // 保留原网络
	}
	if (r == -1)
	{
		std::cout << "加载失败：文件 " << m_usersPath << " 第 " << lineNo << " 行过长或读取出错" << std::endl;
		return false;
	}

	// 第二步：读好友关系
	FILE* ffriends = NULL;
	if (fopen_s(&ffriends, m_friendsPath, "r") != 0)
	{
		std::cout << "加载失败：无法打开好友文件 " << m_friendsPath << std::endl;
		return false;
	}
	lineNo = 0;
	r = 0;
	while ((r = FileManager::readLine(line, 4096, ffriends, lineNo)) == 1)
	{
		if (line[0] == '\0')
		{
			continue;
		}
		char* fields[8];
		int n = FileManager::splitLine(line, fields, 8);
		if (n != 3)
		{
			std::cout << "加载失败：文件 " << m_friendsPath << " 第 " << lineNo
				<< " 行字段数错误（应为 3 个字段）" << std::endl;
			ok = false;
			break;
		}
		const char* id1 = fields[0];
		const char* id2 = fields[1];
		const char* tstr = fields[2];
		if (id1[0] == '\0' || id2[0] == '\0')
		{
			std::cout << "加载失败：文件 " << m_friendsPath << " 第 " << lineNo
				<< " 行存在空 ID" << std::endl;
			ok = false;
			break;
		}
		if (temp.findIndex(id1) == -1 || temp.findIndex(id2) == -1)
		{
			std::cout << "加载失败：文件 " << m_friendsPath << " 第 " << lineNo
				<< " 行存在未知端点：" << id1 << " 或 " << id2 << std::endl;
			ok = false;
			break;
		}
		errno = 0;
		long long seconds = std::strtoll(tstr, NULL, 10);
		std::time_t addtime = (std::time_t)seconds;
		std::tm date;
		if (errno == ERANGE || !FileManager::isAllDigits(tstr) || localtime_s(&date, &addtime) != 0)
		{
			std::cout << "加载失败：文件 " << m_friendsPath << " 第 " << lineNo
				<< " 行时间戳无效：" << tstr << std::endl;
			ok = false;
			break;
		}
		if (!temp.addFriend(id1, id2, addtime))
		{
			std::cout << "加载失败：文件 " << m_friendsPath << " 第 " << lineNo
				<< " 行好友关系无效或重复" << std::endl;
			ok = false;
			break;
		}
	}
	std::fclose(ffriends);
	if (!ok)
	{
		return false;  // 保留原网络
	}
	if (r == -1)
	{
		std::cout << "加载失败：文件 " << m_friendsPath << " 第 " << lineNo << " 行过长或读取出错" << std::endl;
		return false;
	}

	// 全部合法，替换当前网络
	m_network = temp;
	std::cout << "加载成功：共 " << m_network.getUsernum() << " 名用户，"
		<< m_network.getEdgeCount() << " 条好友关系" << std::endl;
	return true;
}

// 保存数据到文件
bool FileManager::save()
{
	char usersTmp[260];
	char friendsTmp[260];
	char usersBak[260];
	char friendsBak[260];
	std::snprintf(usersTmp, sizeof(usersTmp), "%s.tmp", m_usersPath);
	std::snprintf(friendsTmp, sizeof(friendsTmp), "%s.tmp", m_friendsPath);
	std::snprintf(usersBak, sizeof(usersBak), "%s.bak", m_usersPath);
	std::snprintf(friendsBak, sizeof(friendsBak), "%s.bak", m_friendsPath);

	// 第一步：写入临时文件
	if (!writeUsersToFile(usersTmp))
	{
		std::remove(usersTmp);
		std::cout << "保存失败：写入用户临时文件失败" << std::endl;
		return false;
	}
	if (!writeFriendsToFile(friendsTmp))
	{
		std::remove(friendsTmp);
		std::cout << "保存失败：写入好友临时文件失败" << std::endl;
		std::remove(usersTmp);
		return false;
	}

	// 第二步：备份旧文件
	std::remove(usersBak);
	std::remove(friendsBak);
	bool hadUsers = fileExists(m_usersPath);
	bool hadFriends = fileExists(m_friendsPath);
	if (hadUsers && std::rename(m_usersPath, usersBak) != 0)
	{
		std::cout << "保存失败：备份用户文件失败" << std::endl;
		std::remove(usersTmp);
		std::remove(friendsTmp);
		return false;
	}
	if (hadFriends && std::rename(m_friendsPath, friendsBak) != 0)
	{
		std::cout << "保存失败：备份好友文件失败" << std::endl;
		if (hadUsers)
		{
			std::rename(usersBak, m_usersPath);
		}
		std::remove(usersTmp);
		std::remove(friendsTmp);
		return false;
	}

	// 第三步：用临时文件替换
	if (std::rename(usersTmp, m_usersPath) != 0)
	{
		std::cout << "保存失败：替换用户文件失败，已恢复备份" << std::endl;
		if (hadUsers)
		{
			std::rename(usersBak, m_usersPath);
		}
		if (hadFriends)
		{
			std::rename(friendsBak, m_friendsPath);
		}
		std::remove(friendsTmp);
		return false;
	}
	if (std::rename(friendsTmp, m_friendsPath) != 0)
	{
		std::cout << "保存失败：替换好友文件失败，已恢复备份" << std::endl;
		std::remove(m_usersPath);
		if (hadUsers)
		{
			std::rename(usersBak, m_usersPath);
		}
		if (hadFriends)
		{
			std::rename(friendsBak, m_friendsPath);
		}
		return false;
	}

	// 第四步：删除备份
	std::remove(usersBak);
	std::remove(friendsBak);
	std::cout << "保存成功：共 " << m_network.getUsernum() << " 名用户，"
		<< m_network.getEdgeCount() << " 条好友关系" << std::endl;
	return true;
}
