// 도형과 기하 3주차 실습: 작도와 합동 (학생은 student.cpp만 고칩니다)
//
// 조작
//   [Tab]  실습 1 <-> 실습 2 바꾸기,  [Esc] 끝내기
//   실습 1  세 변으로 삼각형 작도하기
//     [1] [2] [3]  바꿀 변 고르기 (a = BC, b = CA, c = AB)
//     [Up] [Down]  길이 바꾸기 (1 ~ 9)
//     [Space]      작도 한 단계 진행,  [R] 처음부터
//   실습 2  합동 조건 찾기
//     삼각형 ABC와 DEF의 꼭짓점을 끈다. A <-> D, B <-> E, C <-> F로 대응한다.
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
    void infoLine(const std::string& n, const gk::Tri& m, const gk::Tri& other, float y);

    int scene = 1;
    int len[3] = {6, 5, 4};  // a = BC, b = CA, c = AB
    int sel = 0;
    int step = 4;
    std::vector<gk::Handle> tri{{{-6, 3}, "A"}, {{-8, -3}, "B"}, {{-2, -3}, "C"},
                                {{2, -1}, "D"}, {{8, -3}, "E"}, {{8, 3}, "F"}};
    gk::Handle* dragging = nullptr;
};
