"""Docs."""


from math import sin


def oplus(x: float, y: float) -> float:
    return sin(x + y)

def I(x: float) -> float:
    # sin(x + I(x)) - x = 0
    sign: Callable[[float], bool] = lambda i: -1 if sin(x - i) - x < 0 else 1
    neg: float = -1
    pos: float = 1

    N: int = 10

    for _ in range(N):
        start_sign = sign(start)
        end_sign = sign(end)

        if start_sign == end_sign:
            print("no change")
            break

        mid: float = (start + end) / 2
        mid_sign = sign(mid)

        if mid_sign == start_sign:
            end = mid

        elif mid_sign == end_sign:
            start = mid

        else:
            raise ValueError("ERROR: ...")

    return 0

def main() -> None:
    x: float = 0.5
    y: float = I(x)
    z: float = oplus(x, y)

    print(f"{x} @ {y} = {z}")

if __name__ == "__main__":
    main()
