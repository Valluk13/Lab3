import os
import random


os.makedirs("tests", exist_ok=True)
rng = random.Random(42)

sizes = [100, 200, 400, 800, 1600, 3200, 6400, 12800, 25600, 51200, 102400, 204800, 409600]
for n in sizes:
    nums = [str(rng.randint(-100_000, 100_000)) for _ in range(n)]
    path = os.path.join("tests", f"test_{n}.txt")
    with open(path, "w", encoding="utf-8", newline="\n") as file:
        file.write(" ".join(nums) + "\n")
    print(f"Создан {path} ({n} чисел)")