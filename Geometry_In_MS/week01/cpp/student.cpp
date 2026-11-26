// 1주차 학생 작성 파일: 이 파일의 함수 3개를 완성하세요.
// 점은 glm::vec2 입니다. p.x가 x좌표, p.y가 y좌표입니다.
#include "ofMain.h"

// 점 P에서 점 Q 쪽으로 t배만큼 간 점 R을 돌려준다.
//   R = P + t * (Q - P)   (x좌표, y좌표를 따로 계산)
//   예) point_on_line({0, 0}, {4, 2}, 0.5) -> (2, 1)
//       point_on_line({0, 0}, {4, 2}, 2)   -> (8, 4)
glm::vec2 point_on_line(glm::vec2 p, glm::vec2 q, float t) {
    // TODO: 학생 작성
    return glm::vec2(0, 0);  // 임시 반환값: 지우고 직접 작성
}

// 선분 PQ의 중점을 돌려준다.
//   예) midpoint({-4, -2}, {3, 1}) -> (-0.5, -0.5)
glm::vec2 midpoint(glm::vec2 p, glm::vec2 q) {
    // TODO: 학생 작성
    return glm::vec2(0, 0);  // 임시 반환값: 지우고 직접 작성
}

// 어느 세 점도 한 직선 위에 있지 않은 점 n개로 만들 수 있는 직선의 개수
//   예) count_lines(3) -> 3,  count_lines(4) -> 6
int count_lines(int n) {
    // TODO: 학생 작성
    return 0;  // 임시 반환값: 지우고 직접 작성
}
