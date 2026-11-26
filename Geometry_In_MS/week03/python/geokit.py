"""튜링랩 도형과 기하 공통 라이브러리 (PyGame)

학생은 이 파일을 고치지 않습니다. 주차가 지나면서 기능이 늘어납니다.

좌표 약속
  - 수학 좌표: 원점이 화면 가운데, x는 오른쪽, y는 위쪽이 + 방향. 1칸 = 40픽셀
  - 화면 좌표: 원점이 화면 왼쪽 위, x는 오른쪽, y는 아래쪽이 + 방향 (PyGame이 쓰는 좌표)
  - 이 라이브러리의 그리기 함수는 모두 수학 좌표를 받습니다.
"""
import math
import pygame

W, H = 960, 640          # 창 크기(픽셀)
UNIT = 40                # 수학 좌표 1칸 = 40픽셀
ORIGIN = (W // 2, H // 2)  # 수학 좌표 원점의 화면 위치

WHITE = (255, 255, 255)
INK = (27, 42, 73)
GRID = (228, 232, 238)
AXIS = (150, 160, 175)
GRAY = (91, 103, 132)
TEAL = (14, 124, 134)
ORANGE = (194, 65, 12)
BLUE = (29, 78, 216)
GREEN = (21, 128, 61)
RED = (185, 28, 28)


# ---------- 좌표 변환 ----------
def to_screen(p):
    """수학 좌표 (x, y) -> 화면 좌표. y축 방향이 반대라서 y는 빼 준다."""
    return (ORIGIN[0] + p[0] * UNIT, ORIGIN[1] - p[1] * UNIT)


def to_math(s):
    """화면 좌표 -> 수학 좌표"""
    return ((s[0] - ORIGIN[0]) / UNIT, (ORIGIN[1] - s[1]) / UNIT)


# ---------- 계산 보조 ----------
def dist(p, q):
    """두 점 사이의 거리. 원리는 12주차(피타고라스 정리)에서 배운다."""
    return math.hypot(q[0] - p[0], q[1] - p[1])


def collinear(a, b, c):
    """세 점이 한 직선 위에 있으면 True. 원리는 뒤에서 배운다."""
    return (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0]) == 0


def angle_deg(a, o, b):
    """각 AOB의 크기(0 ~ 180도, 소수 첫째 자리까지). 원리는 13주차(삼각비)에서 배운다."""
    ax, ay, bx, by = a[0] - o[0], a[1] - o[1], b[0] - o[0], b[1] - o[1]
    na, nb = math.hypot(ax, ay), math.hypot(bx, by)
    if na == 0 or nb == 0:
        return 0.0
    c = max(-1.0, min(1.0, (ax * bx + ay * by) / (na * nb)))
    return round(math.degrees(math.acos(c)), 1)


def line_intersection(p1, p2, q1, q2):
    """직선 p1p2와 직선 q1q2의 교점. 평행하거나 겹치면 None"""
    d = (p2[0] - p1[0]) * (q2[1] - q1[1]) - (p2[1] - p1[1]) * (q2[0] - q1[0])
    if d == 0:
        return None
    t = ((q1[0] - p1[0]) * (q2[1] - q1[1]) - (q1[1] - p1[1]) * (q2[0] - q1[0])) / d
    return (p1[0] + t * (p2[0] - p1[0]), p1[1] + t * (p2[1] - p1[1]))


def circle_intersection(c1, r1, c2, r2):
    """중심 c1, 반지름 r1인 원과 중심 c2, 반지름 r2인 원의 교점 목록 (0개, 1개 또는 2개)
    교점이 2개이면 c1 -> c2 방향의 왼쪽 점이 먼저 온다."""
    dx, dy = c2[0] - c1[0], c2[1] - c1[1]
    d = math.hypot(dx, dy)
    if d == 0 or d > r1 + r2 + 1e-9 or d < abs(r1 - r2) - 1e-9:
        return []
    a = (r1 * r1 - r2 * r2 + d * d) / (2 * d)
    h2 = r1 * r1 - a * a
    mx, my = c1[0] + a * dx / d, c1[1] + a * dy / d
    if h2 <= 1e-9:  # 두 원이 한 점에서 맞닿는다
        return [(mx, my)]
    h = math.sqrt(h2)
    return [(mx - h * dy / d, my + h * dx / d), (mx + h * dy / d, my - h * dx / d)]


def fmt(v):
    """숫자를 짧게 표시: 3.0 -> '3', -0.5 -> '-0.5'"""
    return f"{round(v, 2):g}"


# ---------- 그리기 (모두 수학 좌표) ----------
_fonts = {}


def _font(size):
    if size not in _fonts:
        _fonts[size] = pygame.font.Font(None, size)
    return _fonts[size]


def text(screen, s, pos, color=INK, size=26):
    """화면 좌표 pos(왼쪽 위)에 글자를 쓴다. 안내 문구용."""
    screen.blit(_font(size).render(s, True, color, WHITE), pos)  # 흰 배경: 선 위에서도 읽히게


