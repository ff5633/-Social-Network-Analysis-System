#pragma once
#include"socialnetwork.h"

class NetworkAnalyzer
{
private:
	SocialNetwork& m_network;
	void componentDFS(int index, int* visited, int& count);
	struct RecommendNode
	{
		int userindex;
		int score;
	};
	void quickSort(RecommendNode* arr, int low, int high);
	int partition(RecommendNode* arr, int low, int high);
	struct PreviousNode
	{
		int m_index;
		PreviousNode* next;
		PreviousNode(int index, PreviousNode* next = NULL) : m_index(index), next(next) {}
	};
	struct EdgeBetweenNum
	{
		int m_start;
		int m_end;
		double m_value;
		EdgeBetweenNum() : m_start(-1),m_end(-1),m_value(0.0){}
	};
	void initEdges(EdgeBetweenNum* edges);
	int findEdgeIndex(const EdgeBetweenNum* edges,int edgeCount, int start, int end) const;
	void singleSourceBetweenNums(int start,EdgeBetweenNum* edges,int edgeCount);
	void calculateEdgeBetNums(EdgeBetweenNum* edges, int edgecount);
	int findMaxEdgeIndex(const EdgeBetweenNum* edges, int edgecount) const;
	void communityDFS(int index, int* community, int communityId);
	int divideCommunity(int* community);
	void showCommunityResult(const int* community, int communitycount);
	void showCommunityDensity(const int* community, int communitycount);
public:
	NetworkAnalyzer(SocialNetwork& network): m_network(network){}
	void shortestPath(const std::string& startid, const std::string& endid);
	void connectedComponents();
	void commonFriends(const std::string& id1, const std::string& id2);
	void recommendFriends(const std::string& id);
	void girvanNewman(int targetCount);
};