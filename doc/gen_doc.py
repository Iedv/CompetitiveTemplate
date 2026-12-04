#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
gen_doc.py —— 把 CompetitiveTemplate/ 下的算法模板汇编成一份 Typst 速查表。

设计（kactl 风格 + Typst）：
  * 每个算法 = 一个 .cpp 源文件 + 一个同名 .typ 说明文件（放在 cpp 同目录）。
  * .typ 说明文件顶部用「//! key: value」写元信息：
        //! title: Dinic 最大流
        //! complexity: O(V^2 E)
        //! tags: 网络流, 最大流
    「//!」行之后的内容是该算法的使用说明，直接作为 Typst 内容内联。
  * 本脚本扫描所有未被 noprint.txt 排除的 .cpp，按章节分组，
    生成 doc/build/CompetitiveTemplate.typ（内联说明 + 代码），
    再由 Makefile 调用 `typst compile` 出 PDF。

用法：
    python3 doc/gen_doc.py             # 生成 .typ
    python3 doc/gen_doc.py --check     # 只检查：列出缺说明的算法
"""

from __future__ import annotations

import argparse
import sys
from pathlib import Path

# ---------------------------------------------------------------------------
# 路径
# ---------------------------------------------------------------------------
DOC_DIR = Path(__file__).resolve().parent          # CompetitiveTemplate/doc
ROOT = DOC_DIR.parent                               # CompetitiveTemplate
BUILD_DIR = DOC_DIR / "build"
NOPRINT = ROOT / "noprint.txt"

# 章节顺序与归属： (章节显示名, [顶层目录...])
# 不在任何章节里的目录会归入「其它」。改这里即可调整目录。
SECTIONS = [
    ("位运算", ["Bitset", "XORBasis"]),
    ("数据结构", ["BST", "DLX"]),
    ("图论", ["Graph", "TreeDecomposition", "VirtualTree", "Flow"]),
    ("字符串", ["String"]),
    ("线性代数", ["LinearAlgebra"]),
    ("数论", ["NumberTheory", "Integral", "library"]),
    ("DP 优化", ["DP"]),
    ("计算几何", ["Geometry"]),
    ("哈希", ["Hash"]),
]
OTHER_SECTION = "其它"

# 扫描时忽略的顶层目录
SKIP_TOP_DIRS = {".git", "doc", ".print", ".vscode", ".cph", "custom"}


# ---------------------------------------------------------------------------
# noprint.txt：排除项
# ---------------------------------------------------------------------------
def load_excludes() -> tuple[set[str], list[str]]:
    """返回 (排除的文件相对路径集合, 排除的目录相对路径列表)。"""
    files: set[str] = set()
    dirs: list[str] = []
    if not NOPRINT.exists():
        return files, dirs
    for raw in NOPRINT.read_text(encoding="utf-8").splitlines():
        line = raw.strip()
        if not line or line.startswith("#"):
            continue
        if line.endswith("/"):
            dirs.append(line.rstrip("/"))
        else:
            files.add(line)
    return files, dirs


def collect_cpp() -> list[Path]:
    files, dirs = load_excludes()
    result: list[Path] = []
    for p in sorted(ROOT.rglob("*.cpp")):
        rel = p.relative_to(ROOT)
        if rel.parts and rel.parts[0] in SKIP_TOP_DIRS:
            continue
        rels = rel.as_posix()
        if rels in files:
            continue
        if any(rels == d or rels.startswith(d + "/") for d in dirs):
            continue
        result.append(p)
    return result


# ---------------------------------------------------------------------------
# 说明文件解析
# ---------------------------------------------------------------------------
def typst_str(s: str) -> str:
    out = ['"']
    for ch in s:
        if ch == "\\":
            out.append("\\\\")
        elif ch == '"':
            out.append('\\"')
        elif ch == "\n":
            out.append("\\n")
        elif ch == "\r":
            out.append("\\r")
        elif ch == "\t":
            out.append("\\t")
        else:
            out.append(ch)
    out.append('"')
    return "".join(out)


def parse_fragment(path: Path) -> tuple[dict, str]:
    """解析 .typ 说明文件，返回 (元信息 dict, 说明正文)。"""
    text = path.read_text(encoding="utf-8")
    lines = text.splitlines()
    meta: dict[str, str] = {}
    body_start = 0
    for idx, line in enumerate(lines):
        s = line.strip()
        if s.startswith("//!"):
            kv = s[3:].strip()
            if ":" in kv:
                k, v = kv.split(":", 1)
                meta[k.strip().lower()] = v.strip()
            body_start = idx + 1
        elif s == "":
            continue
        else:
            break
    body = "\n".join(lines[body_start:]).strip("\n")
    return meta, body


def first_comment_title(cpp_text: str) -> str | None:
    """从 cpp 顶部注释里猜一个标题（用于没有说明文件的算法，如 Hash/）。"""
    for line in cpp_text.splitlines():
        s = line.strip()
        if not s:
            continue
        if s.startswith("//"):
            t = s.lstrip("/").strip()
            if t:
                return t
            continue
        if s.startswith("/*"):
            t = s[2:].strip().rstrip("*/").strip()
            if t:
                return t
            continue
        break
    return None


# ---------------------------------------------------------------------------
# 生成 Typst
# ---------------------------------------------------------------------------
def section_of(rel: Path) -> str:
    top = rel.parts[0] if len(rel.parts) > 1 else ""
    for name, dirs in SECTIONS:
        if top in dirs:
            return name
    return OTHER_SECTION


def section_order() -> list[str]:
    return [name for name, _ in SECTIONS] + [OTHER_SECTION]


def parse_tags(meta: dict) -> list[str]:
    raw = meta.get("tags", "").strip()
    if not raw:
        return []
    return [t.strip() for t in raw.replace("，", ",").split(",") if t.strip()]


def emit_algo(cpp: Path, rel: Path) -> str:
    frag = cpp.with_suffix(".typ")
    code = cpp.read_text(encoding="utf-8")
    if frag.exists():
        meta, body = parse_fragment(frag)
    else:
        meta, body = {}, ""

    title = meta.get("title") or first_comment_title(code) or rel.stem
    complexity = meta.get("complexity")
    tags = parse_tags(meta)

    args = [typst_str(title)]
    if complexity:
        args.append(f"complexity: {typst_str(complexity)}")
    if tags:
        tags_lit = "(" + ", ".join(typst_str(t) for t in tags) + ")"
        args.append(f"tags: {tags_lit}")
    args.append(
        "code: raw(" + typst_str(code) + ", block: true)"
    )

    head = "#algo(" + ",\n  ".join(args) + "\n)[\n"
    return head + ("\n".join("  " + ln if ln else "" for ln in body.splitlines())) + "\n]\n"


def generate() -> Path:
    cpp_files = collect_cpp()
    by_section: dict[str, list[Path]] = {name: [] for name in section_order()}
    for cpp in cpp_files:
        rel = cpp.relative_to(ROOT)
        by_section[section_of(rel)].append(cpp)
    for name in by_section:
        by_section[name].sort(key=lambda p: p.relative_to(ROOT).as_posix())

    out: list[str] = []
    out.append("// 本文件由 doc/gen_doc.py 自动生成，请勿手改。")
    out.append('#import "../template.typ": *')
    out.append(
        '#show: doc-config.with(title: "Competitive Template",'
        ' subtitle: "个人算法竞赛模板 · 速查表")'
    )
    out.append("")
    out.append("// 目录（自动收集 level 1/2 标题与页码）")
    out.append("#outline(title: [目录], depth: 2, indent: 1.1em)")
    out.append("#pagebreak()")
    out.append("")
    for name in section_order():
        files = by_section.get(name) or []
        if not files:
            continue
        out.append(f'#section({typst_str(name)})')
        out.append("")
        for cpp in files:
            rel = cpp.relative_to(ROOT)
            out.append(emit_algo(cpp, rel))
            out.append("")

    BUILD_DIR.mkdir(parents=True, exist_ok=True)
    target = BUILD_DIR / "CompetitiveTemplate.typ"
    target.write_text("\n".join(out), encoding="utf-8")
    return target


def check() -> int:
    missing = []
    for cpp in collect_cpp():
        rel = cpp.relative_to(ROOT)
        if rel.parts[0] == "Hash":
            continue
        if not cpp.with_suffix(".typ").exists():
            missing.append(rel.as_posix())
    if missing:
        print("以下算法还没有说明文件（.typ）：")
        for m in missing:
            print("  " + m)
        return 1
    print("所有需要说明的算法都有 .typ 说明文件。")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(description="生成 Typst 速查表")
    ap.add_argument("--check", action="store_true", help="只检查缺少说明的算法")
    args = ap.parse_args()
    if args.check:
        return check()
    target = generate()
    n = len(collect_cpp())
    print(f"已生成 {target.relative_to(ROOT)}（{n} 个算法）")
    return 0


if __name__ == "__main__":
    sys.exit(main())
