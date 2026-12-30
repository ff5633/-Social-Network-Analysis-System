#include"networkanalyzer.h"
#include"seqstack.h"
#include<iostream>
#include<cstdio>

//社交网络最短路径分析
void NetworkAnalyzer::shortestPath(const std::string& startid, const std::string& endid)
{
	matches.clear();
	groups.clear();
	int index1 = m_network.findIndex(startid);
	int index2 = m_network.findIndex(endid);
	if (index1 == -1 || index2 == -1)
	{
		return;
	}
	if (startid == endid)
	{
		matches.push_back(index1);
		output << "最短距离为: 0 " << std::endl;
		return;
	}
	int usernum = m_network.getUsernum();
	int* distance = new int[usernum];
	int* previous = new int[usernum];
	for (int i = 0; i < usernum; ++i)
	{
		distance[i] = -1;
		previous[i] = -1;
	}
	CycleQueue cq(usernum);
	distance[index1] = 0;
	cq.enqueue(index1);
	while (!cq.isempty()&&distance[index2]==-1)
	{
		int temindex;
		cq.dequeue(temindex);
		FriendNode* cur = m_network.m_friends[temindex]->m_head->next;
		while (cur)
		{
			const std::string& friendid = cur->friendid;
			int curindex = m_network.findIndex(friendid);
			if (curindex != -1 && distance[curindex] == -1)
			{
				distance[curindex] =  distance[temindex]+1;
				previous[curindex] = temindex;
				cq.enqueue(curindex);
			}
			cur = cur->next;
		}
	}
	if (distance[index2] == -1)
	{
		output << "这两个用户之间不存在好友关系路径" << std::endl;
		delete[]distance;
		delete[]previous;
		return;
	}
	Stack s(distance[index2]+1);
	int nowindex = index2;
	while (nowindex !=-1)
	{
		s.push(nowindex);
		nowindex = previous[nowindex];
	}
	output << "最短路径:";
	while (!s.isempty())
	{
		int val;
		s.pop(val);
		matches.push_back(val);
		output << m_network.m_users.getUser(val)->getid();
		if (!s.isempty())
		{
			output << "->" ;
		}
	}
	output << std::endl;
	output << "最短距离:" << distance[index2] << std::endl;
	output << "中间联系人数量:" << distance[index2] - 1 << std::endl;
	delete[]distance;
	delete[]previous;
}

//社交网络连通分量分析辅助函数
void NetworkAnalyzer::componentDFS(int index, int* visited, int& count)
{
	visited[index] = 1;
	++count;
	groups[index] = currentGroup;
	output << m_network.m_users.getUser(index)->getid() << " ";
	FriendNode* cur = m_network.m_friends[index]->m_head->next;
	while (cur)
	{
		const std::string& friendid = cur->friendid;
		int friendindex = m_network.findIndex(friendid);
		if (friendindex!=-1 && !visited[friendindex])
		{
			componentDFS(friendindex, visited, count);
		}
		cur = cur->next;
	}
}
//社交网络连通分量分析函数
void NetworkAnalyzer::connectedComponents()
{
	matches.clear();
	groups.resize(m_network.getUsernum());
	int* visited = new int[m_network.getUsernum()]();
	int componentcount = 0;
	int maxcount = 0;
	for (int i = 0; i < m_network.getUsernum(); ++i)
	{
		if (!visited[i])
		{
			int count = 0;
			output << "第" << ++componentcount << "个连通分量:" << std::endl;
			currentGroup = componentcount - 1;
			componentDFS(i, visited, count);
			output << "\n用户数量:" << count << std::endl;
			output << std::endl;
			if (count > maxcount)
			{
				maxcount = count;
			}
		}
	}
	output << "连通分量总数:" << componentcount << std::endl;
	output << "最大连通分量人数:" << maxcount << std::endl;
	delete[]visited;
}

