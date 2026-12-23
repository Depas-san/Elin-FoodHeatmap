"""table.txt を page.html に埋め込み、リポジトリ直下の index.html を作る。"""
import math
from pathlib import Path

HERE = Path(__file__).resolve().parent
DIGITS = "0123456789abcdefghijklmnopqrstuvwxyz"
MARK = "@@"


def encode(value):
    """食数の自然対数を1500倍し、36進3桁にする。"""
    n = round(math.log(max(1, value)) * 1500)
    return DIGITS[n // 1296] + DIGITS[n // 36 % 36] + DIGITS[n % 36]


values = [float(v) for v in (HERE / "table.txt").read_text().split()]
assert len(values) == 9 * 48 * 44, "table.txt の件数が page.html の想定と違います"
page = (HERE / "page.html").read_text(encoding="utf-8")
assert page.count(MARK) == 1, "page.html の埋め込み位置が1か所ではありません"
out = HERE.parent / "index.html"
out.write_text(page.replace(MARK, "".join(map(encode, values))), encoding="utf-8")
print(out)
