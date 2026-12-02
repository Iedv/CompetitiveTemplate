// =====================================================================
//  doc/template.typ —— kactl 风格的算法速查表样式模板（Typst）
//
//  参考 kactl（KTH Algorithm Competition Template Library）的排版：
//  landscape A4、三栏、纯白底黑字、无配色无边框；
//  页眉显示“本页出现的算法名”（对应 kactl 每页顶部的文件名列表），
//  栏间画竖线（对应 kactl 的 \columnseprule，Typst 无原生支持，用前台线条模拟）；
//  算法标题为粗体，元信息用 “Time: …” 粗体标签，代码用等宽字体、
//  仅在代码块顶部画一条细线（对应 kactl 的 frame=t）。
//
//  用法（在生成的 build/CompetitiveTemplate.typ 中）：
//      #import "../template.typ": *
//      #show: doc-config.with(title: "Competitive Template")
//  正文里使用：
//      #section("章节名")
//      #algo("算法名", complexity: "O(n)", code: raw(...))[ 使用说明 ]
// =====================================================================

// 字体：正文衬线（Computer Modern 系），代码 Courier 系等宽，中文回退。
#let serif-font = ("New Computer Modern", "Noto Serif CJK SC")
#let mono-font = ("Nimbus Mono PS", "Noto Sans Mono CJK SC", "DejaVu Sans Mono")

// 页边距（与下面 set page 保持一致，栏间竖线要用到）
#let PAGE-MX = 0.5cm
#let PAGE-MT = 0.9cm
#let PAGE-MB = 0.4cm
#let COL-GUTTER = 11pt
#let COL-RULE = 0.4pt + black

// ---------- 全局样式：文档正文套一层 #show: doc-config ----------
#let doc-config(title: "Competitive Template", subtitle: none, body) = {
  set page(
    paper: "a4",
    flipped: true,                       // 横向
    margin: (x: PAGE-MX, top: PAGE-MT, bottom: PAGE-MB),
    columns: 3,
    numbering: none,
    // 栏间竖线（页面前景），按列宽与 gutter 计算位置
    background: context {
      // 注意：flipped（横向）页面下 page.width/height 是“未翻转”的值（会互换），
      // 用 max/min 取实际的横向宽/高，避免列宽算错。
      let page-w = calc.max(page.width, page.height)
      let page-h = calc.min(page.width, page.height)
      let content-w = page-w - 2 * PAGE-MX
      let col-w = (content-w - COL-GUTTER * (page.columns - 1)) / page.columns
      for i in range(1, page.columns) {
        let x = PAGE-MX + i * col-w + (i - 0.5) * COL-GUTTER
        place(
          top + left,
          line(
            start: (x, PAGE-MT - 3pt),
            end: (x, page-h - PAGE-MB + 3pt),
            stroke: COL-RULE,
          ),
        )
      }
    },
    // 页眉：左 = 文档标题，中 = 本页算法名列表，右 = 页码（首页也显示）
    header: context {
      set text(font: serif-font, size: 7pt)
      let pg = here().page()
      let all = query(selector(<algo-item>))
      let here-names = all
        .filter(e => e.location().page() == pg)
        .map(e => e.value)
      if here-names.len() == 0 {
        // 本页没有新算法开始：显示上一个开始、仍在延续的算法
        let before = all.filter(e => e.location().page() < pg)
        if before.len() > 0 {
          here-names = (before.last().value,)
        }
      }
      // 页眉文字，底部画一条细线（用 block 的底边框，留出内边距，避免压字）
      block(
        width: 100%,
        stroke: (bottom: 0.4pt + black),
        inset: (bottom: 3pt),
      )[
        #grid(
          columns: (1fr, auto, 1fr),
          align: (left, center, right),
          [#title],
          text(size: 6.3pt)[#here-names.join(" · ")],
          [#counter(page).display("1")],
        )
      ]
    },
  )

  set columns(gutter: COL-GUTTER)
  set text(font: serif-font, size: 7.6pt, lang: "zh", region: "cn")
  set par(justify: true, leading: 0.45em, spacing: 0.4em)
  set math.equation(numbering: none, supplement: none)
  show strong: set text(weight: "bold")

  // 块级代码：无底色、无边框，仅顶部细线（kactl frame=t）
  show raw.where(block: true): it => block(
    width: 100%,
    stroke: (top: 0.4pt + black),
    inset: (top: 3pt, bottom: 2pt, x: 0pt),
    above: 2pt,
    below: 4pt,
    text(font: mono-font, size: 6.1pt, it),
  )
  // 行内代码
  show raw.where(block: false): it => text(font: mono-font, size: 0.95em, it)

  set heading(numbering: none)
  // 注意：不要用 `show heading: it => block(...)` 重写标题——在横向大页面上
  // Typst 会把紧随其后的正文压到标题上（重叠）。改为“只给原生 heading 设样式”。
  // 章节标题（level 1）：大号粗体 + 下划线，对应 kactl chapter
  show heading.where(level: 1): it => underline(
    offset: 2pt,
    stroke: 0.6pt,
    text(size: 14pt, weight: "bold")[#it.body],
  )
  // 算法标题（level 2）：粗体
  show heading.where(level: 2): set text(size: 9.5pt, weight: "bold")

  // 目录条目：条目与页码之间用点线填充，页码右对齐
  set outline.entry(fill: repeat([.], gap: 0.3em))

  body
}

// ---------- 章节标题（对应 kactl chapter：大号粗体下划线） ----------
#let section(name) = heading(level: 1, outlined: true)[#name]

// ---------- 单个算法卡片 ----------
// title       : 算法名（字符串或 content）
// body        : 使用说明（Typst 内容，可为空 []）
// complexity  : 时间/复杂度，渲染为 “Time: …” 一行
// tags        : 字符串数组（仅保留元信息，不渲染）
// code        : 代码元素，通常为 raw(..., block: true)
#let algo(
  title,
  body,
  complexity: none,
  tags: (),
  code: none,
) = [
  #metadata(title) <algo-item>
  #heading(level: 2, outlined: true)[#title]
  #if complexity != none [
    #text(size: 7pt)[#strong[Time:] #complexity]
    #parbreak()
  ]
  #body
  #if code != none [
    #code
  ]
]
