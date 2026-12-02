# 模板速查表（kactl 风格 · Typst 版）

本目录把 `CompetitiveTemplate/` 下**所有未被 `noprint.txt` 排除的 `.cpp`** 汇编成一份
kactl 风格的紧凑速查表 PDF，渲染引擎用 **Typst**。

## 1. kactl 原版是什么风格

[kactl](https://github.com/kth-competitive-programming/kactl) 是 KTH 的算法竞赛模板库，其特点：

1. **每个算法一个自包含源文件**（`.h`），文件顶部一段结构化注释：
   `Description / Usage / Time / Author` 等。
2. **说明和代码不分开写**：说明就贴在代码上方，二者永不失联。
3. 一个脚本把「说明 + 代码」全部抽出来，按章节拼成一份**多栏、密排的 PDF**
   （`kactl.pdf`），考试/比赛时打印翻阅。
4. 用 LaTeX（`\kactlimport{}` 宏）生成 PDF。

## 2. 本项目的适配（为什么用 Typst）

本机只装了 **Typst**（snap），没有 LaTeX 工具链，因此把 kactl 的「抽取 + 拼版」机制改写成 Typst。
排版**尽量贴近 kactl 原版**：landscape A4、三栏、纯白底黑字，无配色/无边框；章节标题大号粗体加下划线，
算法标题粗体，元信息用 `Time: …` 粗体标签，代码为等宽字体且仅在顶部画一条细线（对应 kactl 的 `frame=t`）。
另外还复刻了两处 kactl 细节：

- **页眉中间列出本页出现的算法名**（对应 kactl 每页顶部文件名列表）：每个算法用 `#metadata` 打标签，
  页眉里 `query` 出本页的标签再拼接；本页没有新算法时显示上一个仍在延续的算法。
- **栏间竖线**（对应 kactl 的 `\columnseprule`）：Typst 的 `columns` 至今没有分隔线选项
  （issue #5448），故用 `page.background` 里的 `context` 按列宽与 `columns.gutter` 计算 x 坐标、
  `place` 画竖线来模拟。
- **目录**：`doc/gen_doc.py` 在正文前插入 `#outline(...)`；章节标题用 level-1 heading、算法标题用
  level-2 heading，于是目录能自动收集「章节 + 算法」及页码（条目带点线、页码右对齐）。首页也显示页眉。

| kactl（LaTeX） | 本项目（Typst） |
|---|---|
| 说明写在 `.h` 顶部注释里 | 说明写成 **独立的同名 `.typ` 文件**（满足「不改动已有 cpp」） |
| `\kactlimport{...}` 抽取 | `doc/gen_doc.py` 读取、汇编 |
| `kactl.pdf` | `doc/build/CompetitiveTemplate.pdf` |
| `make` | `doc/Makefile` + `typst compile` |

> 之所以把说明独立成 `.typ` 而不是写进 cpp：需求第 5 条要求**不改动已有代码**。

## 3. 目录结构

```
CompetitiveTemplate/
├── <分类>/<算法>.cpp          # 原始模板，一律不改
├── <分类>/<算法>.typ          # 新增：该算法的使用说明（Typst 片段）
├── noprint.txt                # 排除清单（决定哪些 cpp 进文档）
└── doc/
    ├── README.md              # 本文件：规范说明
    ├── template.typ           # Typst 样式模板（页面、配色、#algo/#section）
    ├── gen_doc.py             # 汇编脚本
    ├── Makefile               # make / make gen / make check / make watch
    └── build/                 # 生成物（.typ / .pdf），已 gitignore
```

## 4. 一个算法说明文件（`.typ`）怎么写

放在 **cpp 同目录、同名**，例如 `Flow/251113Dinic.cpp` ↔ `Flow/251113Dinic.typ`。
文件顶部用 `//!` 注释写元信息，其后是正文（**任意 Typst 内容**）：

```typst
//! title: Dinic 最大流
//! complexity: O(V²E)，单位容量二分图 O(E√V)
//! tags: 网络流, 最大流, 分层图

正文……可以使用 Typst 语法：*加粗*、`行内代码`、列表、公式 $f_i = min_(j<i) (g_j + w_(j,i))$ 等。
```

- `title`：算法名（缺省时用文件名）。
- `complexity`：复杂度，显示在标题行右侧（可省）。
- `tags`：逗号分隔的标签（中英文逗号均可），显示在标题下方（可省）。

> **没有 `.typ` 的算法**（如 `Hash/` 下两个）会自动以「代码 + 从 cpp 首行注释猜出的标题」
> 收进文档，只是没有使用说明——这正是需求第 5 条的处理方式。

## 5. 写作规范

- **语言**：中文（与 `DP/`、`Hash/` 现有注释一致）。
- **详细程度**：照 `DP/261202Quadrangle-*.cpp` 顶部注释的粒度，包含
  形式化定义、建图/建树约定、前提条件、复杂度、用法示例、易错点/注意事项。
- **公式**：写 **Typst 数学**（`$...$`），例如 `$f_i = min_(j <= i)(g_j + w(j,i))$`、
  `$O(n log n)$`、`$sum_(i=1)^n a_i$`。（注意 Typst 用 `_` 表示下标、`^` 表示上标，
  与 LaTeX 的 `\min` 写法不同。）
- **代码**：正文里的短片段用反引号；完整模板代码由脚本自动附加，无需手抄。
- **不要**在说明里重复贴整段 cpp。

## 6. 生成与查看

```bash
cd CompetitiveTemplate/doc
make            # 生成 .typ 并编译出 PDF
make gen        # 只重新生成 build/CompetitiveTemplate.typ
make check      # 列出还缺说明文件的算法
make watch      # 实时预览（改完 .typ 自动重编译）
```

产物：`doc/build/CompetitiveTemplate.pdf`。

> **snap 沙盒注意**：本机 Typst 是 snap 安装，只能访问 `$HOME` 下的路径（看不到 `/tmp`），
> 且 `typst compile` 需要 `--root` 指到仓库根（Makefile 已处理）。

## 7. 排除清单 `noprint.txt`

`noprint.txt` 每行一条排除项：

- 以 `/` 结尾的行 → 排除整个目录（如 `SegTrees/`）；
- 其余行 → 排除单个文件（如 `DSU/20251107DSU.cpp`）。

`gen_doc.py` 据此筛选 cpp。想调整收录范围，改 `noprint.txt` 即可，无需改脚本。
