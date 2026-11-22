import random, sys
random.seed(int(sys.argv[1]) if len(sys.argv) > 1 else 0)
z = random.randint(1, 4)
inp = [str(z)]
exp = []
for _ in range(z):
    m = random.randint(1, 12)
    V = random.randint(1, 4)
    chain = [random.randint(1, V) for _ in range(m)]
    n = random.randint(1, 6)
    inp += [str(m), " ".join(map(str, chain)), str(n)]
    for _ in range(n):
        if random.random() < 0.5:
            idx = sorted(random.sample(range(m), random.randint(1, m)))
            p = [chain[i] for i in idx]
        else:
            p = [random.randint(1, V + 1) for _ in range(random.randint(1, m + 2))]
        inp += [str(len(p)), " ".join(map(str, p))]
        it = iter(chain)
        exp.append("YES" if all(x in it for x in p) else "NO")
open("in.txt", "w").write("\n".join(inp) + "\n")
open("expected.txt", "w").write("\n".join(exp) + "\n")