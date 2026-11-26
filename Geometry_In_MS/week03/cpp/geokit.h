// 튜링랩 도형과 기하 공통 라이브러리 (openFrameworks)
// 학생은 이 파일을 고치지 않습니다. 주차가 지나면서 기능이 늘어납니다.
//
// 좌표 약속
//   - 수학 좌표: 원점이 화면 가운데, x는 오른쪽, y는 위쪽이 + 방향. 1칸 = 40픽셀
//   - 화면 좌표: 원점이 화면 왼쪽 위, x는 오른쪽, y는 아래쪽이 + 방향 (openFrameworks가 쓰는 좌표)
//   - 이 라이브러리의 그리기 함수는 모두 수학 좌표를 받습니다.
#pragma once
#include "ofMain.h"
#include <cmath>
#include <optional>

namespace gk {

const int W = 960, H = 640;   // 창 크기(픽셀)
const float UNIT = 40;        // 수학 좌표 1칸 = 40픽셀

inline const ofColor WHITE(255, 255, 255), INK(27, 42, 73), GRID(228, 232, 238), AXIS(150, 160, 175),
    GRAY(91, 103, 132), TEAL(14, 124, 134), ORANGE(194, 65, 12), BLUE(29, 78, 216), GREEN(21, 128, 61), RED(185, 28, 28);

// ---------- 좌표 변환 ----------
// 수학 좌표 -> 화면 좌표. y축 방향이 반대라서 y는 빼 준다.
inline glm::vec2 to_screen(glm::vec2 p) { return {W / 2 + p.x * UNIT, H / 2 - p.y * UNIT}; }
// 화면 좌표 -> 수학 좌표
inline glm::vec2 to_math(glm::vec2 s) { return {(s.x - W / 2) / UNIT, (H / 2 - s.y) / UNIT}; }

// ---------- 계산 보조 ----------
// 두 점 사이의 거리. 원리는 12주차(피타고라스 정리)에서 배운다.
inline float dist(glm::vec2 p, glm::vec2 q) { return glm::distance(p, q); }
// 세 점이 한 직선 위에 있으면 true. 원리는 뒤에서 배운다.
inline bool collinear(glm::vec2 a, glm::vec2 b, glm::vec2 c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x) == 0;
}
// 각 AOB의 크기(0 ~ 180도, 소수 첫째 자리까지). 원리는 13주차(삼각비)에서 배운다.
inline float angle_deg(glm::vec2 a, glm::vec2 o, glm::vec2 b) {
    glm::vec2 u = a - o, v = b - o;
    float nu = glm::length(u), nv = glm::length(v);
    if (nu == 0 || nv == 0) return 0;
    float c = std::max(-1.0f, std::min(1.0f, glm::dot(u, v) / (nu * nv)));
    return std::round(glm::degrees(std::acos(c)) * 10) / 10;
}
// 직선 p1p2와 직선 q1q2의 교점. 평행하거나 겹치면 값이 없다(std::nullopt).
inline std::optional<glm::vec2> line_intersection(glm::vec2 p1, glm::vec2 p2, glm::vec2 q1, glm::vec2 q2) {
    float d = (p2.x - p1.x) * (q2.y - q1.y) - (p2.y - p1.y) * (q2.x - q1.x);
    if (d == 0) return std::nullopt;
    float t = ((q1.x - p1.x) * (q2.y - q1.y) - (q1.y - p1.y) * (q2.x - q1.x)) / d;
    return p1 + t * (p2 - p1);
}
// 중심 c1, 반지름 r1인 원과 중심 c2, 반지름 r2인 원의 교점 목록 (0개, 1개 또는 2개)
// 교점이 2개이면 c1 -> c2 방향의 왼쪽 점이 먼저 온다.
inline std::vector<glm::vec2> circle_intersection(glm::vec2 c1, float r1, glm::vec2 c2, float r2) {
    glm::vec2 v = c2 - c1;
    float d = glm::length(v);
    if (d == 0 || d > r1 + r2 + 1e-5f || d < std::abs(r1 - r2) - 1e-5f) return {};
    float a = (r1 * r1 - r2 * r2 + d * d) / (2 * d);
    float h2 = r1 * r1 - a * a;
    glm::vec2 m = c1 + a * v / d;
    if (h2 <= 1e-5f) return {m};  // 두 원이 한 점에서 맞닿는다
    glm::vec2 n = std::sqrt(h2) * glm::vec2(-v.y, v.x) / d;
    return {m + n, m - n};
}

// 삼각형 정보: 세 변 [AB, BC, CA]와 세 각 [A, B, C]
struct Tri {
    float sides[3];
    float angles[3];
};

