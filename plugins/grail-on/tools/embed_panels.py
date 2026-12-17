"""Generate PNG arrays outside source. Original addition by MadMike, MIT."""
from pathlib import Path
import sys
art,out=map(Path,sys.argv[1:])
parts=[]
for symbol,file in [('grailon_panel_png','stash_tall.png'),('grailon_panel_lowend_png','stash_tall.lowend.png')]:
    b=(art/file).read_bytes()
    parts.append(f'alignas(16) const unsigned char {symbol}[] = {{\n')
    parts.extend(','.join(f'0x{x:02x}' for x in b[i:i+32])+(',' if i+32<len(b) else '')+'\n' for i in range(0,len(b),32))
    parts.append(f'}};\nconst unsigned char* const {symbol}_end = {symbol} + sizeof({symbol});\n\n')
out.parent.mkdir(parents=True,exist_ok=True)
out.write_text(''.join(parts),encoding='ascii')
