"""用本地 Markdown 题面练习。无需联网，不写入进度或个人信息。"""
import argparse
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parent


def levels():
    result = {}
    for path in sorted(ROOT.glob("course/ch[0-9][0-9]/README.md")):
        result[path.parent.name] = path
    for path in sorted(ROOT.glob("upx/[a-z]/README.md")):
        result["upx-" + path.parent.name] = path
    return result


def load(path):
    page = path.read_text(encoding="utf-8")
    question = page.split("## 本地判题", 1)[0].strip()
    hint = page.split("<summary>提示</summary>", 1)[1].split("</details>", 1)[0].strip()
    answer = re.search(r"^\*\*参考提交\*\* +`([^`\n]+)`$", page, re.M).group(1)
    return question, hint, answer


def token(value):
    if re.fullmatch(r"0[xX][0-9a-fA-F]+|[0-9]+", value) and len(value) <= 80:
        return int(value, 16 if value.lower().startswith("0x") else 10)
    return value


def matches(submitted, expected):
    return [token(s) for s in submitted.split()] == [token(s) for s in expected.split()]


def plain(text):
    text = re.sub(r"^```\w*\n?", "", text, flags=re.M)
    return text.replace("`", "").replace("**", "").lstrip("# ").strip()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("level", nargs="?", help="关卡编号，如 ch01 或 upx-a")
    parser.add_argument("answer", nargs="*", help="可选，直接提交答案")
    args = parser.parse_args()
    paths = levels()
    if not args.level:
        for path in paths.values():
            print(plain(load(path)[0].splitlines()[0]))
        print("\n运行 python play.py ch01 开始第一关。")
        return 0
    key = args.level.lower()
    if key not in paths:
        parser.error("未找到该关卡，请运行 python play.py 查看编号。")
    task, hint, answer = load(paths[key])
    if not args.answer:
        print(plain(task))
        print("\n输入 ? 看提示，输入 q 退出。")
    while True:
        try:
            reply = " ".join(args.answer) if args.answer else input("提交 > ").strip()
        except (EOFError, KeyboardInterrupt):
            print()
            return 1
        if not args.answer and reply == "?":
            print(plain(hint))
            continue
        if not args.answer and reply.lower() == "q":
            return 1
        if matches(reply, answer):
            suffix = answer.replace(" ", "_")
            print(f"通过！ flag{{{key}_{suffix}}}")
            print(f"查看题解和笔记请打开 {paths[key].relative_to(ROOT).as_posix()}")
            return 0
        if len(reply.split()) != len(answer.split()):
            print(f"需要 {len(answer.split())} 项，请检查空格和提交顺序。")
        else:
            print("还差一点，请对照题面重新核对。")
        if args.answer:
            return 1


if __name__ == "__main__":
    sys.exit(main())
