# 社交网络分析系统

两个文件夹都是完整工程，任选一个文件夹即可单独复制、编译和运行。

| 版本 | 打开工程 | 功能 |
| --- | --- | --- |
| [Console 控制台版](Console/README.md) | Visual Studio 打开 [Project1.slnx](Console/Project1.slnx) | 文本菜单、好友关系查询、图遍历和 GN 社区分析，使用两份 TXT 存档 |
| [Desktop 可视化版](Desktop/README.md) | Qt Creator 打开 [SocialGraph.pro](Desktop/SocialGraph.pro) | 交互图谱、路径高亮、社区着色、好友明细与 CSV 导出 |

两版各自维护源码。修改一版的算法不会自动同步到另一版。两版存档格式兼容，交换数据时请复制 `users.txt` 和 `friends.txt` 到另一个目录，避免直接操作同一份存档。

可视化演示可使用 [Desktop/demo](Desktop/demo) 中的示例数据。请先复制到空目录，再选择该目录运行。
