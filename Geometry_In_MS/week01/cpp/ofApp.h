// 도형과 기하 1주차 실습: 좌표와 기본 도형 (학생은 student.cpp만 고칩니다)
//
// 조작
//   [Tab]  실습 1 <-> 실습 2 바꾸기,  [Esc] 끝내기
//   실습 1  직선, 반직선, 선분
//     점 P, Q를 마우스로 끌기
//     [1] 직선  [2] 반직선  [3] 선분
//     [<-] [->]  t 바꾸기 (점 R이 움직인다)
//     [C]  좌표 표시 바꾸기 (수학 좌표 <-> 화면 좌표)
//   실습 2  점 n개로 만드는 직선
//     빈 곳 클릭: 점 추가,  점 끌기: 옮기기
//     [Backspace] 마지막 점 지우기,  [R] 모두 지우기
#pragma once
#include "ofMain.h"
#include "geokit.h"

class ofApp : public ofBaseApp {
public:
    void setup() override;
    void draw() override;
    void keyPressed(int key) override;
    void mousePressed(int x, int y, int button) override;
    void mouseDragged(int x, int y, int button) override;
    void mouseReleased(int x, int y, int button) override;

private:
    void drawScene1();
    void drawScene2();
    std::string coordText(const std::string& name, glm::vec2 p) const;

    int scene = 1;
    int mode = 1;          // 1 직선, 2 반직선, 3 선분
    float t = 1.5f;
    bool mathCoord = true;
    gk::Handle P{{-4, -2}, "P"}, Q{{3, 1}, "Q"};
    std::vector<gk::Handle> dots;  // 실습 2의 점들
    gk::Handle* dragging = nullptr;
};