//分析两个用户之间的共同好友
void NetworkAnalyzer::commonFriends(const std::string& id1, const std::string& id2)
{
	matches.clear();
	groups.clear();
	if (id1 == id2)
	{
		return;
	}
	int index1 = m_network.findIndex(id1);
	int index2 = m_network.findIndex(id2);
	if (index1 == -1 || index2 == -1)
	{
		return;
	}
	FriendNode* fri1 = m_network.m_friends[index1]->m_head->next;
	
	int count = 0;
	while (fri1)
	{
		FriendNode* fri2 = m_network.m_friends[index2]->m_head->next;
		while (fri2)
		{
			if (fri1->friendid == fri2->friendid)
			{
				int temindex = m_network.findIndex(fri1->friendid);
				if (temindex != -1)
				{
					matches.push_back(temindex);
					output << "用户ID:" << fri1->friendid << "    " << "用户名:" << m_network.m_users.getUser(temindex)->getname() << std::endl;
					++count;
				}
				break;
			}
			fri2 = fri2->next;
		}
		fri1 = fri1->next;
	}
	output << "共同好友数量:" << count << std::endl;
}
//快速排序的划分函数
int NetworkAnalyzer::partition(RecommendNode* arr, int low, int high)
{
	RecommendNode temp = arr[low];
	while (low < high)
	{
		while (low < high && arr[high].score <= temp.score)
		{
			--high;
		}
		arr[low] = arr[high];
		while (low < high && arr[low].score >= temp.score)
		{
			++low;
		}
		arr[high] = arr[low];
	}
	arr[low] = temp;
	return low;
}
//快速排序函数
void NetworkAnalyzer::quickSort(RecommendNode* arr, int low, int high)
{
	if (low >= high)
	{
		return;
	}
	int newindex = partition(arr, low, high);
	quickSort(arr, low, newindex - 1);
	quickSort(arr, newindex + 1, high);
	
}
//初始化边数组
void NetworkAnalyzer::initEdges(EdgeBetweenNum* edges)
{
	int count = 0;
	int usernum = m_network.getUsernum();
	for (int i = 0; i <usernum; ++i)
	{
		FriendNode* fri = m_network.m_friends[i]->m_head->next;
		while (fri)
		{
			int friendindex = m_network.findIndex(fri->friendid);
			if (friendindex != -1 && i < friendindex)
			{
				edges[count].m_start = i;
				edges[count].m_end = friendindex;
				edges[count].m_value = 0.0;
				++count;
			}
			fri = fri->next;
		}
	}
}
//查找边数组中的边索引
int NetworkAnalyzer::findEdgeIndex(const EdgeBetweenNum* edges,int edgeCount, int start, int end) const
{
	if (start > end)
	{
		int temp = start;
		start = end;
		end = temp;
	}
	for (int i = 0; i < edgeCount; ++i)
	{
		if (edges[i].m_start == start && edges[i].m_end == end)
		{
			return i;
		}
	}
	return -1;
}

// 单源边介数贡献计算
void NetworkAnalyzer::singleSourceBetweenNums(int start, EdgeBetweenNum* edges, int edgeCount)
{
	int usernum = m_network.getUsernum();

	// 检查起点是否合法
	if (start < 0 || start >= usernum)
	{
		return;
	}

	// 第一阶段：创建辅助数组
	int* distance = new int[usernum];
	double* sigma = new double[usernum]();
	double* delta = new double[usernum]();
	PreviousNode** previous = new PreviousNode * [usernum]();

	// 初始化最短距离数组
	for (int i = 0; i < usernum; ++i)
	{
		distance[i] = -1;
	}

	// 创建循环队列和顺序栈
	CycleQueue cq(usernum);
	Stack s(usernum);

	// 初始化起点
	distance[start] = 0;
	sigma[start] = 1.0;
	cq.enqueue(start);

	// 第二阶段：BFS遍历
	while (!cq.isempty())
	{
		int v;
		cq.dequeue(v);

		// 将出队顶点压入栈中
		s.push(v);

		FriendNode* cur = m_network.m_friends[v]->m_head->next;

		while (cur)
		{
			int w = m_network.findIndex(cur->friendid);

			if (w != -1)
			{
				// 第一次访问顶点w
				if (distance[w] == -1)
				{
					distance[w] = distance[v] + 1;
					cq.enqueue(w);
				}

				// 找到一条通往w的最短路径
				if (distance[w] == distance[v] + 1)
				{
					// 累加最短路径数量
					sigma[w] += sigma[v];

					// 使用头插法记录前驱顶点
					PreviousNode* temp = new PreviousNode(v, previous[w]);

					previous[w] = temp;
				}
			}

			cur = cur->next;
		}
	}

	// 第三阶段：逆序累积边介数
	while (!s.isempty())
	{
		int w;
		s.pop(w);

		PreviousNode* cur = previous[w];

		while (cur)
		{
			int v = cur->m_index;

			// 计算当前边的贡献值
			double contribution = (sigma[v] / sigma[w]) * (1.0 + delta[w]);

			// 累加前驱顶点的依赖值
			delta[v] += contribution;

			// 查找当前边在边介数数组中的下标
			int edgeindex = findEdgeIndex(edges, edgeCount, v, w);

			if (edgeindex != -1)
			{
				edges[edgeindex].m_value += contribution;
			}

			cur = cur->next;
		}
	}

	// 第四阶段：释放所有前驱链表
	for (int i = 0; i < usernum; ++i)
	{
		PreviousNode* cur = previous[i];

		while (cur)
		{
			PreviousNode* temp = cur;
			cur = cur->next;
			delete temp;
		}
	}

	// 释放动态数组
	delete[] previous;
	delete[] distance;
	delete[] sigma;
	delete[] delta;
}

