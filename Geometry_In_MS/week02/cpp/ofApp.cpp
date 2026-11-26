#include "ofApp.h"

// student.cpp 에 있는 함수
std::string angle_kind(float a);
std::vector<float> other_angles(float a);
bool is_parallel(float c1, float c2);

static const glm::vec2 O(0, 0);

void ofApp::setup() {
    ofSetWindowTitle("Geometry Week 2 - angles and parallel lines");
    ofSetFrameRate(60);
    ofEnableAntiAliasing();
    ofEnableSmoothing();
}

// ---------- 실습 1: 맞꼭지각 ----------
void ofApp::drawScene1() {
    glm::vec2 a = A.pos, b = B.pos;
    gk::text("drag A, B to turn the two lines      [Tab] next", 16, 60, gk::GRAY);
    if (a == O || b == O) {
        gk::text("A and B must not be on O", 16, 12, gk::RED);
        return;
    }
    gk::draw_line(O, a, gk::TEAL);
    gk::draw_line(O, b, gk::TEAL);
    // 네 각: 1 = AOB, 2 = B O A', 3 = A' O B', 4 = B' O A  (A', B'은 반대쪽 반직선 위의 점)
    glm::vec2 sides[4][2] = {{a, b}, {b, -a}, {-a, -b}, {-b, a}};
    float measured[4];
    for (int i = 0; i < 4; i++) {
        measured[i] = gk::angle_deg(sides[i][0], O, sides[i][1]);
        gk::draw_angle(sides[i][0], O, sides[i][1], ofToString(i + 1) + ": " + gk::fmt(measured[i]),
                       i % 2 == 0 ? gk::ORANGE : gk::BLUE, 1.8f);
    }
    gk::draw_point(O, "O", gk::INK);
    gk::draw_point(a, "A", gk::BLUE);
    gk::draw_point(b, "B", gk::BLUE);

    float a1 = measured[0];
    std::string kind = angle_kind(a1);
    gk::text("angle 1 = " + gk::fmt(a1) + "    angle_kind = " + kind + (kind == "right" ? "    OA and OB are perpendicular!" : ""), 16, 12);
    std::vector<float> others = other_angles(a1);
    bool ok = others.size() == 3;
    std::string got;
    for (int i = 0; i < (int)others.size(); i++) {
        if (i < 3 && std::abs(others[i] - measured[i + 1]) >= 0.15f) ok = false;
        got += (i ? ", " : "") + gk::fmt(others[i]);
    }
    gk::text("other_angles(" + gk::fmt(a1) + ") = " + got + (ok ? "    OK" : "    different!"), 16, 36, ok ? gk::GREEN : gk::RED);
}

// ---------- 실습 2: 평행선과 동위각, 엇각 ----------
void ofApp::drawScene2() {
    glm::vec2 l1 = lines[0].pos, l2 = lines[1].pos, m1 = lines[2].pos, m2 = lines[3].pos, n1 = lines[4].pos, n2 = lines[5].pos;
    gk::text("drag A to F      [Tab] next", 16, 84, gk::GRAY);
    if (l1 == l2 || m1 == m2 || n1 == n2) {
        gk::text("two points of a line must be different", 16, 12, gk::RED);
        return;
    }
    gk::draw_line(l1, l2, gk::TEAL);
    gk::draw_line(m1, m2, gk::TEAL);
    gk::draw_line(n1, n2, gk::GRAY);
    const char* names[] = {"l", "m", "n"};
    for (int i = 0; i < 3; i++) {
        glm::vec2 s = gk::to_screen(lines[i * 2 + 1].pos + glm::vec2(0.4f, -0.2f));
        gk::text(names[i], s.x, s.y, gk::INK);
    }

    auto p = gk::line_intersection(n1, n2, l1, l2), q = gk::line_intersection(n1, n2, m1, m2);
    if (!p || !q || *p == *q) {
        gk::text("line n must cross l and m at two different points", 16, 12, gk::RED);
    } else {
        glm::vec2 P = *p, Q = *q;
        glm::vec2 d = Q - P;           // n 위에서 P -> Q 방향
        glm::vec2 e = l2 - l1;         // l의 방향
        glm::vec2 f = m2 - m1;         // m의 방향 (l과 같은 쪽을 보게 맞춘다)
        if (glm::dot(e, f) < 0) f = -f;
        float a = gk::angle_deg(Q, P, P + e);           // 주황: P에서 n(Q 쪽)과 l이 만드는 각
        float b = gk::angle_deg(Q + d, Q, Q + f);       // 파랑: Q에서 같은 위치의 각 = 동위각
        float c = gk::angle_deg(P, Q, Q - f);           // 초록: Q에서 반대쪽 안쪽 각 = 엇각
        gk::draw_angle(Q, P, P + e, "a " + gk::fmt(a), gk::ORANGE);
        gk::draw_angle(Q + d, Q, Q + f, "b " + gk::fmt(b), gk::BLUE);
        gk::draw_angle(P, Q, Q - f, "c " + gk::fmt(c), gk::GREEN);
        gk::text("a = " + gk::fmt(a) + "    corresponding b = " + gk::fmt(b) + "    alternate c = " + gk::fmt(c), 16, 12);

        bool ans = is_parallel(a, b);
        bool real = e.x * f.y - e.y * f.x == 0;  // geokit이 좌표로 직접 확인한 평행 여부
        bool ok = ans == real;
        gk::text(std::string("is_parallel(a, b) = ") + (ans ? "true" : "false") + (ans ? "    l // m" : "    l and m meet") + (ok ? "    OK" : "    different!"),
                 16, 36, ok ? gk::GREEN : gk::RED);
    }
    for (auto& h : lines) gk::draw_point(h.pos, h.name, gk::BLUE);
}

void ofApp::draw() {
    ofBackground(gk::WHITE);
    gk::draw_grid();
    if (scene == 1) drawScene1();
    else drawScene2();
}

// ---------- 입력 ----------
std::vector<gk::Handle*> ofApp::handles() {
    if (scene == 1) return {&A, &B};
    std::vector<gk::Handle*> hs;
    for (auto& h : lines) hs.push_back(&h);
    return hs;
}

void ofApp::keyPressed(int key) {
    dragging = nullptr;
    if (key == OF_KEY_TAB) scene = 3 - scene;
}

void ofApp::mousePressed(int x, int y, int button) {
    if (button != OF_MOUSE_BUTTON_LEFT) return;
    for (auto h : handles())
        if (h->hit({(float)x, (float)y})) { dragging = h; return; }
}

void ofApp::mouseDragged(int x, int y, int button) {
    if (dragging) dragging->pos = gk::snap(x, y);  // 격자점에 맞춘다
}

void ofApp::mouseReleased(int x, int y, int button) { dragging = nullptr; }
