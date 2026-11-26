// 도형과 기하 2주차 실습: 각과 평행선 (학생은 student.cpp만 고칩니다)
//
// 조작
//   [Tab]  실습 1 <-> 실습 2 바꾸기,  [Esc] 끝내기
//   실습 1  맞꼭지각
//     점 A, B를 끌면 원점 O를 지나는 두 직선이 돈다. 네 각 1, 2, 3, 4를 비교한다.
//   실습 2  평행선과 동위각, 엇각
//     점 A, B(직선 l), C, D(직선 m), E, F(직선 n)를 끈다.
//     a(주황) = 직선 n과 l이 만드는 각, b(파랑) = a의 동위각, c(초록) = a의 엇각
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
    std::vector<gk::Handle*> handles();

    int scene = 1;
    gk::Handle A{{5, 2}, "A"}, B{{-2, 4}, "B"};
    std::vector<gk::Handle> lines{{{-8, 1}, "A"}, {{6, 3}, "B"},     // 직선 l
                                  {{-8, -4}, "C"}, {{6, -2}, "D"},   // 직선 m
                                  {{-3, -7}, "E"}, {{2, 7}, "F"}};   // 직선 n
    gk::Handle* dragging = nullptr;
};
