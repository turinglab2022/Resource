"""도형과 기하 3주차 실습: 작도와 합동

실행: python main.py   (학생은 student.py만 고칩니다)

조작
  [Tab]  실습 1 <-> 실습 2 바꾸기,  [Esc] 끝내기
  실습 1  세 변으로 삼각형 작도하기
    [1] [2] [3]  바꿀 변 고르기 (a = BC, b = CA, c = AB)
    [Up] [Down]  길이 바꾸기 (1 ~ 9)
    [Space]      작도 한 단계 진행,  [R] 처음부터
  실습 2  합동 조건 찾기
    삼각형 ABC와 DEF의 꼭짓점을 끈다. A <-> D, B <-> E, C <-> F로 대응한다.
"""
import pygame
import geokit as gk
from student import can_make_triangle, close, congruence_conditions

state = {"scene": 1, "a": 6, "b": 5, "c": 4, "sel": "a", "step": 4}
STEPS = [
    "[Space] step 1: draw segment BC (length a)",
    "[Space] step 2: compass - circle with center B, radius c",
    "[Space] step 3: compass - circle with center C, radius b",
    "[Space] step 4: A = the point where the two circles meet",
    "done!   [R] start again",
]
T1 = [gk.Handle(-6, 3, "A"), gk.Handle(-8, -3, "B"), gk.Handle(-2, -3, "C")]
T2 = [gk.Handle(2, -1, "D"), gk.Handle(8, -3, "E"), gk.Handle(8, 3, "F")]


def todo(screen, func, y):
    gk.text(screen, f"TODO: write {func}() in student.py", (16, y), gk.RED)


# ---------- 실습 1: 세 변으로 삼각형 작도하기 ----------
def draw_scene1(screen):
    a, b, c, step = state["a"], state["b"], state["c"], state["step"]
    B, C = (-a / 2, -2.5), (a / 2, -2.5)
    pts = gk.circle_intersection(B, c, C, b)
    if step >= 2:
        gk.draw_circle(screen, B, c, gk.ORANGE)
    if step >= 3:
        gk.draw_circle(screen, C, b, gk.BLUE)
    if step >= 1:
        gk.draw_segment(screen, B, C, gk.TEAL, 4)
        gk.draw_point(screen, B, "B", gk.INK)
        gk.draw_point(screen, C, "C", gk.INK)
    if step >= 4:
        if len(pts) == 2:
            A = pts[0]
            gk.draw_segment(screen, A, B, gk.TEAL, 4)
            gk.draw_segment(screen, A, C, gk.TEAL, 4)
            gk.draw_point(screen, A, "A", gk.INK)
        else:
            msg = "the circles only touch: A is on BC" if pts else "the circles do not meet"
            gk.text(screen, msg + " -> no triangle", (16, 116), gk.ORANGE)

    sides = "   ".join(f"[{i}] {k} = {name} = {state[k]}{' <' if state['sel'] == k else ''}"
                       for i, (k, name) in enumerate((("a", "BC"), ("b", "CA"), ("c", "AB")), 1))
    gk.text(screen, sides + "      [Up][Down] length", (16, 12))
    gk.text(screen, STEPS[step], (16, 38), gk.GRAY)
    ans = can_make_triangle(a, b, c)
    if ans is None:
        todo(screen, "can_make_triangle", 64)
    else:
        real = len(pts) == 2  # 두 원이 두 점에서 만나야 삼각형이 생긴다
        ok = ans == real
        gk.text(screen, f"can_make_triangle({a}, {b}, {c}) = {ans}    circles meet at 2 points: {real}    {'OK' if ok else 'different!'}",
                (16, 64), gk.GREEN if ok else gk.RED)
    gk.text(screen, "[Tab] next", (16, 90), gk.GRAY)


# ---------- 실습 2: 합동 조건 찾기 ----------
def measure(t):
    """삼각형의 세 변 [AB, BC, CA]와 세 각 [A, B, C]를 잰다"""
    p, q, r = [h.pos for h in t]
    return {"sides": [gk.dist(p, q), gk.dist(q, r), gk.dist(r, p)],
            "angles": [gk.angle_deg(r, p, q), gk.angle_deg(p, q, r), gk.angle_deg(q, r, p)]}


def info_line(screen, n, m, other, y):
    """한 삼각형의 세 변과 세 각을 한 줄로 쓴다. 다른 삼각형과 같으면(close) 초록색"""
    labels = [n[0] + n[1], n[1] + n[2], n[2] + n[0], "angle " + n[0], "angle " + n[1], "angle " + n[2]]
    values = m["sides"] + m["angles"]
    others = other["sides"] + other["angles"]
    for i, (label, val, oth) in enumerate(zip(labels, values, others)):
        same = close(val, oth)
        color = gk.INK if same is None else (gk.GREEN if same else gk.GRAY)
        x = 16 + i * 120 if i < 3 else 376 + (i - 3) * 140
        gk.text(screen, f"{label} = {val:.2f}" if i < 3 else f"{label} = {gk.fmt(val)}", (x, y), color)


def draw_scene2(screen):
    for t, col in ((T1, gk.TEAL), (T2, gk.ORANGE)):
        for i in range(3):
            gk.draw_segment(screen, t[i].pos, t[(i + 1) % 3].pos, col, 3)
    for h in T1 + T2:
        gk.draw_point(screen, h.pos, h.name, gk.BLUE)

    m1, m2 = measure(T1), measure(T2)
    info_line(screen, "ABC", m1, m2, 12)
    info_line(screen, "DEF", m2, m1, 38)
    if close(1, 1) is None:
        todo(screen, "close", 64)
    ans = congruence_conditions(m1, m2)
    if ans is None:
        todo(screen, "congruence_conditions", 90)
    else:
        # geokit의 확인: 세 변이 모두 같으면(SSS) 합동
        real = all(abs(x - y) < 1e-6 for x, y in zip(m1["sides"], m2["sides"]))
        ok = bool(ans) == real
        gk.text(screen, f"congruence_conditions = [{', '.join(ans)}]    congruent: {real}    {'OK' if ok else 'different!'}",
                (16, 90), gk.GREEN if ok else gk.RED)
    gk.text(screen, "green = same as the other triangle      drag the points      [Tab] next", (16, 116), gk.GRAY)


# ---------- 입력 ----------
def on_key(key):
    if key == pygame.K_TAB:
        state["scene"] = 3 - state["scene"]
    elif state["scene"] == 1:
        if key in (pygame.K_1, pygame.K_2, pygame.K_3):
            state["sel"] = "abc"[key - pygame.K_1]
        elif key == pygame.K_UP:
            state[state["sel"]] = min(9, state[state["sel"]] + 1)
        elif key == pygame.K_DOWN:
            state[state["sel"]] = max(1, state[state["sel"]] - 1)
        elif key == pygame.K_SPACE:
            state["step"] = min(4, state["step"] + 1)
        elif key == pygame.K_r:
            state["step"] = 0


def draw(screen):
    draw_scene1(screen) if state["scene"] == 1 else draw_scene2(screen)


def handles():
    return [] if state["scene"] == 1 else T1 + T2


if __name__ == "__main__":
    gk.run("Geometry Week 3 - construction and congruence", draw, handles, on_key)
