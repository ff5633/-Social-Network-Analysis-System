#include "socialnetwork.h"
#include "networkanalyzer.h"
#include "menu.h"

#ifdef _WIN32
#include <windows.h>
#endif

// 程序入口：创建网络数据与分析器，进入菜单主循环
int main()
{
#ifdef _WIN32
	// 统一控制台为 UTF-8，保证中文提示与文件名正常显示
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
#endif
	SocialNetwork network;
	NetworkAnalyzer analyzer(network);
	Menu menu(network, analyzer);
	menu.run();
	return 0;
}
