"""도형과 기하 2주차 실습: 각과 평행선

실행: python main.py   (학생은 student.py만 고칩니다)

조작
  [Tab]  실습 1 <-> 실습 2 바꾸기,  [Esc] 끝내기
  실습 1  맞꼭지각
    점 A, B를 끌면 원점 O를 지나는 두 직선이 돈다. 네 각 1, 2, 3, 4를 비교한다.
  실습 2  평행선과 동위각, 엇각
    점 A, B(직선 l), C, D(직선 m), E, F(직선 n)를 끈다.
    a(주황) = 직선 n과 l이 만드는 각, b(파랑) = a의 동위각, c(초록) = a의 엇각
"""
import pygame
import geokit as gk
from student import angle_kind, other_angles, is_parallel

O = (0, 0)
A = gk.Handle(5, 2, "A")
B = gk.Handle(-2, 4, "B")
LINES = [gk.Handle(-8, 1, "A"), gk.Handle(6, 3, "B"),    # 직선 l
         gk.Handle(-8, -4, "C"), gk.Handle(6, -2, "D"),  # 직선 m
         gk.Handle(-3, -7, "E"), gk.Handle(2, 7, "F")]   # 직선 n
state = {"scene": 1}


def todo(screen, func, y):
    gk.text(screen, f"TODO: write {func}() in student.py", (16, y), gk.RED)


def neg(p):
    return (-p[0], -p[1])


# ---------- 실습 1: 맞꼭지각 ----------
def draw_scene1(screen):
    a, b = A.pos, B.pos
    gk.text(screen, "drag A, B to turn the two lines      [Tab] next", (16, 64), gk.GRAY)
    if a == O or b == O:
        gk.text(screen, "A and B must not be on O", (16, 12), gk.RED)
        return
    gk.draw_line(screen, O, a, gk.TEAL)
    gk.draw_line(screen, O, b, gk.TEAL)
    # 네 각: 1 = AOB, 2 = B O A', 3 = A' O B', 4 = B' O A  (A', B'은 반대쪽 반직선 위의 점)
    sides = [(a, b), (b, neg(a)), (neg(a), neg(b)), (neg(b), a)]
    measured = [gk.angle_deg(p, O, q) for p, q in sides]
    for i, (p, q) in enumerate(sides):
        gk.draw_angle(screen, p, O, q, f"{i + 1}: {gk.fmt(measured[i])}", gk.ORANGE if i % 2 == 0 else gk.BLUE, r=1.8)
    gk.draw_point(screen, O, "O", gk.INK)
    gk.draw_point(screen, a, "A", gk.BLUE)
    gk.draw_point(screen, b, "B", gk.BLUE)

    a1 = measured[0]
    kind = angle_kind(a1)
    if kind is None:
        todo(screen, "angle_kind", 12)
    else:
        perp = "    OA and OB are perpendicular!" if kind == "right" else ""
        gk.text(screen, f"angle 1 = {gk.fmt(a1)}    angle_kind = {kind}{perp}", (16, 12))
    others = other_angles(a1)
    if others is None:
        todo(screen, "other_angles", 38)
    else:
        ok = all(abs(x - m) < 0.15 for x, m in zip(others, measured[1:]))
        got = ", ".join(gk.fmt(x) for x in others)
        gk.text(screen, f"other_angles({gk.fmt(a1)}) = {got}    {'OK' if ok else 'different!'}", (16, 38), gk.GREEN if ok else gk.RED)


# ---------- 실습 2: 평행선과 동위각, 엇각 ----------
def draw_scene2(screen):
    l1, l2, m1, m2, n1, n2 = [h.pos for h in LINES]
    gk.text(screen, "drag A to F      [Tab] next", (16, 90), gk.GRAY)
    if l1 == l2 or m1 == m2 or n1 == n2:
        gk.text(screen, "two points of a line must be different", (16, 12), gk.RED)
        return
    gk.draw_line(screen, l1, l2, gk.TEAL)
    gk.draw_line(screen, m1, m2, gk.TEAL)
    gk.draw_line(screen, n1, n2, gk.GRAY)
    for h, name in ((LINES[1], "l"), (LINES[3], "m"), (LINES[5], "n")):
        gk.text(screen, name, gk.to_screen((h.x + 0.4, h.y - 0.2)), gk.INK, 30)

    p = gk.line_intersection(n1, n2, l1, l2)
    q = gk.line_intersection(n1, n2, m1, m2)
    if p is None or q is None or p == q:
        gk.text(screen, "line n must cross l and m at two different points", (16, 12), gk.RED)
    else:
        d = (q[0] - p[0], q[1] - p[1])          # n 위에서 P -> Q 방향
        e = (l2[0] - l1[0], l2[1] - l1[1])      # l의 방향
        f = (m2[0] - m1[0], m2[1] - m1[1])      # m의 방향 (l과 같은 쪽을 보게 맞춘다)
        if e[0] * f[0] + e[1] * f[1] < 0:
            f = neg(f)
        pe, qd, qf, qmf = (p[0] + e[0], p[1] + e[1]), (q[0] + d[0], q[1] + d[1]), (q[0] + f[0], q[1] + f[1]), (q[0] - f[0], q[1] - f[1])
        a = gk.angle_deg(q, p, pe)       # 주황: P에서 n(Q 쪽)과 l이 만드는 각
        b = gk.angle_deg(qd, q, qf)      # 파랑: Q에서 같은 위치의 각 = 동위각
        c = gk.angle_deg(p, q, qmf)      # 초록: Q에서 반대쪽 안쪽 각 = 엇각
        gk.draw_angle(screen, q, p, pe, f"a {gk.fmt(a)}", gk.ORANGE)
        gk.draw_angle(screen, qd, q, qf, f"b {gk.fmt(b)}", gk.BLUE)
        gk.draw_angle(screen, p, q, qmf, f"c {gk.fmt(c)}", gk.GREEN)
        gk.text(screen, f"a = {gk.fmt(a)}    corresponding b = {gk.fmt(b)}    alternate c = {gk.fmt(c)}", (16, 12))

        ans = is_parallel(a, b)
        if ans is None:
            todo(screen, "is_parallel", 38)
        else:
            real = e[0] * f[1] - e[1] * f[0] == 0   # geokit이 좌표로 직접 확인한 평행 여부
            ok = ans == real
            gk.text(screen, f"is_parallel(a, b) = {ans}    {'l // m' if ans else 'l and m meet'}    {'OK' if ok else 'different!'}",
                    (16, 38), gk.GREEN if ok else gk.RED)
    for h in LINES:
        gk.draw_point(screen, h.pos, h.name, gk.BLUE)


# ---------- 입력 ----------
def on_key(key):
    if key == pygame.K_TAB:
        state["scene"] = 3 - state["scene"]


def draw(screen):
    draw_scene1(screen) if state["scene"] == 1 else draw_scene2(screen)


def handles():
    return [A, B] if state["scene"] == 1 else LINES


if __name__ == "__main__":
    gk.run("Geometry Week 2 - angles and parallel lines", draw, handles, on_key)
