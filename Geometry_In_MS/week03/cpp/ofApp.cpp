#include "ofApp.h"

// student.cpp 에 있는 함수
bool can_make_triangle(int a, int b, int c);
bool close(float x, float y);
std::vector<std::string> congruence_conditions(gk::Tri t1, gk::Tri t2);

static const std::string STEPS[] = {
    "[Space] step 1: draw segment BC (length a)",
    "[Space] step 2: compass - circle with center B, radius c",
    "[Space] step 3: compass - circle with center C, radius b",
    "[Space] step 4: A = the point where the two circles meet",
    "done!   [R] start again",
};

void ofApp::setup() {
    ofSetWindowTitle("Geometry Week 3 - construction and congruence");
    ofSetFrameRate(60);
    ofEnableAntiAliasing();
    ofEnableSmoothing();
}

// ---------- 실습 1: 세 변으로 삼각형 작도하기 ----------
void ofApp::drawScene1() {
    int a = len[0], b = len[1], c = len[2];
    glm::vec2 B(-a / 2.0f, -2.5f), C(a / 2.0f, -2.5f);
    std::vector<glm::vec2> pts = gk::circle_intersection(B, c, C, b);
    if (step >= 2) gk::draw_circle(B, c, gk::ORANGE);
    if (step >= 3) gk::draw_circle(C, b, gk::BLUE);
    if (step >= 1) {
        gk::draw_segment(B, C, gk::TEAL, 4);
        gk::draw_point(B, "B", gk::INK);
        gk::draw_point(C, "C", gk::INK);
    }
    if (step >= 4) {
        if (pts.size() == 2) {
            glm::vec2 A = pts[0];
            gk::draw_segment(A, B, gk::TEAL, 4);
            gk::draw_segment(A, C, gk::TEAL, 4);
            gk::draw_point(A, "A", gk::INK);
        } else {
            std::string msg = pts.empty() ? "the circles do not meet" : "the circles only touch: A is on BC";
            gk::text(msg + " -> no triangle", 16, 108, gk::ORANGE);
        }
    }

    const char* names[] = {"a = BC = ", "b = CA = ", "c = AB = "};
    std::string sides;
    for (int i = 0; i < 3; i++) sides += "[" + ofToString(i + 1) + "] " + names[i] + ofToString(len[i]) + (sel == i ? " <   " : "     ");
    gk::text(sides + " [Up][Down] length", 16, 12);
    gk::text(STEPS[step], 16, 36, gk::GRAY);
    bool ans = can_make_triangle(a, b, c);
    bool real = pts.size() == 2;  // 두 원이 두 점에서 만나야 삼각형이 생긴다
    bool ok = ans == real;
    gk::text("can_make_triangle(" + ofToString(a) + ", " + ofToString(b) + ", " + ofToString(c) + ") = " + (ans ? "true" : "false") +
                 "    circles meet at 2 points: " + (real ? "true" : "false") + (ok ? "    OK" : "    different!"),
             16, 60, ok ? gk::GREEN : gk::RED);
    gk::text("[Tab] next", 16, 84, gk::GRAY);
}

// ---------- 실습 2: 합동 조건 찾기 ----------
// 삼각형의 세 변 [AB, BC, CA]와 세 각 [A, B, C]를 잰다
static gk::Tri measure(glm::vec2 p, glm::vec2 q, glm::vec2 r) {
    return {{gk::dist(p, q), gk::dist(q, r), gk::dist(r, p)},
            {gk::angle_deg(r, p, q), gk::angle_deg(p, q, r), gk::angle_deg(q, r, p)}};
}

// 한 삼각형의 세 변과 세 각을 한 줄로 쓴다. 다른 삼각형과 같으면(close) 초록색
void ofApp::infoLine(const std::string& n, const gk::Tri& m, const gk::Tri& other, float y) {
    for (int i = 0; i < 6; i++) {
        float val = i < 3 ? m.sides[i] : m.angles[i - 3], oth = i < 3 ? other.sides[i] : other.angles[i - 3];
        std::string label = i < 3 ? std::string() + n[i] + n[(i + 1) % 3] : std::string("angle ") + n[i - 3];
        std::string s = label + " = " + (i < 3 ? ofToString(val, 2) : gk::fmt(val));
        float x = i < 3 ? 16 + i * 120 : 376 + (i - 3) * 140;
        gk::text(s, x, y, close(val, oth) ? gk::GREEN : gk::GRAY);
    }
}

void ofApp::drawScene2() {
    for (int t = 0; t < 2; t++)
        for (int i = 0; i < 3; i++)
            gk::draw_segment(tri[t * 3 + i].pos, tri[t * 3 + (i + 1) % 3].pos, t == 0 ? gk::TEAL : gk::ORANGE, 3);
    for (auto& h : tri) gk::draw_point(h.pos, h.name, gk::BLUE);

    gk::Tri m1 = measure(tri[0].pos, tri[1].pos, tri[2].pos), m2 = measure(tri[3].pos, tri[4].pos, tri[5].pos);
    infoLine("ABC", m1, m2, 12);
    infoLine("DEF", m2, m1, 36);
    std::vector<std::string> ans = congruence_conditions(m1, m2);
    // geokit의 확인: 세 변이 모두 같으면(SSS) 합동
    bool real = true;
    for (int i = 0; i < 3; i++)
        if (std::abs(m1.sides[i] - m2.sides[i]) >= 1e-4f) real = false;
    bool ok = !ans.empty() == real;
    std::string got;
    for (int i = 0; i < (int)ans.size(); i++) got += (i ? ", " : "") + ans[i];
    gk::text("congruence_conditions = [" + got + "]    congruent: " + (real ? "true" : "false") + (ok ? "    OK" : "    different!"),
             16, 84, ok ? gk::GREEN : gk::RED);
    gk::text("green = same as the other triangle      drag the points      [Tab] next", 16, 108, gk::GRAY);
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
        if (key >= '1' && key <= '3') sel = key - '1';
        else if (key == OF_KEY_UP) len[sel] = std::min(9, len[sel] + 1);
        else if (key == OF_KEY_DOWN) len[sel] = std::max(1, len[sel] - 1);
        else if (key == ' ') step = std::min(4, step + 1);
        else if (key == 'r' || key == 'R') step = 0;
    }
}

void ofApp::mousePressed(int x, int y, int button) {
    if (button != OF_MOUSE_BUTTON_LEFT || scene != 2) return;
    for (auto& h : tri)
        if (h.hit({(float)x, (float)y})) { dragging = &h; return; }
}

void ofApp::mouseDragged(int x, int y, int button) {
    if (dragging) dragging->pos = gk::snap(x, y);  // 격자점에 맞춘다
}

void ofApp::mouseReleased(int x, int y, int button) { dragging = nullptr; }
