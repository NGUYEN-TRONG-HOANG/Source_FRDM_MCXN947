import re, glob, os
for h in glob.glob('**/*.h', recursive=True):
    txt = open(h, 'r', encoding='utf-8', errors='ignore').read(200000)
    syms = re.findall(r'(?:static\s+)?(?:const\s+)?(?:unsigned\s+char|uint8_t)\s+([A-Za-z_][A-Za-z0-9_]*)\s*\[\s*\]', txt)
    if syms:
        print(h, syms[:5])
