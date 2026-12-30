#pragma once
#include "friendreport.h"
#include <QWidget>
#include <QPainter>
#include <QMouseEvent>
#include <QToolTip>
#include <functional>
#include <cmath>
#include <algorithm>

// 坐标保存在图空间，平移和缩放只改变画布变换，不改变网络。
class Graph : public QWidget {
    std::vector<QPointF> pos;
    QStringList names, ids;
    std::vector<FriendRow> edges;
    std::vector<int> groups, hits;
    int dragging = -1;
    QPointF origin, last;
    double zoom = 1;
    bool path = false;
    double nodeScale() const { return std::clamp(zoom, pos.size() <= 15 ? .96 : .35, 1.4); }
    int hit(QPointF point) const {
        for (int i = int(pos.size()) - 1; i >= 0; --i)
            if (QLineF(point, origin + zoom * pos[i]).length() < 22 * nodeScale()) return i;
        return -1;
    }
    void mousePressEvent(QMouseEvent* event) override {
        last = event->pos();
        dragging = hit(last);
        if (dragging >= 0 && selected) selected(dragging, event->button() == Qt::RightButton);
    }
    void mouseMoveEvent(QMouseEvent* event) override {
        QPointF point = event->pos();
        if (!event->buttons()) {
            int i = hit(point);
            setToolTip(i < 0 ? QString() : (names[i] + " · ID " + ids[i]).toHtmlEscaped());
            return;
        }
        if (dragging >= 0) pos[dragging] += (point - last) / zoom;
        else origin += point - last;
        last = point;
        update();
    }
    void wheelEvent(QWheelEvent* e) override {
        QPointF at = e->position();
        double next = std::clamp(zoom * std::pow(1.15, e->angleDelta().y()/120.), .04, 5.);
        origin = at - (at - origin) * (next / zoom);
        zoom = next;
        update();
    }
    void resizeEvent(QResizeEvent*) override { fit(); }
    void paintEvent(QPaintEvent*) override {
        QPainter p(this);
        p.fillRect(rect(), QColor("#f7fafc"));
        p.setPen(QColor("#dce5ef"));
        for (int x=12; x<width(); x+=24)
            for (int y=12; y<height(); y+=24) p.drawPoint(x,y);
        if (pos.empty()) {
            p.setPen(QColor("#526781"));
            p.drawText(rect(), Qt::AlignCenter, "还没有用户\n点击「添加用户」创建第一个节点");
            return;
        }
        p.setRenderHint(QPainter::Antialiasing);
        p.translate(origin);
        p.scale(zoom, zoom);
        p.setPen(QPen(QColor("#b0c4d9"), 2));
        for (auto e : edges) p.drawLine(pos[e.a], pos[e.b]);
        if (path) {
            p.setPen(QPen(QColor("#ed6542"), 5));
            for (size_t i=1; i<hits.size(); ++i) p.drawLine(pos[hits[i-1]], pos[hits[i]]);
        }
        for (int i=0; i<int(pos.size()); ++i) {
            QColor color("#2365cc");
            bool marked = std::find(hits.begin(), hits.end(), i) != hits.end();
            if (!groups.empty()) color = QColor::fromHsv((199 + groups[i]*137)%360,190,182);
            else if (marked) color = QColor("#d84f2d");
            else if (!hits.empty()) color = QColor("#849ab1");
            else if (i == second) color = QColor("#087d75");
            p.save();
            p.translate(pos[i]);
            p.scale(nodeScale()/zoom,nodeScale()/zoom);
            p.setPen(QPen(i == first || i == second ? QColor("#183652") : QColor("white"), 3));
            p.setBrush(color);
            p.drawEllipse(QPointF(),21,21);
            auto font = p.font();
            font.setPixelSize(14);
            font.setBold(true);
            p.setFont(font);
            p.setPen(Qt::white);
            p.drawText(QRectF(-20,-20,40,40), Qt::AlignCenter,
                groups.empty() ? names[i].left(1) : QString::number(groups[i]+1));
            p.setPen(QColor("#163150"));
            p.drawText(QRectF(-65,24,130,21),Qt::AlignCenter,
                p.fontMetrics().elidedText(names[i], Qt::ElideRight, 126));
            font.setPixelSize(12);
            font.setBold(false);
            p.setFont(font);
            p.setPen(QColor("#516984"));
            p.drawText(QRectF(-65,44,130,18),Qt::AlignCenter,
                p.fontMetrics().elidedText(ids[i],Qt::ElideRight,120));
            p.restore();
        }
    }
public:
    int first = -1, second = -1;
    std::function<void(int,bool)> selected;
    Graph() { setMouseTracking(true); setMinimumSize(380,320); }
    void fit() {
        QRectF bounds;
        for (auto point : pos) bounds |= QRectF(point - QPointF(99,78), QSizeF(198,203));
        zoom = pos.empty() ? 1 : std::min({1.35,width()/bounds.width(),height()/bounds.height()});
        origin = QPointF(rect().center()) - bounds.center()*zoom;
        update();
    }
    void highlight(const std::vector<int>& matches = {}, const std::vector<int>& labels = {}, bool route = false) {
        hits = matches;
        groups = labels;
        path = route;
        update();
    }
    void populate(SocialNetwork& net, const std::vector<FriendRow>& rows) {
        ids.clear(); names.clear(); pos.clear(); edges = rows;
        highlight();
        const int n = net.getUsernum();
        for (int i=0; i<n; ++i) {
            auto u = net.getUser(i);
            names << QString::fromStdString(u->getname());
            ids << QString::fromStdString(u->getid());
            double angle = i*2.39996323;
            pos.push_back(86*std::sqrt(i)*QPointF(std::cos(angle),std::sin(angle)));
        }
        // 小图用斥力分散节点，连接的节点用引力靠拢。大图保留螺旋布局。
        for (int step=0; step<80 && n<=150; ++step) {
            std::vector<QPointF> force(n);
            for (int i=0; i<n; ++i) {
                force[i] -= pos[i]*.08;
                for (int j=0; j<i; ++j) {
                    auto d = pos[i]-pos[j];
                    auto f = d*(15000/std::max(1.,double(QPointF::dotProduct(d,d))));
                    force[i] += f; force[j] -= f;
                }
            }
            for (auto e : edges) {
                auto f = (pos[e.a]-pos[e.b])*.48;
                force[e.a] -= f; force[e.b] += f;
            }
            for (int i=0; i<n; ++i) {
                double len = QLineF(QPointF(),force[i]).length();
                pos[i] += force[i]*std::min(.3,(80-step)*.25/std::max(len,.01));
            }
        }
        // 让图的长轴沿窗口水平方向展开。
        double xy=0, diff=0;
        for (auto v : pos) {
            xy += 2*v.x()*v.y();
            diff += v.x()*v.x()-v.y()*v.y();
        }
        QTransform rotation;
        rotation.rotateRadians(-.5*std::atan2(xy,diff));
        for (auto& v : pos) {
            v = rotation.map(v);
            v.setY(v.y()*1.45);
        }
        fit();
    }
};
