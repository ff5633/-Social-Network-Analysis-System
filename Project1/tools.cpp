#define _CRT_SECURE_NO_WARNINGS
#include"tools.h"
//时间格式化函数
std::string formatTime(std::time_t formaltime)
{
	std::tm timeinfo;
	std::tm* tem= std::localtime(&formaltime);
	if (tem == NULL)
	{
		return "Time transformation failed";
	}
	timeinfo = *tem;
	char buffer[32] = {};
	if (std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &timeinfo) == 0)
	{
		return "Time formatting failed";
	}
	return buffer;
}