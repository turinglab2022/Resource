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

// 점과 이름표
inline void draw_point(glm::vec2 p, const std::string& name = "", ofColor color = INK, float r = 7) {
    glm::vec2 s = to_screen(p);
    ofSetColor(color);
    ofDrawCircle(s.x, s.y, r);
    if (!name.empty()) text(name, s.x + 10, s.y - 24, color);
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
