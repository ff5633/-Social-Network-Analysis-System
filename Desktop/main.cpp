#include "graph.h"
#include "networkanalyzer.h"
#include "filemanager.h"
#include <QApplication>
#include <QDialogButtonBox>
#include <QComboBox>
#include <QCloseEvent>
#include <QDesktopServices>
#include <QDir>
#include <QFileDialog>
#include <QFormLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSettings>
#include <QSpinBox>
#include <QTableWidget>
#include <QUrl>
#include <sstream>

class Window : public QWidget {
    SocialNetwork net;
    Graph* graph = new Graph;
    QTabWidget* tabs = new QTabWidget;
    QTableWidget *people = new QTableWidget, *friends = new QTableWidget;
    QComboBox *first = new QComboBox, *second = new QComboBox, *mode = new QComboBox;
    QSpinBox* target = new QSpinBox;
    QPlainTextEdit* result = new QPlainTextEdit;
    QLabel *stats = new QLabel, *status = new QLabel;
    bool dirty = false, busy = false;
    const User* person(QComboBox* box) { return net.getUser(box->currentIndex()); }
    void warn(const QString& msg) { QMessageBox::warning(this, "社交网络分析", msg); }
    bool confirm(const QString& msg) {
        return QMessageBox::question(this,"请确认",msg,QMessageBox::Yes|QMessageBox::No,
                                     QMessageBox::No)==QMessageBox::Yes;
    }
    template<class F> QPushButton* button(QBoxLayout* box, QString title, F action, bool primary=false) {
        auto b = new QPushButton(title);
        if (primary) b->setObjectName("primary");
        b->setCursor(Qt::PointingHandCursor);
        connect(b,&QPushButton::clicked,this,action);
        box->addWidget(b);
        return b;
    }
    bool save() {
        bool exported = false;
        dirty = !saveData(&net,&exported);
        status->setText(dirty ? "未保存" : exported ? "已保存 · CSV 已更新" : "已保存 · CSV 未更新");
        if (dirty) warn("存档失败，修改仍在内存中。请检查文件权限和备份文件，再重试保存。");
        else if (!exported) warn("两个存档已保存。请关闭占用 friends_report.csv 的程序，再点保存更新表格。");
        return exported;
    }
    void closeEvent(QCloseEvent* e) override {
        if (dirty) {
            auto choice = QMessageBox::question(this,"未保存","退出前保存修改？",
                QMessageBox::Save|QMessageBox::Discard|QMessageBox::Cancel,QMessageBox::Save);
            if (choice==QMessageBox::Save) save();
            if (choice==QMessageBox::Cancel || (dirty && choice!=QMessageBox::Discard)) e->ignore();
        }
    }
    void reload() {
        if (dirty && !confirm("重新载入将丢弃未保存的修改，继续吗？")) return;
        int code = loadData(&net);
        if (code != 1) return warn(code ? "载入失败，已保留当前数据。请检查两份存档。" : "目录中没有存档，已保留当前数据。");
        dirty = false;
        status->setText("已载入");
        refresh();
    }
    void edit(int index) {
        auto u = net.getUser(index);
        QDialog dialog(this);
        dialog.setWindowTitle(u ? "编辑用户" : "添加用户");
        dialog.setMinimumWidth(400);
        QFormLayout form(&dialog);
        QLineEdit id, name, bio;
        if (u) {
            id.setText(QString::fromStdString(u->getid()));
            id.setReadOnly(true);
            name.setText(QString::fromStdString(u->getname()));
            bio.setText(QString::fromStdString(u->getoutline()));
        }
        form.addRow("用户 ID",&id);
        form.addRow("用户名",&name);
        form.addRow("个人简介",&bio);
        QDialogButtonBox actions(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);
        actions.button(QDialogButtonBox::Ok)->setText("确定");
        actions.button(QDialogButtonBox::Cancel)->setText("取消");
        form.addRow(&actions);
        connect(&actions,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
        connect(&actions,&QDialogButtonBox::accepted,&dialog,[&]{
            auto key=id.text().toStdString(), title=name.text().toStdString(), note=bio.text().toStdString();
            if (key.empty() || key.size()>255 || key.find_first_of(" \t|\r\n")!=std::string::npos)
                return warn("ID 必填，最多 255 字节，不能含空白或竖线。");
            if (title.empty() || title.size()>255 || name.text().front().isSpace() ||
                note.size()>1023 || (title+note).find_first_of("|\r\n")!=std::string::npos)
                return warn("用户名必填，不能以空白开头，最多 255 字节。简介最多 1023 字节。两项均不能含竖线或换行。");
            if (u) {
                net.modifyUserName(key,title);
                net.modifyUserOutline(key,note);
            } else if (!net.addUser(User(key,title,note,formatTime(std::time(nullptr)))))
                return warn("该 ID 已存在。");
            dialog.accept();
        });
        if (dialog.exec()==QDialog::Accepted) {
            refresh(); first->setCurrentIndex(net.findIndex(id.text().toStdString())); save();
        }
    }
    void removePerson() {
        auto u = person(first);
        if (!u) return warn("请先选择用户。");
        if (confirm("删除选中的用户及其全部好友关系？")) {
            auto id=u->getid();
            if (!net.removeUser(id)) return warn("删除失败。");
            refresh(); save();
        }
    }
    void friendship(bool add) {
        auto a=person(first), b=person(second);
        if (!a || !b || a==b) return warn("请选择两个不同的用户。");
        if (!add && !confirm("解除这两位用户的好友关系？")) return;
        bool done = add ? net.addFriend(a->getid(),b->getid()) : net.removeFriend(a->getid(),b->getid());
        if (!done) return warn(add ? "两位用户已经是好友。" : "两位用户还不是好友。");
        refresh(); save();
    }
    void analyze() {
        int op = mode->currentIndex();
        auto a=person(first), b=person(second);
        if (!a) return warn("请先添加用户。");
        if (op<=2 && (!b || b==a)) return warn("请选择两个不同的用户。");
        std::ostringstream text;
        NetworkAnalyzer analyzer(net,text);
        auto id=a->getid();
        switch (op) {
        case 0: analyzer.shortestPath(id,b->getid()); break;
        case 1: analyzer.commonFriends(id,b->getid()); break;
        case 2: text << (net.isFriend(id,b->getid()) ? "两位用户已是好友" : "两位用户还不是好友"); break;
        case 3: analyzer.recommendFriends(id); break;
        case 4: analyzer.connectedComponents(); break;
        case 5: analyzer.girvanNewman(target->value()); break;
        case 6: net.BFS(id,text); break;
        case 7: net.DFS(id,text); break;
        case 8:
            for (int k=0; k<net.getFriendCount(first->currentIndex()); ++k) {
                std::string other;
                std::time_t since;
                if (net.getFriendAt(first->currentIndex(),k,other,since)) {
                    int j=net.findIndex(other);
                    analyzer.matches.push_back(j);
                    text << net.getUser(j)->getname() << "  ·  " << other << "\n" << formatTime(since) << "\n\n";
                }
            }
            if (analyzer.matches.empty()) text << "该用户暂无好友";
            break;
        }
        graph->highlight(analyzer.matches,analyzer.groups,op==0);
        result->setPlainText(QString::fromStdString(text.str()).replace("\t","  ").trimmed());
    }
    void resetAnalysis() {
        if (busy) return;
        graph->first = first->currentIndex();
        graph->second = second->currentIndex();
        graph->highlight();
        result->clear();
    }
    static void filter(QTableWidget* table, const QString& key) {
        for (int i=0; i<table->rowCount(); ++i) {
            bool found=false;
            for (int j=0; j<table->columnCount(); ++j)
                if (table->item(i,j)->text().contains(key,Qt::CaseInsensitive)) found=true;
            table->setRowHidden(i,!found);
        }
    }
    QHBoxLayout* tablePage(QString title, QTableWidget* table, QStringList headers) {
        auto page=new QWidget;
        tabs->addTab(page,title);
        auto column=new QVBoxLayout(page);
        auto bar=new QHBoxLayout;
        column->addLayout(bar);
        auto search=new QLineEdit;
        search->setPlaceholderText("搜索 ID、姓名或其他字段");
        bar->addWidget(search);
        connect(search,&QLineEdit::textChanged,this,[table](QString key){ filter(table,key); });
        table->setColumnCount(headers.size());
        table->setHorizontalHeaderLabels(headers);
        table->setEditTriggers(QAbstractItemView::NoEditTriggers);
        table->setSelectionBehavior(QAbstractItemView::SelectRows);
        table->setSelectionMode(QAbstractItemView::SingleSelection);
        table->setShowGrid(false);
        table->setAlternatingRowColors(true);
        table->verticalHeader()->hide();
        table->horizontalHeader()->setStretchLastSection(true);
        column->addWidget(table);
        return bar;
    }
    static void row(QTableWidget* table, int i, const std::vector<std::string>& data) {
        for (int j=0; j<int(data.size()); ++j)
            table->setItem(i,j,new QTableWidgetItem(QString::fromStdString(data[j])));
    }
    void refresh() {
        busy=true;
        QString a=first->currentData().toString(), b=second->currentData().toString();
        first->clear(); second->clear();
        auto rows = friendRows(net);
        int n=net.getUsernum();
        stats->setText(QString("%1 位用户    /    %2 对好友").arg(n).arg(rows.size()));
        target->setRange(1,std::max(1,n));
        people->setRowCount(n);
        for (int i=0; i<n; ++i) {
            auto u=net.getUser(i);
            QString id=QString::fromStdString(u->getid());
            QString title=QString::fromStdString(u->getname())+"  ·  "+id;
            first->addItem(title,id); second->addItem(title,id);
            row(people,i,{u->getid(),u->getname(),std::to_string(net.getFriendCount(i)),u->getoutline(),u->getregtime()});
        }
        if (first->findData(a)>=0) first->setCurrentIndex(first->findData(a));
        second->setCurrentIndex(second->findData(b)>=0 ? second->findData(b) : n>1 ? 1 : 0);
        friends->setRowCount(int(rows.size()));
        for (int i=0; i<int(rows.size()); ++i) row(friends,i,reportFields(net,rows[i]));
        for (auto t : {friends,people}) {
            filter(t,t->parentWidget()->findChild<QLineEdit*>()->text());
            t->resizeColumnsToContents();
            for (int j=0;j<t->columnCount();++j)
                t->setColumnWidth(j,std::clamp(t->columnWidth(j)+15,92,320));
        }
        graph->populate(net,rows);
        busy=false;
        resetAnalysis();
    }
public:
    Window() {
        setObjectName("shell");
        setWindowTitle("社交网络分析系统");
        resize(1150,760);
        auto root=new QVBoxLayout(this);
        root->setContentsMargins(22,14,22,12);
        root->setSpacing(12);
        auto top=new QHBoxLayout;
        root->addLayout(top);
        auto name=new QLabel("社交网络分析");
        name->setObjectName("brand");
        top->addWidget(name);
        top->addSpacing(18);
        top->addWidget(stats);
        top->addStretch();
        button(top,"重新载入",[this]{ reload(); });
        button(top,"保存数据",[this]{ save(); },true);
        root->addWidget(tabs);
        auto page=new QWidget;
        tabs->addTab(page,"关系图谱");
        auto body=new QHBoxLayout(page);
        auto left=new QVBoxLayout;
        body->addLayout(left,1);
        left->addWidget(graph,1);
        auto footer=new QHBoxLayout;
        left->addLayout(footer);
        footer->addWidget(new QLabel("左键选 A，右键选 B   ·   滚轮缩放，拖动调整布局"));
        footer->addStretch();
        button(footer,"重置视图",[this]{ graph->populate(net,friendRows(net)); resetAnalysis(); });
        auto panel=new QWidget;
        panel->setFixedWidth(304);
        body->addWidget(panel);
        auto side=new QVBoxLayout(panel);
        side->setSpacing(9);
        auto actions=new QHBoxLayout;
        side->addLayout(actions);
        actions->addWidget(new QLabel("<b>用户与好友</b>"));
        actions->addStretch();
        button(actions,"添加用户",[this]{edit(-1);});
        for (auto box : {first,second}) {
            box->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
            auto line=new QHBoxLayout;
            line->addWidget(new QLabel(box==first?"A":"B"));
            line->addWidget(box,1);
            side->addLayout(line);
            connect(box,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this]{ resetAnalysis(); });
        }
        graph->selected=[this](int i, bool right){ (right?second:first)->setCurrentIndex(i); };
        auto pair=new QHBoxLayout;
        side->addLayout(pair);
        button(pair,"添加好友",[this]{friendship(true);});
        button(pair,"解除关系",[this]{friendship(false);});
        side->addSpacing(8);
        side->addWidget(new QLabel("<b>网络分析</b>"));
        mode->addItems({"最短路径   A → B","共同好友   A 与 B","是否为好友   A 与 B","好友推荐   A",
                        "连通分量","GN 社区划分与连接密度","广度优先遍历   A","深度优先遍历   A","好友列表   A"});
        side->addWidget(mode);
        target->setPrefix("目标社区数    ");
        target->hide();
        side->addWidget(target);
        connect(mode,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](int i){
            target->setVisible(i==5); resetAnalysis();
        });
        connect(target,QOverload<int>::of(&QSpinBox::valueChanged),this,[this]{resetAnalysis();});
        button(side,"运行分析",[this]{analyze();},true);
        result->setReadOnly(true);
        result->setPlaceholderText("结果将在这里显示。路径和匹配用户以橙色标出，分组时节点数字代表组号。");
        side->addWidget(result,1);
        auto bar=tablePage("用户管理",people,{"用户 ID","姓名","好友数","个人简介","注册时间"});
        button(bar,"添加用户",[this]{edit(-1);},true);
        button(bar,"编辑",[this]{
            if (people->currentRow()<0 || people->isRowHidden(people->currentRow())) return warn("请先选择一行。");
            edit(people->currentRow());
        });
        button(bar,"删除",[this]{
            int i=people->currentRow();
            if (i<0 || people->isRowHidden(i)) return warn("请先选择一行。");
            first->setCurrentIndex(i); removePerson();
        });
        connect(people,&QTableWidget::cellDoubleClicked,this,[this](int i,int){ edit(i); });
        QStringList columns;
        for (auto& field : reportHeaders()) columns << QString::fromStdString(field);
        auto reports=tablePage("好友明细",friends,columns);
        button(reports,"在图中查看",[this]{
            int i=friends->currentRow();
            if (i<0 || friends->isRowHidden(i)) return warn("请先选择一行。");
            first->setCurrentIndex(first->findData(friends->item(i,0)->text()));
            second->setCurrentIndex(second->findData(friends->item(i,2)->text()));
            tabs->setCurrentIndex(0); mode->setCurrentIndex(0); analyze(); graph->fit();
        });
        button(reports,"保存并打开 CSV",[this]{
            if (!save()) return;
            if (!QDesktopServices::openUrl(QUrl::fromLocalFile(QDir::current().absoluteFilePath("friends_report.csv"))))
                warn("表格已生成，请从数据目录打开 friends_report.csv。");
        },true);
        auto bottom=new QHBoxLayout;
        root->addLayout(bottom);
        auto directory=new QLabel;
        directory->setTextFormat(Qt::PlainText);
        directory->setText("数据目录   "+QDir::toNativeSeparators(QDir::currentPath()));
        directory->setSizePolicy(QSizePolicy::Ignored,QSizePolicy::Preferred);
        directory->setToolTip(directory->text());
        bottom->addWidget(directory,1);
        bottom->addWidget(status);
        button(bottom,"打开目录",[]{QDesktopServices::openUrl(QUrl::fromLocalFile(QDir::currentPath()));});
    }
    bool start() {
        int code=loadData(&net);
        if (code<0) {
            warn("无法载入 users.txt 和 friends.txt，请检查文件是否齐全、内容是否正确。已停止启动以保护原存档。");
            return false;
        }
        status->setText(code?"已载入":"尚无存档");
        refresh();
        target->setValue(2);
        return true;
    }
};