// 边介数计算函数
void NetworkAnalyzer::calculateEdgeBetNums(EdgeBetweenNum* edges, int edgecount)
{
	int usernum = m_network.getUsernum();
	for (int i = 0; i < edgecount; ++i)
	{
		edges[i].m_value = 0.0;
	}
	for (int j = 0; j < usernum; ++j)
	{
		singleSourceBetweenNums(j, edges, edgecount);
	}
	for (int i = 0; i < edgecount; ++i)
	{
		edges[i].m_value /=2.0;
	}
}

//查找边介数最大的边的索引
int NetworkAnalyzer::findMaxEdgeIndex(const EdgeBetweenNum* edges, int edgecount) const
{
	if (edges == NULL || edgecount <= 0)
	{
		return -1;
	}
	int maxindex = 0;
	for (int i = 1; i < edgecount; ++i)
	{
		if (edges[i].m_value > edges[maxindex].m_value)
		{
			maxindex = i;
		}
	}
	return maxindex;
}

//社区划分DFS辅助函数1
void NetworkAnalyzer::communityDFS(int index, int* community, int communityId)
{
	community[index] = communityId;
	FriendNode* cur = m_network.m_friends[index]->m_head->next;
	while (cur)
	{
		int temindex = m_network.findIndex(cur->friendid);
		if (temindex != -1 && community[temindex] == -1)
		{
			communityDFS(temindex, community, communityId);
		}
		cur = cur->next;
	}
}

//社区划分DFS辅助函数2
int NetworkAnalyzer::divideCommunity(int* community)
{
	int usernum = m_network.getUsernum();
	int communitycount = 0;
	for (int i = 0; i < usernum; ++i)
	{
		community[i] = -1;
	}
	for (int j = 0; j< usernum; ++j)
	{
		if (community[j] == -1)
		{
			communityDFS(j, community, communitycount);
			++communitycount;
		}
	}
	return communitycount;
}
//GN算法实现
void NetworkAnalyzer::girvanNewman(int targetCount)
{
	matches.clear();
	groups.clear();
	int usernum = m_network.getUsernum();
	if (usernum <= 0)
	{
		return;
	}
	if (targetCount < 1 || targetCount > usernum)
	{
		return;
	}
	SocialNetwork tempm_network(m_network);
	NetworkAnalyzer tempAnalyzer(tempm_network, output);
	int* community = new int[usernum]();
	int begcount = tempAnalyzer.divideCommunity(community);
	if (begcount > targetCount)
	{
		output << "社区划分失败，目标社区数量小于当前连通分量数量"<< std::endl;
		delete[] community;
		return;
	}
	while (begcount < targetCount)
	{
		int curedgecount = tempAnalyzer.m_network.getEdgeCount();
		if (curedgecount == 0)
		{
			break;
		}
		EdgeBetweenNum* newedges = new EdgeBetweenNum[curedgecount];
		tempAnalyzer.initEdges(newedges);
		tempAnalyzer.calculateEdgeBetNums(newedges, curedgecount);
		int maxindex = tempAnalyzer.findMaxEdgeIndex(newedges, curedgecount);
		if (maxindex == -1)
		{
			delete[] newedges;
			break;
		}
		int startindex = newedges[maxindex].m_start;
		int endindex = newedges[maxindex].m_end;
		std::string starid = tempm_network.m_users.getUser(startindex)->getid();
		std::string endid = tempm_network.m_users.getUser(endindex)->getid();
		bool sentance = tempm_network.removeFriend(starid, endid);
		delete[] newedges;
		if (!sentance)
		{
			break;
		}
		begcount = tempAnalyzer.divideCommunity(community);
	}
	if (begcount == targetCount)
	{
		output << "\t\tGN社区发现分析结果\t\t" << std::endl;
		groups.assign(community, community + usernum);
		tempAnalyzer.showCommunityResult(community, begcount);
		showCommunityDensity(community, begcount);
	}
	else
	{
		output << "社区划分失败，未能达到目标社区数量"<<std::endl;
	}
	delete[] community;

}
//社区划分结果的展示与分析
void NetworkAnalyzer::showCommunityResult(const int* community,int communitycount)
{
	if (community == NULL || communitycount <= 0)
	{
		return;
	}
	int usernum = m_network.getUsernum();
	int maxcount = 0;
	int mincount = usernum;
	output << "用户总数: " << usernum << std::endl;
	output << "社区总数: " << communitycount << std::endl;
	for (int i = 0; i < communitycount; ++i)
	{
		int count = 0;
		output << "-----------社区" << i+1 << "----------------" << std::endl;
		output << "用户ID\t  " << " 用户名" << std::endl;
		for (int j = 0; j < usernum; ++j)
		{
			if (community[j] == i)
			{
				User* user = m_network.m_users.getUser(j);
				output << user->getid() << "\t  " << user->getname() << std::endl;
				++count;
			}
		}
		output << std::endl;
		output << "社区成员数量: " << count << std::endl;
		output << std::endl;
		if (count > maxcount)
		{
			maxcount = count;
		}
		if (count < mincount)
		{
			mincount = count;
		}
	}
	output << "------------统计信息---------------" << std::endl;
	output << "最大社区成员数量: " << maxcount << std::endl;
	output << "最小社区成员数量: " << mincount << std::endl;
	output << "平均社区成员数量: " << (double)usernum / communitycount << std::endl;
}
//社区密度的展示与分析
void NetworkAnalyzer::showCommunityDensity(const int* community, int communitycount)
{
	if (community == NULL)
	{
		return;
	}
	if (communitycount < 2)
	{
		output << "不存在社区连接" << std::endl;
		return;
	}
	int usernum = m_network.getUsernum();
	int* communitysize = new int[communitycount]();
	for (int i = 0; i < communitycount; ++i)
	{
		for (int j = 0; j < usernum; ++j)
		{
			if (community[j] == i)
			{
				communitysize[i]++;
			}
		}
	}
	for (int i = 0; i < communitycount; ++i)
	{
		for (int j = i + 1; j < communitycount; ++j)
		{
			int edgecount = 0;
			for (int k = 0; k < usernum; ++k)
			{
				if (community[k] == i)
				{
					FriendNode* cur = m_network.m_friends[k]->m_head->next;
					while (cur)
					{
						int friendindex = m_network.findIndex(cur->friendid);
						if (friendindex != -1 && community[friendindex] == j)
						{
							++edgecount;
						}
						cur = cur->next;
					}
				}
			}
			long long maxedge = 1LL * communitysize[i] * communitysize[j];
			output << "社区" << i + 1 << "--社区" << j + 1 << std::endl;
			output << "实际连接数量:" << edgecount << std::endl;
			output << "最大连接数量:" << maxedge << std::endl;
			char density[64];
			std::snprintf(density, sizeof(density), "社区连接密度: %.2f%%\n", 100.0 * edgecount / maxedge);
			output << density;
			output << std::endl;

		}
	}
	delete[] communitysize;
}

