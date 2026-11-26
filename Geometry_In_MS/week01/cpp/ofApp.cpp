#include "ofApp.h"

// student.cpp 에 있는 함수
glm::vec2 point_on_line(glm::vec2 p, glm::vec2 q, float t);
glm::vec2 midpoint(glm::vec2 p, glm::vec2 q);
int count_lines(int n);

// 모드별 이름과 t의 범위. 직선과 반직선은 "끝없이" 대신 충분히 큰 값을 쓴다.
static const std::string MODE_NAME[] = {"", "line", "ray", "segment"};
static const std::string RANGE_TEXT[] = {"", "t: any number", "t >= 0", "0 <= t <= 1"};
static const float T_MIN[] = {0, -100, 0, 0};
static const float T_MAX[] = {0, 100, 100, 1};

void ofApp::setup() {
    ofSetWindowTitle("Geometry Week 1 - points and lines");
    ofSetFrameRate(60);
    ofEnableAntiAliasing();
    ofEnableSmoothing();
}

std::string ofApp::coordText(const std::string& name, glm::vec2 p) const {
    if (mathCoord) return name + "(" + gk::fmt(p.x) + ", " + gk::fmt(p.y) + ")";
    glm::vec2 s = gk::to_screen(p);
    return name + "[" + gk::fmt(s.x) + ", " + gk::fmt(s.y) + "]";
}

// ---------- 실습 1: 직선, 반직선, 선분 ----------
void ofApp::drawScene1() {
    glm::vec2 p = P.pos, q = Q.pos;
    glm::vec2 a = point_on_line(p, q, T_MIN[mode]);
    glm::vec2 b = point_on_line(p, q, T_MAX[mode]);
    gk::draw_segment(a, b, gk::TEAL, 4);
    gk::draw_point(point_on_line(p, q, t), "R", gk::ORANGE);
    glm::vec2 m = midpoint(p, q);
    gk::draw_point(m, coordText("M", m), gk::GREEN, 6);
    gk::draw_point(p, coordText("P", p), gk::BLUE);
    gk::draw_point(q, coordText("Q", q), gk::BLUE);

    std::string on = "line";
    if (t >= 0) on += ", ray";
    if (t >= 0 && t <= 1) on += ", segment";
    gk::text("[1] line  [2] ray  [3] segment    now: " + MODE_NAME[mode] + "  (" + RANGE_TEXT[mode] + ")", 16, 12);
    gk::text("[<-][->] t = " + gk::fmt(t) + "    R is on the " + on + " PQ", 16, 36, gk::ORANGE);
    gk::text("length PQ = " + ofToString(gk::dist(p, q), 2), 16, 60);
    gk::text(std::string("[C] coordinates: ") + (mathCoord ? "math (y up)" : "screen (y down)") + "      [Tab] next", 16, 84, gk::GRAY);
}

// ---------- 실습 2: 점 n개로 만드는 직선 ----------
void ofApp::drawScene2() {
    std::vector<glm::vec2> pts;  // 같은 자리에 겹친 점은 하나로 센다
    for (auto& d : dots)
        if (std::find(pts.begin(), pts.end(), d.pos) == pts.end()) pts.push_back(d.pos);
    int n = (int)pts.size();

    std::vector<std::pair<glm::vec2, glm::vec2>> lines;  // 서로 다른 직선만 모은다
    bool three = false;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            bool same = false;
            for (auto& l : lines)
                if (gk::collinear(l.first, l.second, pts[i]) && gk::collinear(l.first, l.second, pts[j])) same = true;
            if (!same) lines.push_back({pts[i], pts[j]});
            for (int k = j + 1; k < n; k++)
                if (gk::collinear(pts[i], pts[j], pts[k])) three = true;
        }
    for (auto& l : lines) gk::draw_line(l.first, l.second, gk::TEAL);
    for (auto& d : dots) gk::draw_point(d.pos, d.name, gk::BLUE);

    int ans = count_lines(n);
    bool ok = ans == (int)lines.size();
    gk::text("points n = " + ofToString(n) + "      lines on screen = " + ofToString(lines.size()), 16, 12);
    gk::text("count_lines(" + ofToString(n) + ") = " + ofToString(ans) + (ok ? "   OK" : "   different!"), 16, 36, ok ? gk::GREEN : gk::RED);
    if (three) gk::text("3 or more points are on one line!", 16, 60, gk::ORANGE);
    gk::text("click: add point   [Backspace] undo   [R] reset   [Tab] next", 16, 84, gk::GRAY);
}

void ofApp::draw() {
    ofBackground(gk::WHITE);
    gk::draw_grid();
    if (scene == 1) drawScene1();
    else drawScene2();
}

// ---------- 입력 ----------
void ofApp::keyPressed(int key) {
    dragging = nullptr;
    if (key == OF_KEY_TAB) scene = 3 - scene;
    else if (scene == 1) {
        if (key >= '1' && key <= '3') mode = key - '0';
        else if (key == OF_KEY_LEFT) t = std::max(-3.0f, std::round((t - 0.1f) * 10) / 10);
        else if (key == OF_KEY_RIGHT) t = std::min(4.0f, std::round((t + 0.1f) * 10) / 10);
        else if (key == 'c' || key == 'C') mathCoord = !mathCoord;
    } else {
        if (key == OF_KEY_BACKSPACE && !dots.empty()) dots.pop_back();
        else if (key == 'r' || key == 'R') dots.clear();
    }
}

void ofApp::mousePressed(int x, int y, int button) {
    if (button != OF_MOUSE_BUTTON_LEFT) return;
    std::vector<gk::Handle*> hs;
    if (scene == 1) hs = {&P, &Q};
    else for (auto& d : dots) hs.push_back(&d);
    for (auto h : hs)
        if (h->hit({(float)x, (float)y})) { dragging = h; return; }
    if (scene == 2 && dots.size() < 12)
        dots.push_back({gk::snap(x, y), std::string(1, char('A' + dots.size()))});
}

void ofApp::mouseDragged(int x, int y, int button) {
    if (dragging) dragging->pos = gk::snap(x, y);  // 격자점에 맞춘다
}

void ofApp::mouseReleased(int x, int y, int button) { dragging = nullptr; }
