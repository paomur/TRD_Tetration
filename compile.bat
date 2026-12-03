@echo off
chcp 65001 nul
setlocal

del q .pdf 2nul

REM Чтобы Python писал contents.tex в UTF-8 (важно для кириллицы)
set PYTHONIOENCODING=utf-8

python build_contents.py  contents.tex
if errorlevel 1 (
    echo [ERROR] build_contents.py failed
    exit b 1
)

xelatex -interaction=nonstopmode -jobname=icpc-trd main.tex
xelatex -interaction=nonstopmode -jobname=icpc-trd main.tex
xelatex -interaction=nonstopmode -jobname=icpc-trd main.tex
if errorlevel 1 (
    echo [ERROR] xelatex failed
    exit b 1
)

del q .aux .toc .bcf .blg .bbl .log .xml .out 2nul
del q contents.tex

echo.
echo Done. PDF icpc-trd.pdf
endlocal