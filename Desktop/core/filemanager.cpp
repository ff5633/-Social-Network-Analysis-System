#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <errno.h>
#include "filemanager.h"
#include "friendreport.h"

#ifdef _WIN32
#include <windows.h>
#endif

static bool writeCsvLine(FILE* file, const std::vector<std::string>& fields)
{
    std::string line;
    for (const auto& s : fields) {
        if (!line.empty()) line += ',';
        line += '"';
        // 防止表格软件把外部输入解释为公式。
        auto pos = s.find_first_not_of(" \t\r\n");
        if (pos != std::string::npos && std::string("=+-@").find(s[pos]) != std::string::npos)
            line += '\'';
        for (char c : s) {
            if (c == '"') line += '"';
            line += c;
        }
        line += '"';
    }
    line += "\r\n";
    return std::fwrite(line.data(), 1, line.size(), file) == line.size();
}

// CSV 是可重新生成的查看副本。单独替换，失败不影响两份正式存档。
static bool writeFriendReport(SocialNetwork& net)
{
    const char* tmp = "friends_report.csv.tmp";
    const char* dest = "friends_report.csv";
    FILE* file = std::fopen(tmp, "wb");
    if (!file) return false;
    bool ok = std::fputs("\xEF\xBB\xBF", file) >= 0 && writeCsvLine(file, reportHeaders());
    for (const auto& row : friendRows(net))
        if (ok) ok = writeCsvLine(file, reportFields(net, row));
    if (std::fclose(file) != 0) ok = false;
#ifdef _WIN32
    if (ok) ok = MoveFileExA(tmp, dest, MOVEFILE_REPLACE_EXISTING) != 0;
#else
    if (ok) ok = std::rename(tmp, dest) == 0;
#endif
    if (!ok) std::remove(tmp);
    return ok;
}

// 先读用户，再读好友。两份数据都正确才替换当前网络。
int loadData(SocialNetwork* network)
{
	FILE* users = fopen("users.txt", "r");
	int noUsers = (users == NULL && errno == ENOENT);
	FILE* friends = fopen("friends.txt", "r");
	int noFriends = (friends == NULL && errno == ENOENT);

	if (noUsers && noFriends)
	{
		printf("尚无存档，请先添加用户。\n");
		return 0;
	}
	if (users == NULL || friends == NULL)
	{
		printf("加载失败：无法打开 %s。\n", users == NULL ? "users.txt" : "friends.txt");
		if (users != NULL) fclose(users);
		if (friends != NULL) fclose(friends);
		return -1;
	}

	SocialNetwork temp;
	char line[4096];
	const char* error = NULL;

	for (int i = 0; i < 2; ++i)
	{
		FILE* fp = (i == 0) ? users : friends;
		int lineNo = 0;
		while (fgets(line, sizeof(line), fp) != NULL)
		{
			++lineNo;
			if (strchr(line, '\n') == NULL && !feof(fp))
			{
				error = "这一行太长";
				break;
			}
			line[strcspn(line, "\r\n")] = '\0';
			char* p = line;
			// 跳过记事本可能写在文件开头的 UTF-8 标记
			if (lineNo == 1 && strncmp(p, "\xEF\xBB\xBF", 3) == 0)
			{
				p += 3;
			}
			if (*p == '\0') continue;

			// 把分隔符换成字符串结束符，保留空简介，例如 001|张三||2026-12-01
			char* field[4];
			int count = 1;
			field[0] = p;
			while (*p != '\0')
			{
				if (*p == '|')
				{
					if (count == 4)
					{
						error = "字段过多";
						break;
					}
					*p = '\0';
					field[count++] = p + 1;
				}
				++p;
			}
			if (error != NULL) break;

			if (i == 0)
			{
				// 用户 ID | 用户名 | 简介 | 注册时间
				if (count != 4 || field[0][0] == '\0' || strlen(field[0]) >= 256 ||
					strpbrk(field[0], " \t") != NULL || field[1][0] == '\0' ||
					field[1][0] == ' ' || field[1][0] == '\t' || field[3][0] == '\0')
				{
					error = "用户信息格式错误";
					break;
				}
				if (!temp.addUser(User(field[0], field[1], field[2], field[3])))
				{
					error = "用户 ID 重复";
					break;
				}
			}
			else
			{
				// 用户 ID | 好友 ID | 建立关系的时间戳
				if (count != 3 || field[0][0] == '\0' || field[1][0] == '\0')
				{
					error = "好友信息格式错误";
					break;
				}
				if (temp.findIndex(field[0]) == -1 || temp.findIndex(field[1]) == -1)
				{
					error = "好友关系中的用户不存在";
					break;
				}
				errno = 0;
				time_t added = (time_t)strtoll(field[2], NULL, 10);
				if (errno == ERANGE || field[2][0] == '\0' ||
					strspn(field[2], "0123456789") != strlen(field[2]) || localtime(&added) == NULL)
				{
					error = "时间戳无效";
					break;
				}
				if (!temp.addFriend(field[0], field[1], added))
				{
					error = "好友关系无效或重复";
					break;
				}
			}
		}
		if (ferror(fp)) error = "文件读取出错";
		if (error != NULL)
		{
			printf("加载失败：%s 第 %d 行，%s。\n", i == 0 ? "users.txt" : "friends.txt", lineNo, error);
			break;
		}
	}
	fclose(users);
	fclose(friends);
	if (error != NULL) return -1;

	*network = temp;
	printf("加载成功：共 %d 名用户，%d 条好友关系\n", network->getUsernum(), network->getEdgeCount());
	return 1;
}

