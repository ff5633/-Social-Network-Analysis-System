# 社交网络分析系统 · 控制台版

在 Visual Studio 中打开 [Project1.slnx](Project1.slnx) 或 [Project1.vcxproj](Project1.vcxproj)，选择 x64，按 Ctrl+F5 运行。需要安装 C++ 桌面开发工具。项目使用本机默认工具集和 UTF-8 编码。

入口是 `main.cpp`，菜单在 `menu.cpp`，读写存档在 `filemanager.cpp`。启动时从工作目录载入 `users.txt` 和 `friends.txt`。在 Visual Studio 默认配置下，工作目录就是本文件夹。命令行运行时，请先进入此目录。

- `users.txt` 每行保存用户 ID、用户名、简介和注册时间。
- `friends.txt` 每行保存一对用户 ID 和建立好友关系的时间戳。

两个文件均以竖线分隔字段。请成对备份。控制台只读写这两份文本存档。

编译 Debug 版后，可在本目录运行 `python tests/roundtrip.py x64/Debug/Project1.exe`。测试使用临时数据。
