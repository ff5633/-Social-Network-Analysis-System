QT += widgets
CONFIG += c++17
CONFIG -= console app_bundle
TEMPLATE = app
TARGET = SocialGraph
msvc:QMAKE_CXXFLAGS += /utf-8
INCLUDEPATH += ../Project1
SOURCES += main.cpp ../Project1/cyclequeue.cpp ../Project1/filemanager.cpp \
    ../Project1/networkanalyzer.cpp ../Project1/seqstack.cpp ../Project1/socialnetwork.cpp \
    ../Project1/tools.cpp ../Project1/user.cpp ../Project1/userlist.cpp
HEADERS += graph.h ../Project1/friendreport.h
