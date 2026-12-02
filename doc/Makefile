# =====================================================================
#  CompetitiveTemplate/doc/Makefile
#  生成算法速查表：gen_doc.py 汇编 -> typst compile 出 PDF
#
#      make           # 生成 .typ 并编译出 PDF
#      make gen       # 只生成 .typ
#      make check     # 检查哪些算法还缺说明文件
#      make watch     # 监听改动，实时重编译
#      make clean     # 删除 build/
# =====================================================================

REPO := $(abspath ..)
PY   := python3
TYP  := doc/build/CompetitiveTemplate.typ
PDF  := doc/build/CompetitiveTemplate.pdf

.PHONY: all gen check pdf watch clean

all: pdf

gen:
	$(PY) gen_doc.py

check:
	$(PY) gen_doc.py --check

pdf: gen
	cd $(REPO) && typst compile --root . $(TYP) $(PDF)
	@echo "==> $(REPO)/$(PDF)"

watch: gen
	cd $(REPO) && typst watch --root . $(TYP) $(PDF)

clean:
	rm -rf build
