#!/bin/sh
# Builds team-ref.pdf. Needs pdflatex and python3.
cd "$(dirname "$0")" || exit 1
export PATH="$HOME/Library/TinyTeX-dl/TinyTeX/bin/universal-darwin:$PATH"
mkdir -p build/bin
# Code hashes need GNU cpp, and macOS's cpp is clang.
if command -v cpp-15 > /dev/null; then ln -sf "$(command -v cpp-15)" build/bin/cpp; fi
export PATH="$PWD/build/bin:$PATH" TEXINPUTS=.:content/tex/: max_print_line=1048576
for i in 1 2 3; do
	rm -f header.tmp
	pdflatex -shell-escape -interaction=nonstopmode -output-directory build content/kactl.tex > build/run.log
done
rm -f header.tmp
cp build/kactl.pdf team-ref.pdf || { tail -20 build/run.log; exit 1; }
grep -o 'Output written.*' build/run.log
if grep -A3 '^!' build/run.log; then exit 1; fi
