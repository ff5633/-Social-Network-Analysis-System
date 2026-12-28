#pragma once
#include "socialnetwork.h"
#include "networkanalyzer.h"
#include "filemanager.h"

// 控制台菜单类：负责菜单导航、输入校验、删除确认与结果提示
class Menu
{
private:
	SocialNetwork& m_network;        // 网络数据（引用，各级菜单共享同一份）
	NetworkAnalyzer& m_analyzer;     // 网络分析器（由外部传入，与网络共享数据）
	FileManager m_filemanager;       // 文件读写管理（基于同一份网络数据）
	bool m_saved;                    // 是否有未保存的修改

	// 读取一行输入到 char 缓冲，成功返回 true（遇到 EOF 返回 false）
	static bool readInput(char* buffer, int size);
	// 读取并校验用户 ID（非空、不含竖线）
	bool inputId(const char* prompt, char* id, int size);
	// 读取并校验用户名（非空、不以空格开头、不含竖线）
	bool inputName(const char* prompt, char* name, int size);
	// 读取并校验菜单选项（0 ~ maxChoice）
	int inputChoice(int maxChoice);

	// 各子菜单
	void userMenu();
	void friendMenu();
	void queryMenu();
	void analysisMenu();
	void dataMenu();
	// 修改成功后立即保存，失败时保留未保存状态
	void saveChanges();
	// 退出前的保存确认（返回 true 表示可以退出）
	bool confirmSaveBeforeExit();

public:
	Menu(SocialNetwork& network, NetworkAnalyzer& analyzer);
	// 启动并进入主循环
	void run();
};
