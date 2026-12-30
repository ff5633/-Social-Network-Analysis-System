#pragma once
#include "socialnetwork.h"

// 加载成功返回 1，首次运行没有文件返回 0，读取失败返回 -1
int loadData(SocialNetwork* network);

// 保存成功返回 1，失败返回 0
int saveData(SocialNetwork* network, bool* reportSaved = nullptr);
