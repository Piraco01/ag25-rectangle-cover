#!/bin/sh
# Rebuild the bundle's generated files and record the change in git (local only; never pushes).
# usage: sh update.sh "what changed"
set -e
cd "$(dirname "$0")"
python -I paper/md2tex.py paper/paper.md paper/paper.tex
( cd paper && /d/pnp/tools/tectonic/tectonic.exe -X compile paper.tex 2>&1 | grep -i "missing char\|^error" || true )
python -I build/make_explainer.py explainer.html
git add -A
git commit -q -m "${1:-bundle update}

Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>" && git log --oneline -1
