QT += widgets
CONFIG += c++17
CONFIG -= console app_bundle
TEMPLATE = app
TARGET = SocialGraph
msvc:QMAKE_CXXFLAGS += /utf-8

INCLUDEPATH += core
SOURCES += main.cpp \
    core/cyclequeue.cpp \
    core/filemanager.cpp \
    core/networkanalyzer.cpp \
    core/seqstack.cpp \
    core/socialnetwork.cpp \
    core/tools.cpp \
    core/user.cpp \
    core/userlist.cpp

HEADERS += graph.h \
    core/friendreport.h \
    core/cyclequeue.h \
    core/filemanager.h \
    core/networkanalyzer.h \
    core/seqstack.h \
    core/socialnetwork.h \
    core/tools.h \
    core/user.h \
    core/userlist.h
