#pragma once


void runMenu(void);

// 以下函数由 main.cpp 实现，菜单只需传入普通字符串或整数。
int loadNetwork(void);
int saveNetwork(void);
int userCount(void);
int userExists(const char* id);
int addUser(const char* id, const char* name, const char* outline);
int removeUser(const char* id);
int modifyUserName(const char* id, const char* name);
int modifyUserOutline(const char* id, const char* outline);
void showUserInfo(const char* id);
void showAllUsers(void);
int addFriend(const char* first, const char* second);
int removeFriend(const char* first, const char* second);
void showFriends(const char* id);
int isFriend(const char* first, const char* second);
void shortestPath(const char* first, const char* second);
void commonFriends(const char* first, const char* second);
void recommendFriends(const char* id);
void connectedComponents(void);
void girvanNewman(int target);
void breadthFirst(const char* id);
void depthFirst(const char* id);

