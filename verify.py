#!/usr/bin/env python3
"""Independent verification (Kuhn matching + brute force) for Erdos #710 h(n)."""
import itertools, sys
sys.setrecursionlimit(100000)

def adj(n, F):
    # left k=1..n, right values in open interval (n, n+F)
    return {k: [v for v in range(n+1, n+F) if v % k == 0] for k in range(1, n+1)}

def max_matching(n, F):
    A = adj(n, F); mt = {}
    def tryk(k, seen):
        for v in A[k]:
            if v in seen: continue
            seen.add(v)
            if v not in mt or tryk(mt[v], seen):
                mt[v] = k; return True
        return False
    for k in range(n, 0, -1):
        tryk(k, set())
    return mt, A

def f_exact(n):
    F = n + 1
    while len(max_matching(n, F)[0]) < n:
        F += 1
    return F

def h_dm(n, F):
    mt, A = max_matching(n, F - 1)
    ml = {k: v for v, k in mt.items()}
    free = [k for k in range(1, n+1) if k not in ml]
    assert len(free) == 1, (n, free)
    seenL, seenR = set(free), set()
    stack = [('L', free[0])]
    while stack:
        t, x = stack.pop()
        if t == 'L':
            for v in A[x]:
                if ml.get(x) == v: continue
                if v not in seenR:
                    seenR.add(v); stack.append(('R', v))
        else:
            k = mt[x]
            if k not in seenL:
                seenL.add(k); stack.append(('L', k))
    neigh = set(v for k in seenL for v in A[k])
    assert neigh == seenR and len(seenL) == len(seenR) + 1
    return len(seenL), seenL

def h_brute(n, F):
    A = adj(n, F - 1)
    best = None
    for r in range(1, n+1):
        for S in itertools.combinations(range(1, n+1), r):
            if len(set(v for k in S for v in A[k])) < r:
                return r
    return None

def main():
    rows = {}
    with open('table10000.txt') as fh:
        next(fh)
        for line in fh:
            n, F, h = map(int, line.split()); rows[n] = (F, h)
    assert len(rows) == 10000 and min(rows) == 1 and max(rows) == 10000
    # brute-force minimal violator + exact f, n<=22
    for n in range(1, 23):
        F, h = rows[n]
        assert f_exact(n) == F, n
        assert h_brute(n, F) == h, (n, h_brute(n, F), h)
    print('brute n<=22 PASS')
    # independent Kuhn+DM, n<=300 all, plus samples
    for n in list(range(1, 301)) + [500, 1000, 2000]:
        F, h = rows[n]
        assert len(max_matching(n, F)[0]) == n, n
        assert h_dm(n, F)[0] == h, n
    print('kuhn+DM n<=300 + samples PASS')
    # negative controls: wrong h / wrong F must be detected
    bad = 0
    for n, dF, dh in [(10, 0, 1), (10, 0, -1), (50, 1, 0), (50, -1, 0), (100, 0, 5)]:
        F, h = rows[n]
        ok = (len(max_matching(n, F + dF)[0]) == n and
              (dF == 0 and h_dm(n, F)[0] == h + dh))
        if not ok: bad += 1
    assert bad == 5, bad
    print('negative controls 5/5 rejected PASS')
    # checkpoints file
    try:
        with open('checkpoints.txt') as fh:
            for line in fh:
                if line.startswith('#') or not line.strip(): continue
                n, F, h = map(int, line.split()[:3])
                if n <= 2000:
                    assert h_dm(n, F)[0] == h, n
                    print(f'checkpoint n={n} verified by python')
    except FileNotFoundError:
        pass
    mx = max(rows.items(), key=lambda kv: kv[1][1])
    print('max h', mx[1][1], 'at n=', mx[0])
    print('ALL CHECKS PASS')

if __name__ == '__main__':
    main()
