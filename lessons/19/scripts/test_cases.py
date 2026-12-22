import math
import os
from pathlib import Path
import struct
import subprocess
import sys

root = Path(sys.argv[1])
suite = sys.argv[2]
os.chdir(root)
run, exe, check = root/'run.sh', root/'out/sgemm', root/'out/check'
a, b, c = map(Path, ('input A', 'input B', 'output C'))
calls = 0


def call(*args, code=0, reason='', threads=3, **env):
    global calls
    calls += 1
    if threads:
        env['OMP_NUM_THREADS'] = str(threads)
    p = subprocess.run(list(map(str, args)), env={**os.environ, **env},
                       capture_output=True, text=True)
    text = p.stdout + p.stderr
    if p.returncode != code or reason not in text or 'Sanitizer' in text or 'runtime error:' in text:
        raise RuntimeError(f'{args} {env}: expected {code} {reason}, got {p.returncode}: {text}')
    return text


def pack(values):
    return struct.pack(f'<{len(values)}f', *values)


def verify(n, **kwargs):
    return call(check, 'cmp', n, a, b, c, **kwargs)


def checker():
    a.write_bytes(pack([1]))
    b.write_bytes(pack([2]))
    for path in (a, b, c):
        c.write_bytes(pack([2]))
        data = path.read_bytes()
        for bad in (data+pack([42]), data+b'x', data[:-1], b'', None):
            if bad is None:
                path.unlink()
            else:
                path.write_bytes(bad)
            verify(1, code=2, reason=f'bad input: {path}')
            if path != c:
                call(run, 1, a, b, c, code=1, reason=f'bad input: {path}')
                assert c.read_bytes() == pack([2])
        path.write_bytes(data)
    for value in (2, 2.0001999):
        c.write_bytes(pack([value]))
        verify(1)
    for value in (2.0002, 3, math.nan, math.inf, -math.inf):
        c.write_bytes(pack([value]))
        verify(1, code=1, reason='nonfinite=1' if not math.isfinite(value) else 'rel=')
    a.write_bytes(pack([0]))
    c.write_bytes(pack([1e-8]))
    verify(1, code=1, reason='rel=inf')
    c.write_bytes(pack([0]))
    verify(1, reason='rel=0')
    call(check, 'other', 1, a, b, c, code=2, reason='usage')
    call(check, 'gen', 1, 'other', c, 1, code=2, reason='usage')
    call(check, 'gen', 1, 'rand', c, 'xx', code=2, reason='usage')


def bench_failure():
    build = root/'scripts/build.sh'
    build.write_text('#!/bin/bash\nexit 0\n')
    build.chmod(0o755)
    original = run.read_bytes()
    run.write_text('#!/bin/bash\nprintf "\\000\\000\\200\\077" > "$4"\n')
    call(root/'scripts/bench.sh', code=1, reason='rel=')
    assert 'rel=' in Path('docs/result_correctness.txt').read_text()
    assert not Path('docs/result_perf.txt').exists()
    run.write_bytes(original)


def configurations():
    a.write_bytes(pack([1]))
    for isa in ('generic', 'avx2', 'avx512'):
        p = subprocess.run([exe, '1', a, a, c], capture_output=True, text=True,
                           env={**os.environ, 'SGEMM_ISA': isa, 'OMP_NUM_THREADS': '1'})
        if p.returncode == 2 and f'SGEMM_ISA={isa} не поддерживается' in p.stderr:
            print('SKIP', isa)
            continue
        assert p.returncode == 0 and f'isa={isa}' in p.stdout, p.stderr
        yield dict(SGEMM_MODE='opt', SGEMM_ISA=isa)


def product(n, expected=None, threads=3, launcher=exe, **env):
    before = a.read_bytes(), b.read_bytes()
    text = call(launcher, n, a, b, c, threads=threads, **env)
    assert c.stat().st_size == 4*n*n and before == (a.read_bytes(), b.read_bytes())
    if expected is not None:
        assert c.read_bytes() == expected, (n, env, text)
    return text


def numeric():
    for row in ([1, 2**-25, -1], [2**24, 1, -2**24], [-1, -2**-25, 1],
                [1, 2**-25, -1, 2**-26], [2**40, 0, 0.125, -2**40],
                [1, -1, 2**-25], [2**-126, 2**-149], [2**-149],
                [1, 2**-25] + [0]*254 + [-1]):
        n = max(7, len(row))
        total = 0.0
        for term in row:
            total += term
        a.write_bytes(pack(row + [0]*(n-len(row)))*n)
        b.write_bytes(pack([1])*n**2)
        for env in modes:
            text = product(n, pack([total])*n**2, **env)
            if row[:3] in ([1, 2**-25, -1], [2**24, 1, -2**24]):
                assert 'recomputed=1' in text
            verify(n)
    a.write_bytes(pack([2**100]*4))
    b.write_bytes(pack([2**100]*2 + [-2**100]*2))
    for env in modes:
        assert 'path=double' in product(2, bytes(16), **env)
    for x, y, error in [(2**100, 2**100, 'outside'), (2**-149, 0.5, 'rounding'),
                        (math.inf, 1, 'nonfinite'), (1, math.nan, 'nonfinite')]:
        a.write_bytes(pack([x]))
        b.write_bytes(pack([y]))
        c.write_bytes(b'old')
        call(run, 1, a, b, c, code=1, reason=error)
        assert c.read_bytes() == b'old'
    n = 5
    x = [i/8-1 for i in range(25)]
    y = [i%7-3 for i in range(25)]
    a.write_bytes(pack(x))
    b.write_bytes(pack(y))
    expected = pack([sum(float(x[i*n+k])*y[k*n+j] for k in range(n))
                     for i in range(n) for j in range(n)])
    for env in modes:
        product(n, expected, **env)


