"""2주차 학생 작성 파일: 이 파일의 함수 3개를 완성하세요.

각의 크기는 도(degree) 단위의 숫자입니다. 예) 63.4
"""


def angle_kind(a):
    """각의 크기 a에 따라 각의 종류를 영어 문자열로 돌려준다.

    0 < a < 90 -> "acute"(예각),  a == 90 -> "right"(직각),
    90 < a < 180 -> "obtuse"(둔각),  a == 180 -> "straight"(평각)
    예) angle_kind(45) -> "acute",  angle_kind(90) -> "right"
    """
    # TODO: 학생 작성
    pass


def other_angles(a):
    """두 직선이 만나서 생긴 네 각 중 1번 각이 a일 때, 2번, 3번, 4번 각을 돌려준다.

    번호는 시계 반대 방향 순서. 3번은 1번의 맞꼭지각, 2번과 4번은 1번의 이웃 각.
    예) other_angles(60) -> (120, 60, 120)
    """
    # TODO: 학생 작성
    pass


def is_parallel(c1, c2):
    """동위각 c1, c2가 같으면 두 직선이 평행하다고 판단한다.

    화면에서 잰 각은 소수라서 정확히 같기 어렵다. 차이가 0.5도보다 작으면 같다고 본다.
    예) is_parallel(63.4, 63.4) -> True,  is_parallel(63.4, 70.0) -> False
    """
    # TODO: 학생 작성
    pass