def draw_grid(screen):
    for i in range(-W // UNIT, W // UNIT + 1):
        x = ORIGIN[0] + i * UNIT
        pygame.draw.line(screen, GRID, (x, 0), (x, H))
    for i in range(-H // UNIT, H // UNIT + 1):
        y = ORIGIN[1] + i * UNIT
        pygame.draw.line(screen, GRID, (0, y), (W, y))
    pygame.draw.line(screen, AXIS, (0, ORIGIN[1]), (W, ORIGIN[1]), 2)
    pygame.draw.line(screen, AXIS, (ORIGIN[0], 0), (ORIGIN[0], H), 2)
    text(screen, "x", (W - 18, ORIGIN[1] + 4), AXIS)
    text(screen, "y", (ORIGIN[0] + 6, 4), AXIS)


def draw_segment(screen, a, b, color=INK, width=3):
    """점 a와 점 b를 잇는 선분"""
    pygame.draw.line(screen, color, to_screen(a), to_screen(b), width)


def draw_line(screen, a, b, color=INK, width=2):
    """점 a와 점 b를 지나는 직선(화면 끝까지)"""
    dx, dy = b[0] - a[0], b[1] - a[1]
    far = (a[0] - 100 * dx, a[1] - 100 * dy), (a[0] + 100 * dx, a[1] + 100 * dy)
    draw_segment(screen, far[0], far[1], color, width)


def draw_circle(screen, c, r, color=INK, width=2):
    """중심 c, 반지름 r(수학 좌표)인 원. 컴퍼스로 그린 원"""
    pygame.draw.circle(screen, color, to_screen(c), r * UNIT, width)


def draw_point(screen, p, name="", color=INK, r=7):
    """점과 이름표"""
    s = to_screen(p)
    pygame.draw.circle(screen, color, s, r)
    if name:
        text(screen, name, (s[0] + 10, s[1] - 26), color)


def draw_angle(screen, a, o, b, label="", color=ORANGE, r=1.2):
    """각 AOB를 꼭짓점 O 둘레의 호로 표시한다. r: 호의 반지름(수학 좌표)"""
    s = math.atan2(a[1] - o[1], a[0] - o[0])
    e = math.atan2(b[1] - o[1], b[0] - o[0])
    if (e - s) % (2 * math.pi) > math.pi:  # 항상 작은 쪽(180도 이하) 호를 그린다
        s, e = e, s
    e = s + (e - s) % (2 * math.pi)
    pts = [to_screen((o[0] + r * math.cos(s + (e - s) * k / 24), o[1] + r * math.sin(s + (e - s) * k / 24))) for k in range(25)]
    pygame.draw.lines(screen, color, False, pts, 3)
    if label:
        m = (s + e) / 2
        img = _font(24).render(label, True, color, WHITE)
        c = to_screen((o[0] + (r + 0.7) * math.cos(m), o[1] + (r + 0.7) * math.sin(m)))
        screen.blit(img, (c[0] - img.get_width() / 2, c[1] - img.get_height() / 2))


# ---------- 마우스로 끄는 점 ----------
class Handle:
    def __init__(self, x, y, name="", color=BLUE):
        self.x, self.y, self.name, self.color = x, y, name, color

    @property
    def pos(self):
        return (self.x, self.y)

    def hit(self, mouse):
        sx, sy = to_screen(self.pos)
        return (sx - mouse[0]) ** 2 + (sy - mouse[1]) ** 2 <= 14 ** 2


# ---------- 실행 ----------
def run(title, draw, handles=lambda: [], on_key=None, on_click=None):
    """창을 열고 반복한다.

    draw(screen)      : 매 프레임 호출. 격자는 미리 그려져 있다.
    handles()         : 지금 끌 수 있는 Handle 목록을 돌려주는 함수
    on_key(key)       : 키를 누르면 호출 (pygame.K_... 값)
    on_click(p)       : 점이 없는 곳을 클릭하면 호출. p는 정수로 맞춘 수학 좌표
    """
    pygame.init()
    screen = pygame.display.set_mode((W, H))
    pygame.display.set_caption(title)
    clock = pygame.time.Clock()
    dragging = None
    while True:
        for e in pygame.event.get():
            if e.type == pygame.QUIT or (e.type == pygame.KEYDOWN and e.key == pygame.K_ESCAPE):
                pygame.quit()
                return
            if e.type == pygame.MOUSEBUTTONDOWN and e.button == 1:
                dragging = next((h for h in handles() if h.hit(e.pos)), None)
                if dragging is None and on_click:
                    x, y = to_math(e.pos)
                    on_click((round(x), round(y)))
            elif e.type == pygame.MOUSEBUTTONUP and e.button == 1:
                dragging = None
            elif e.type == pygame.MOUSEMOTION and dragging:
                x, y = to_math(e.pos)
                dragging.x, dragging.y = round(x), round(y)  # 격자점에 맞춘다
            elif e.type == pygame.KEYDOWN and on_key:
                on_key(e.key)
                dragging = None
        screen.fill(WHITE)
        draw_grid(screen)
        draw(screen)
        pygame.display.flip()
        clock.tick(60)