//共同好友推荐函数
void NetworkAnalyzer::recommendFriends(const std::string& id)
{
	matches.clear();
	groups.clear();
	int targetindex = m_network.findIndex(id);
	if (targetindex == -1)
	{
		return;
	}
	int usersnum = m_network.getUsernum();
	int* exclude = new int[usersnum]();
	int* score = new int[usersnum]();
	FriendNode* cur = m_network.m_friends[targetindex]->m_head;
	while (cur)
	{
		int temindex = m_network.findIndex(cur->friendid);
		if (temindex != -1)
		{
			exclude[temindex] = 1;
		}
		cur = cur->next;
	}
	cur = m_network.m_friends[targetindex]->m_head->next;
	while (cur)
	{
		int curindex = m_network.findIndex(cur->friendid);
		if (curindex != -1)
		{
			FriendNode* pfri = m_network.m_friends[curindex]->m_head->next;
			while (pfri)
			{
				int pfriindex = m_network.findIndex(pfri->friendid);
				if (pfriindex != -1 && !exclude[pfriindex])
				{
					score[pfriindex]++;
				}
				pfri = pfri->next;
			}
		}
		cur = cur->next;
	}
	RecommendNode* recommend = new RecommendNode[usersnum]();
	int count = 0;
	for (int i = 0; i < usersnum; ++i)
	{
		if (!exclude[i] && score[i] > 0)
		{
			recommend[count].userindex = i;
			recommend[count].score = score[i];
			++count;
		}
	}
	output << "当前用户:" << m_network.m_users.getUser(targetindex)->getname() << " 用户ID:" << id << std::endl;
	if (count != 0)
	{
		quickSort(recommend, 0, count - 1);
		output << "推荐可能认识的人如下:" << std::endl;
		output << std::endl;
		for (int i = 0; i < count; ++i)
		{
			matches.push_back(recommend[i].userindex);
			output << "推荐排名:" << i + 1 << std::endl;
			output << "用户ID:" << m_network.m_users.getUser(recommend[i].userindex)->getid() << std::endl;
			output << "用户名:" << m_network.m_users.getUser(recommend[i].userindex)->getname() << std::endl;
			output << "共同好友数量:" << recommend[i].score << std::endl;
			output << std::endl;
		}
		output << std::endl;
		output << "共推荐" << count << "名用户" << std::endl;
	}
	else
	{
		output << "没有可能认识的人" << std::endl;
		output << std::endl;
		output << "共推荐0名用户" << std::endl;
	}
	delete[] exclude;
	delete[] score;
	delete[] recommend;
}
