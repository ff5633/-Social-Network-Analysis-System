#pragma once
#include "socialnetwork.h"
#include <cstdio>
#include <map>
#include <set>
#include <vector>

// 每对好友只产生一行；顺序表下标小的一方放在前面。
struct FriendRow {
    int a, b, common;
    std::time_t added;
};

inline std::vector<FriendRow> friendRows(SocialNetwork& net)
{
    const int n = net.getUsernum();
    std::map<std::string, int> index;
    std::vector<std::set<int>> neighbors(n);
    std::vector<FriendRow> rows;
    for (int i = 0; i < n; ++i)
        index[net.getUser(i)->getid()] = i;
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < net.getFriendCount(i); ++k) {
            std::string id;
            std::time_t added;
            if (!net.getFriendAt(i, k, id, added) || !index.count(id)) continue;
            int j = index.at(id);
            neighbors[i].insert(j);
            if (i < j) rows.push_back({i, j, 0, added});
        }
    }
    for (auto& row : rows)
        for (int k : neighbors[row.a])
            if (neighbors[row.b].count(k)) ++row.common;
    return rows;
}

inline std::vector<std::string> reportHeaders()
{
    return {"用户 ID", "用户名", "好友 ID", "好友姓名", "建立时间（本地）",
            "用户好友数", "对方好友数", "共同好友数", "时间戳"};
}

inline std::vector<std::string> reportFields(SocialNetwork& net, const FriendRow& row)
{
    const User *a = net.getUser(row.a), *b = net.getUser(row.b);
    return {a->getid(), a->getname(), b->getid(), b->getname(), formatTime(row.added),
            std::to_string(net.getFriendCount(row.a)), std::to_string(net.getFriendCount(row.b)),
            std::to_string(row.common), std::to_string(row.added)};
}