int main(int argc, char** argv) {
    QApplication app(argc,argv);
    QApplication::setStyle("Fusion");
    app.setStyleSheet(R"(
        QWidget {font-size:14px;color:#193451;}
        QWidget#shell, QDialog {background:#edf2f8;}
        QLabel#brand {font-size:23px; font-weight:bold; color:#133560;}
        QTabWidget::pane {background:white;border:1px solid #dbe4ef;}
        QTabBar::tab {background:#e3ebf6; padding:11px 27px; margin-right:4px;}
        QTabBar::tab:selected {background:white;color:#195db9;border-top:3px solid #2266cf;font-weight:bold;}
        QPushButton,QLineEdit,QComboBox,QSpinBox,QPlainTextEdit {
            background:white; border:1px solid #ccd9e8;border-radius:6px;padding:8px;
        }
        QComboBox,QSpinBox {padding-right:24px;}
        QPushButton:hover {background:#edf5ff;border-color:#5484c6;}
        QPushButton#primary {background:#215ec2;color:white;border-color:#215ec2;}
        QPushButton#primary:hover {background:#164fae;}
        QTableWidget {background:white;alternate-background-color:#f3f7fc;border:none;
            selection-background-color:#d7eaff;selection-color:#104b98;}
        QHeaderView::section {background:#e8eff8;border:none;padding:10px;font-weight:bold;}
        QPlainTextEdit {background:#f6f9fc;}
    )");
    QSettings settings("SocialGraph","Desktop");
    QString dir=app.arguments().value(1);
    if (dir.isEmpty()) dir=QFileDialog::getExistingDirectory(nullptr,
        "选择可视化版存档目录（新建网络请选择空目录）",settings.value("desktopFolder",QDir::currentPath()).toString());
    if (dir.isEmpty()) return 0;
    if (!QDir::setCurrent(dir)) {
        QMessageBox::critical(nullptr,"目录不可用","无法进入所选存档目录。");
        return 1;
    }
    Window window;
    if (!window.start()) return 1;
    settings.setValue("desktopFolder",QDir::currentPath());
    window.show();
    return app.exec();
}
