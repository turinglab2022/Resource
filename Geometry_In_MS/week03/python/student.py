"""3주차 학생 작성 파일: 이 파일의 함수 3개를 완성하세요.

삼각형 정보 t는 이렇게 생긴 딕셔너리입니다.
    t["sides"]  = [AB, BC, CA]       세 변의 길이
    t["angles"] = [각 A, 각 B, 각 C]  세 각의 크기(도)
두 삼각형은 A <-> D, B <-> E, C <-> F 순서로 대응합니다.
"""


def can_make_triangle(a, b, c):
    """세 길이 a, b, c로 삼각형을 만들 수 있으면 True

    규칙: (가장 긴 변의 길이) < (나머지 두 변의 길이의 합)
    예) can_make_triangle(3, 4, 5) -> True,  can_make_triangle(1, 2, 3) -> False
    """
    # TODO: 학생 작성
    pass


def close(x, y):
    """잰 값 x와 y가 같다고 볼 수 있으면 True. 차이가 0.05보다 작으면 같다고 본다.

    예) close(5.0, 5.01) -> True,  close(5.0, 5.2) -> False
    """
    # TODO: 학생 작성
    pass


def congruence_conditions(t1, t2):
    """두 삼각형에서 성립하는 합동 조건을 모두 목록으로 돌려준다. 없으면 빈 목록 []

    "SSS": AB, BC, CA가 각각 같다
    "SAS": AB, BC와 그 끼인각 B가 같다
    "ASA": BC와 그 양 끝 각 B, C가 같다
    예) 합동인 두 삼각형 -> ["SSS", "SAS", "ASA"]
    """
    # TODO: 학생 작성
    pass
