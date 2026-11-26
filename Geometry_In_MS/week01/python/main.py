"""도형과 기하 1주차 실습: 좌표와 기본 도형

실행: python main.py   (학생은 student.py만 고칩니다)

조작
  [Tab]  실습 1 <-> 실습 2 바꾸기,  [Esc] 끝내기
  실습 1  직선, 반직선, 선분
    점 P, Q를 마우스로 끌기
    [1] 직선  [2] 반직선  [3] 선분
    [<-] [->]  t 바꾸기 (점 R이 움직인다)
    [C]  좌표 표시 바꾸기 (수학 좌표 <-> 화면 좌표)
  실습 2  점 n개로 만드는 직선
    빈 곳 클릭: 점 추가,  점 끌기: 옮기기
    [Backspace] 마지막 점 지우기,  [R] 모두 지우기
"""
from itertools import combinations
import pygame
import geokit as gk
from student import point_on_line, midpoint, count_lines

# 모드 번호: (이름, t의 최솟값, t의 최댓값). 직선과 반직선은 "끝없이" 대신 충분히 큰 값을 쓴다.
MODES = {
    1: ("line", -100, 100),
    2: ("ray", 0, 100),
    3: ("segment", 0, 1),
}
RANGE_TEXT = {1: "t: any number", 2: "t >= 0", 3: "0 <= t <= 1"}

P = gk.Handle(-4, -2, "P")
Q = gk.Handle(3, 1, "Q")
state = {"scene": 1, "mode": 1, "t": 1.5, "math_coord": True}
dots = []  # 실습 2의 점들


def coord_text(name, p):
    if state["math_coord"]:
        return f"{name}({gk.fmt(p[0])}, {gk.fmt(p[1])})"
    s = gk.to_screen(p)
    return f"{name}[{gk.fmt(s[0])}, {gk.fmt(s[1])}]"


def todo(screen, func, y):
    gk.text(screen, f"TODO: write {func}() in student.py", (16, y), gk.RED)


# ---------- 실습 1: 직선, 반직선, 선분 ----------
def draw_scene1(screen):
    p, q, t = P.pos, Q.pos, state["t"]
    name, t_min, t_max = MODES[state["mode"]]

    a = point_on_line(p, q, t_min)
    b = point_on_line(p, q, t_max)
    r = point_on_line(p, q, t)
    if a is None:
        todo(screen, "point_on_line", 112)
    else:
        gk.draw_segment(screen, a, b, gk.TEAL, 4)
        gk.draw_point(screen, r, "R", gk.ORANGE)

    m = midpoint(p, q)
    if m is None:
        todo(screen, "midpoint", 138)
    else:
        gk.draw_point(screen, m, coord_text("M", m), gk.GREEN, 6)

    gk.draw_point(screen, p, coord_text("P", p), gk.BLUE)
    gk.draw_point(screen, q, coord_text("Q", q), gk.BLUE)

    on = ["line"] + (["ray"] if t >= 0 else []) + (["segment"] if 0 <= t <= 1 else [])
    gk.text(screen, f"[1] line  [2] ray  [3] segment    now: {name}  ({RANGE_TEXT[state['mode']]})", (16, 12))
    gk.text(screen, f"[<-][->] t = {gk.fmt(t)}    R is on the {', '.join(on)} PQ", (16, 38), gk.ORANGE)
    gk.text(screen, f"length PQ = {gk.dist(p, q):.2f}", (16, 64))
    coord = "math (y up)" if state["math_coord"] else "screen (y down)"
    gk.text(screen, f"[C] coordinates: {coord}      [Tab] next", (16, 90), gk.GRAY)


# ---------- 실습 2: 점 n개로 만드는 직선 ----------
def draw_scene2(screen):
    pts = list(dict.fromkeys(d.pos for d in dots))  # 같은 자리에 겹친 점은 하나로 센다
    n = len(pts)
    lines = []  # 서로 다른 직선만 모은다
    for a, b in combinations(pts, 2):
        if not any(gk.collinear(c, d, a) and gk.collinear(c, d, b) for c, d in lines):
            lines.append((a, b))
    for a, b in lines:
        gk.draw_line(screen, a, b, gk.TEAL)
    for d in dots:
        gk.draw_point(screen, d.pos, d.name, gk.BLUE)

    gk.text(screen, f"points n = {n}      lines on screen = {len(lines)}", (16, 12))
    ans = count_lines(n)
    if ans is None:
        todo(screen, "count_lines", 38)
    else:
        ok = ans == len(lines)
        gk.text(screen, f"count_lines({n}) = {ans}   {'OK' if ok else 'different!'}", (16, 38), gk.GREEN if ok else gk.RED)
    if any(gk.collinear(a, b, c) for a, b, c in combinations(pts, 3)):
        gk.text(screen, "3 or more points are on one line!", (16, 64), gk.ORANGE)
    gk.text(screen, "click: add point   [Backspace] undo   [R] reset   [Tab] next", (16, 90), gk.GRAY)


# ---------- 입력 ----------
def on_key(key):
    if key == pygame.K_TAB:
        state["scene"] = 3 - state["scene"]
    elif state["scene"] == 1:
        if key in (pygame.K_1, pygame.K_2, pygame.K_3):
            state["mode"] = key - pygame.K_0
        elif key == pygame.K_LEFT:
            state["t"] = max(-3, round(state["t"] - 0.1, 1))
        elif key == pygame.K_RIGHT:
            state["t"] = min(4, round(state["t"] + 0.1, 1))
        elif key == pygame.K_c:
            state["math_coord"] = not state["math_coord"]
    else:
        if key == pygame.K_BACKSPACE and dots:
            dots.pop()
        elif key == pygame.K_r:
            dots.clear()


def on_click(p):
    if state["scene"] == 2 and len(dots) < 12:
        dots.append(gk.Handle(p[0], p[1], chr(ord("A") + len(dots))))


def draw(screen):
    draw_scene1(screen) if state["scene"] == 1 else draw_scene2(screen)


def handles():
    return [P, Q] if state["scene"] == 1 else dots


if __name__ == "__main__":
    gk.run("Geometry Week 1 - points and lines", draw, handles, on_key, on_click)