// 숫자를 짧게 표시: 3.0 -> "3", -0.5 -> "-0.5"
inline std::string fmt(float v) {
    std::string s = ofToString(std::round(v * 100) / 100);
    return s == "-0" ? "0" : s;
}

// ---------- 그리기 (모두 수학 좌표) ----------
// 화면 좌표 (x, y)에 글자를 쓴다. 안내 문구용. 흰 배경을 깔아 선 위에서도 읽히게 한다.
inline void text(const std::string& s, float x, float y, ofColor color = INK) {
    ofDrawBitmapStringHighlight(s, x, y + 13, WHITE, color);
}

inline void draw_grid() {
    ofSetLineWidth(1);
    ofSetColor(GRID);
    for (float x = W / 2; x >= 0; x -= UNIT) ofDrawLine(x, 0, x, H), ofDrawLine(W - x, 0, W - x, H);
    for (float y = H / 2; y >= 0; y -= UNIT) ofDrawLine(0, y, W, y), ofDrawLine(0, H - y, W, H - y);
    ofSetLineWidth(2);
    ofSetColor(AXIS);
    ofDrawLine(0, H / 2, W, H / 2);
    ofDrawLine(W / 2, 0, W / 2, H);
    text("x", W - 16, H / 2 + 4, AXIS);
    text("y", W / 2 + 6, 4, AXIS);
}

// 점 a와 점 b를 잇는 선분
inline void draw_segment(glm::vec2 a, glm::vec2 b, ofColor color = INK, float width = 3) {
    ofSetLineWidth(width);
    ofSetColor(color);
    glm::vec2 sa = to_screen(a), sb = to_screen(b);
    ofDrawLine(sa.x, sa.y, sb.x, sb.y);
}

// 점 a와 점 b를 지나는 직선(화면 끝까지)
inline void draw_line(glm::vec2 a, glm::vec2 b, ofColor color = INK, float width = 2) {
    draw_segment(a - 100.0f * (b - a), a + 100.0f * (b - a), color, width);
}

// 중심 c, 반지름 r(수학 좌표)인 원. 컴퍼스로 그린 원
inline void draw_circle(glm::vec2 c, float r, ofColor color = INK, float width = 2) {
    glm::vec2 s = to_screen(c);
    ofNoFill();
    ofSetLineWidth(width);
    ofSetColor(color);
    ofSetCircleResolution(120);
    ofDrawCircle(s.x, s.y, r * UNIT);
    ofFill();
}

// 점과 이름표
inline void draw_point(glm::vec2 p, const std::string& name = "", ofColor color = INK, float r = 7) {
    glm::vec2 s = to_screen(p);
    ofSetColor(color);
    ofDrawCircle(s.x, s.y, r);
    if (!name.empty()) text(name, s.x + 10, s.y - 24, color);
}

// 각 AOB를 꼭짓점 O 둘레의 호로 표시한다. r: 호의 반지름(수학 좌표)
inline void draw_angle(glm::vec2 a, glm::vec2 o, glm::vec2 b, const std::string& label = "", ofColor color = ORANGE, float r = 1.2f) {
    const float TAU = glm::two_pi<float>();
    float s = std::atan2(a.y - o.y, a.x - o.x), e = std::atan2(b.y - o.y, b.x - o.x);
    if (std::fmod(e - s + 2 * TAU, TAU) > glm::pi<float>()) std::swap(s, e);  // 항상 작은 쪽(180도 이하) 호를 그린다
    e = s + std::fmod(e - s + 2 * TAU, TAU);
    ofPolyline arc;
    for (int k = 0; k <= 24; k++) {
        float th = s + (e - s) * k / 24;
        glm::vec2 p = to_screen(o + r * glm::vec2(std::cos(th), std::sin(th)));
        arc.addVertex(p.x, p.y);
    }
    ofSetLineWidth(3);
    ofSetColor(color);
    arc.draw();
    if (!label.empty()) {
        float m = (s + e) / 2;
        glm::vec2 c = to_screen(o + (r + 0.7f) * glm::vec2(std::cos(m), std::sin(m)));
        text(label, c.x - label.size() * 4, c.y - 8, color);  // 비트맵 글자 폭 8픽셀
    }
}

// ---------- 마우스로 끄는 점 ----------
struct Handle {
    glm::vec2 pos;
    std::string name;
    ofColor color = BLUE;
    bool hit(glm::vec2 mouse) const { return glm::distance(to_screen(pos), mouse) <= 14; }
};

// 마우스 위치를 정수 격자점의 수학 좌표로 바꾼다
inline glm::vec2 snap(float mx, float my) {
    glm::vec2 m = to_math({mx, my});
    return {std::round(m.x), std::round(m.y)};
}

}  // namespace gk