def files():
    a.write_bytes(pack([2]))
    b.write_bytes(pack([3]))
    c.write_bytes(b'old')
    for bad in ('0', '-1', '+1', ' 1', '1.2', '1x', '', '2147483648', '4294967296', '9'*50):
        call(run, bad, a, b, c, code=2, reason='usage')
        call(check, 'cmp', bad, a, b, c, code=2, reason='usage')
    for tool in (run, check):
        call(tool, code=2, reason='usage')
    for n in (100001, 2147483647):
        call(run, n, a, b, c, code=1, reason='bad input')
        verify(n, code=2, reason='bad input')
    for src in (a, b):
        hard, soft = Path('hard'), Path('soft')
        os.link(src, hard)
        soft.symlink_to(src)
        for dst in (src, hard, soft):
            call(run, 1, a, b, dst, code=1, reason='aliases input')
            assert (a.read_bytes(), b.read_bytes()) == (pack([2]), pack([3]))
        hard.unlink()
        soft.unlink()
    for dst in ('missing/file', '.', '/dev/full'):
        call(run, 1, a, b, dst, code=1, reason='cannot write')
        call(check, 'gen', 1, 'eye', dst, 1, code=2, reason='cannot write')
    assert c.read_bytes() == b'old'
    call(run, 1, a.absolute(), a.absolute(), c.absolute())
    assert c.read_bytes() == pack([4])
    a.write_bytes(pack([1, 2, 3, 4]))
    b.write_bytes(pack([0, 1, 1, 0]))
    for old in (None, b'x', bytes(97)):
        if old is None:
            c.unlink()
        else:
            c.write_bytes(old)
        product(2, pack([2, 1, 4, 3]), launcher=run)
    for path in (a, b, c):
        with path.open('wb') as f:
            f.truncate(4096**2*4)
    for args, code in [([exe], 1), ([check, 'cmp'], 2)]:
        call('bash', '-c', 'ulimit -v 32768; exec "$@"', 'test', *args, 4096, a, b, c,
             code=code, reason='out of memory')
    assert c.stat().st_size == 4096**2*4


def permutation(n, left):
    rows = [pack([i*n+j+1 for j in range(n)]) for i in range(n)]
    matrix = b''.join(rows)
    p = b''.join(pack([int(j == (i+1)%n) for j in range(n)]) for i in range(n))
    a.write_bytes(p if left else matrix)
    b.write_bytes(matrix if left else p)
    if left:
        return b''.join(rows[1:]+rows[:1])
    return b''.join(row[-4:]+row[:-4] for row in rows)


def random_pair(n, x, y):
    call(check, 'gen', n, 'rand', a, x)
    call(check, 'gen', n, 'rand', b, y)


def full():
    for n in (1, 7, 64, 257, 1000, 1023, 1025, 1920):
        errors = []
        for x, y in ((1, 2), (987, 321)):
            random_pair(n, x, y)
            for env in isas:
                product(n, threads=None, launcher=run, **env)
                result = verify(n, threads=8, reason='nonfinite=0')
                errors.append(float(result.split()[0].split('=')[1]))
        print(n, 'max rel', max(errors))
    for n in (1, 7, 257):
        for left in (True, False):
            for kind in ('zero', 'eye', 'neg', 'perm'):
                if kind == 'perm':
                    expected = permutation(n, left)
                else:
                    matrix, other = (a, b) if left else (b, a)
                    call(check, 'gen', n, kind, matrix, 1)
                    call(check, 'gen', n, 'rand', other, 2)
                    expected = {'zero': bytes(4*n*n), 'eye': other.read_bytes()}.get(kind)
                for env in isas:
                    product(n, expected, **env)
                    verify(n)
    for n in (13, 33, 241, 259):
        for left in (True, False):
            expected = permutation(n, left)
            for env in modes:
                for threads in (1, 3, 12, None):
                    product(n, expected, threads, run, **env)
    print('special and permutation PASS')
    n = 4097
    call(check, 'gen', n, 'eye', a, 1)
    with b.open('wb') as f:
        prefix = pack(list(range(n-1)))
        for i in range(n):
            f.write(prefix+pack([-i-1]))
    product(n, b.read_bytes(), threads=None, launcher=run)
    print(n, 'last column PASS')


def sanitize():
    sizes = (1, 3, 4, 5, 6, 7, 8, 9, 11, 12, 13, 15, 16, 17, 31, 32, 33,
             239, 240, 241, 255, 256, 257, 721)
    for n in sizes:
        random_pair(n, 1, 2)
        for env in isas:
            product(n, **env)
            verify(n)
    print(len(sizes), 'sizes PASS')


isas = list(configurations())
print('ISA:', *(env['SGEMM_ISA'] for env in isas))
modes = isas + [dict(SGEMM_MODE=m) for m in ('ijk', 'ikj')]
if suite == 'quick':
    checker()
    bench_failure()
    numeric()
    files()
elif suite == '--full':
    full()
elif suite == '--sanitize':
    sanitize()
print(suite, calls, 'PASS')