// 写入临时文件，两个文件都写完并关闭成功后再替换旧存档。
int saveData(SocialNetwork* network, bool* reportSaved)
{
	if (reportSaved) *reportSaved = false;
	FILE* users = fopen("users.txt.tmp", "w");
	FILE* friends = fopen("friends.txt.tmp", "w");
	if (users == NULL || friends == NULL)
	{
		if (users != NULL)
		{
			fclose(users);
			remove("users.txt.tmp");
		}
		if (friends != NULL)
		{
			fclose(friends);
			remove("friends.txt.tmp");
		}
		printf("保存失败：无法创建临时文件，修改仍在内存中。\n");
		return 0;
	}

	int ok = 1;
	int n = network->getUsernum();
	for (int i = 0; i < n && ok; ++i)
	{
		const User* user = network->getUser(i);
		if (fprintf(users, "%s|%s|%s|%s\n", user->getid().c_str(), user->getname().c_str(),
			user->getoutline().c_str(), user->getregtime().c_str()) < 0)
		{
			ok = 0;
			break;
		}

		int count = network->getFriendCount(i);
		for (int k = 0; k < count; ++k)
		{
			std::string friendId;
			time_t added;
			if (!network->getFriendAt(i, k, friendId, added))
			{
				ok = 0;
				break;
			}
			int j = network->findIndex(friendId);
			if (j < 0)
			{
				ok = 0;
				break;
			}
			// 双方链表都有这条记录，只保存下标较小的一方。
			if (i < j && fprintf(friends, "%s|%s|%lld\n",
				user->getid().c_str(), friendId.c_str(), (long long)added) < 0)
			{
				ok = 0;
				break;
			}
		}
	}
	if (fclose(users) != 0) ok = 0;
	if (fclose(friends) != 0) ok = 0;

	// 首次保存时没有旧文件。替换失败时，用备份恢复原来的两份文件。
	int userBackup = 0, friendBackup = 0, userReplaced = 0;
	if (ok)
	{
		userBackup = (rename("users.txt", "users.txt.bak") == 0);
		if (!userBackup && errno != ENOENT) ok = 0;
	}
	if (ok)
	{
		friendBackup = (rename("friends.txt", "friends.txt.bak") == 0);
		if (!friendBackup && errno != ENOENT) ok = 0;
	}
	if (ok)
	{
		userReplaced = (rename("users.txt.tmp", "users.txt") == 0);
		if (!userReplaced || rename("friends.txt.tmp", "friends.txt") != 0) ok = 0;
	}
	if (!ok)
	{
		if (userReplaced) remove("users.txt");
		if (userBackup) rename("users.txt.bak", "users.txt");
		if (friendBackup) rename("friends.txt.bak", "friends.txt");
		remove("users.txt.tmp");
		remove("friends.txt.tmp");
		printf("保存失败，修改仍在内存中，请检查数据文件和备份文件。\n");
		return 0;
	}
	if (userBackup) remove("users.txt.bak");
	if (friendBackup) remove("friends.txt.bak");
	bool exported = writeFriendReport(*network);
	if (reportSaved) *reportSaved = exported;
	if (!exported) printf("好友明细表未更新，请关闭占用 CSV 的程序后重新保存。\n");
	printf("保存成功：共 %d 名用户，%d 条好友关系\n", n, network->getEdgeCount());
	return 1;
}
