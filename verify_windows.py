"""Finite checks of the signature and product arguments for MO 215343."""

from itertools import accumulate, combinations, product


def prefix(bits):
    return tuple(accumulate(bits, initial=0))


def signature(path, epsilon_denominator=8, rounded=True):
    n = len(path)
    result = []
    level = 1
    while level <= n:
        time = next((i for i, value in enumerate(path) if value >= level), None)
        width = max(1, level // epsilon_denominator)
        result.append(None if time is None else time // width if rounded else time)
        level = max(level + 1, 2 * (epsilon_denominator - 1) * level // epsilon_denominator)
    return tuple(result)


def check_signatures(n, fixed_prefix=()):
    # Pointwise extrema in each class test every cross-pair at once.
    extrema = {}
    exact = set()
    for bits in product(range(2), repeat=n - 1):
        path = prefix(fixed_prefix + bits)
        key = signature(path)
        if fixed_prefix:
            exact.add(signature(path, rounded=False))
        if key not in extrema:
            extrema[key] = list(path), list(path)
        else:
            low, high = extrema[key]
            for j, value in enumerate(path):
                low[j] = min(low[j], value)
                high[j] = max(high[j], value)
    for low, high in extrema.values():
        assert all(y <= 2 * x for x, y in zip(low, high))
    if fixed_prefix:
        assert len(extrema) < len(exact)
    return 2 ** (n - 1)


def slot_words(k, width):
    choices = [range(width // (2 ** j)) for j in range(k)]
    for slots in product(*choices):
        bits = [0] * (k * width)
        for j, slot in enumerate(slots):
            length = 2 ** j
            start = j * width + slot * length
            bits[start:start + length] = [1] * length
        yield bits


def match(p, q):
    return all(x <= 2*y and y <= 2*x for x, y in zip(p, q))


def verify_product():
    family = list(slot_words(3, 8))
    paths = [prefix(w) for w in family]
    assert all(not match(p, q) for p, q in combinations(paths, 2))
    h = len(family[0])
    for gap in (0, 1):
        n = 2*h + gap + 1
        for u in family:
            for v in family:
                word = u[::-1] + [0] * (n-1-h) + [0] + [0] * (n-1-h) + v
                windows = tuple(sum(word[t:t+n]) for t in range(n))
                assert windows[:h+1] == prefix(u)[::-1]
                assert windows[-h-1:] == prefix(v)
    return len(family), len(family) ** 2


if __name__ == "__main__":
    count = sum(check_signatures(n) for n in range(1, 17))
    high_levels = check_signatures(13, fixed_prefix=(1,) * 23)
    size, square = verify_product()
    print(f"Checked {count} prefix paths across n=1,...,16.")
    print(f"Checked {high_levels} more paths, including distinct crossing times in shared buckets.")
    print(f"Verified {size} independent paths and all {square} ordered wing choices for both center parities.")
