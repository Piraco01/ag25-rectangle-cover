# Converts paper.md (the Markdown the paper is written in) to paper.tex for Tectonic (XeTeX). Small and specific to
# this paper: headings, paragraphs, bold/italic/code, bullet and numbered lists, pipe tables, the author block, the
# abstract, and the Unicode maths signs it uses. usage: python md2tex.py paper.md paper.tex
import re, sys

SYM = {'×': r'$\times$', '≤': r'$\le$', '≥': r'$\ge$', '→': r'$\to$', '−': r'$-$', 'Σ': r'$\Sigma$', '∎': r'$\blacksquare$',
       '∈': r'$\in$', '√': r'$\surd$', '…': r'\ldots{}', '²': r'\textsuperscript{2}', '¹': r'\textsuperscript{1}',
       '⁻⁶': r'\textsuperscript{$-6$}', '₂': r'\textsubscript{2}', '₁': r'\textsubscript{1}', '·': r'$\cdot$', '↦': r'$\mapsto$', '≠': r'$\ne$', '≈': r'$\approx$', '±': r'$\pm$', '–': '--', '—': '---'}

def esc(t):
    out = []
    for ch in t:
        if ch in '&%$#_{}': out.append('\\' + ch)
        elif ch == '~': out.append(r'\textasciitilde{}')
        elif ch == '^': out.append(r'\textasciicircum{}')
        elif ch == '\\': out.append(r'\textbackslash{}')
        else: out.append(ch)
    return ''.join(out)

def inline(t):
    # protect code spans, then escape, then bold / italic, then symbols
    codes = []
    def keep(m): codes.append(m.group(1)); return '\x00%d\x00' % (len(codes) - 1)
    t = re.sub(r'`([^`]+)`', keep, t)
    t = esc(t)
    t = re.sub(r'\*\*(.+?)\*\*', r'\\textbf{\1}', t)
    t = re.sub(r'(?<![\w*])\*(?!\s)(.+?)(?<!\s)\*(?![\w*])', r'\\emph{\1}', t)
    t = t.replace('⁻⁶', SYM['⁻⁶'])
    for k, v in SYM.items():
        if k != '⁻⁶': t = t.replace(k, v)
    t = re.sub(r'10\\textasciicircum\{\}(\d+(\.\d+)?)', r'$10^{\1}$', t)
    t = re.sub(r'\x00(\d+)\x00', lambda m: r'\texttt{' + esc(codes[int(m.group(1))]) + '}', t)
    return t

def table(rows):
    cells = [[c.strip() for c in r.strip().strip('|').split('|')] for r in rows]
    head, body = cells[0], [r for r in cells[2:]]
    n = len(head)
    widths = [max(len(r[i]) if i < len(r) else 0 for r in cells) for i in range(n)]
    tot = sum(widths) or 1
    spec = ''.join(r'>{\raggedright\arraybackslash}p{%.3f\linewidth}' % (0.96 * w / tot - 0.012) for w in widths)
    out = [r'\begin{center}\small', r'\begin{longtable}{' + spec + '}', r'\toprule',
           ' & '.join(r'\textbf{' + inline(h) + '}' for h in head) + r' \\', r'\midrule', r'\endhead']
    for r in body:
        r = (r + [''] * n)[:n]; out.append(' & '.join(inline(c) for c in r) + r' \\')
    out += [r'\bottomrule', r'\end{longtable}', r'\end{center}']
    return out

def convert(md):
    L = md.split('\n'); i = 0; out = []; title = ''; authors = []; in_abs = False
    while i < len(L):
        ln = L[i]
        if ln.startswith('# ') and not title: title = ln[2:].strip(); i += 1; continue
        if not out and not ln.startswith('## ') and title:   # author block until the first ---
            if ln.strip() == '---':
                paras, cur = [], []
                for x in authors + ['']:
                    if x.strip(): cur.append(x.strip())
                    elif cur: paras.append(cur); cur = []
                notes = [q for q in paras if q[0].startswith('*Note')]; head = [q for q in paras if not q[0].startswith('*Note')]
                # inside the centred block keep the source line breaks (author line, affiliations, date)
                out.append(r'\begin{center}' + r'\\[0.4em]'.join(r'\\'.join(inline(x) for x in q) for q in head) + r'\end{center}')
                for q in notes: out.append(r'{\small ' + inline(' '.join(q)) + '}')
                i += 1; continue
            authors.append(ln); i += 1; continue
        if ln.strip() == '---': i += 1; continue
        if ln.startswith('## '):
            h = ln[3:].strip()
            if in_abs: out.append(r'\end{abstract}'); in_abs = False
            if h == 'Abstract': out.append(r'\begin{abstract}'); in_abs = True
            else: out.append(r'\section*{' + inline(h) + '}')
            i += 1; continue
        if ln.startswith('### '): out.append(r'\subsection*{' + inline(ln[4:].strip()) + '}'); i += 1; continue
        if ln.startswith('|'):
            rows = []
            while i < len(L) and L[i].startswith('|'): rows.append(L[i]); i += 1
            out += table(rows); continue
        m = re.match(r'^(\s*)(- |\d+\. )', ln)
        if m:
            env = 'itemize' if m.group(2) == '- ' else 'enumerate'; out.append(r'\begin{' + env + '}'); items = []
            while i < len(L) and (re.match(r'^(- |\d+\. )', L[i]) or (L[i].startswith('  ') and L[i].strip() and items)):
                if re.match(r'^(- |\d+\. )', L[i]): items.append(re.sub(r'^(- |\d+\. )', '', L[i]))
                else: items[-1] += ' ' + L[i].strip()
                i += 1
            for it in items: out.append(r'\item ' + inline(it))
            out.append(r'\end{' + env + '}'); continue
        if ln.startswith('  ') and ln.strip() and re.search(r'g_(row|col)\(', ln):   # displayed formula lines
            f = ln.strip().rstrip(',.')
            m2 = re.match(r'g_(row|col)\(([^)]*)\)\s*=\s*\((.*)\)\s*/\s*\((.*)\)$', f)
            if m2:
                def mth(x): return x.replace('²', '^2').replace('−', '-')
                out.append(r'\[ g_{\mathrm{' + m2.group(1) + '}}(' + m2.group(2) + r') = \frac{' + mth(m2.group(3)) + '}{' + mth(m2.group(4)) + r'} \]')
            else:
                out.append(r'\begin{center}\texttt{' + esc(ln.strip()) + r'}\end{center}')
            i += 1; continue
        if not ln.strip(): out.append(''); i += 1; continue
        para = [ln]; i += 1
        while i < len(L) and L[i].strip() and not re.match(r'^(#|\||- |\d+\. |---)', L[i]): para.append(L[i]); i += 1
        out.append(inline(' '.join(p.strip() for p in para)))
    if in_abs: out.append(r'\end{abstract}')
    pre = r'''\documentclass[11pt]{article}
\usepackage[a4paper,margin=2.3cm]{geometry}
\usepackage{fontspec}
\usepackage{amssymb}
\usepackage{longtable,booktabs,array}
\usepackage[hidelinks]{hyperref}
\setlength{\parskip}{0.5em}\setlength{\parindent}{0pt}
\title{''' + inline(title) + r'''}
\date{}
\author{}
\begin{document}
\maketitle
\vspace{-3em}
'''
    return pre + '\n'.join(out) + '\n\\end{document}\n'

if __name__ == '__main__':
    src = open(sys.argv[1], encoding='utf-8').read()
    open(sys.argv[2], 'w', encoding='utf-8').write(convert(src))
    print('wrote', sys.argv[2])
