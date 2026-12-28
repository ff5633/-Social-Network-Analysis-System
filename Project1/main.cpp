#include <cstdlib>
#include "menu.h"

int main()
{
	// Windows 控制台和数据文件统一使用 UTF-8
	std::system("chcp 65001 <nul >nul");

	SocialNetwork network;
	NetworkAnalyzer analyzer(network);
	Menu menu(network, analyzer);
	menu.run();
	return 0;
}
