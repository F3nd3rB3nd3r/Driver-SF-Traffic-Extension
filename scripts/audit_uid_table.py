"""Read-only instruction/address audit for the supplied native 85000 UID table."""
import argparse
import collections
import hashlib
import json
from pathlib import Path
import re
import struct
import subprocess
from static_streaming_audit import PE, DUMPBIN

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT/'analysis/uid_table_r11_2026-11-20'
EXE = Path(r'E:\Games\Driver San Francisco SS Test\Driver.exe')
BASE, CAPACITY = 0xFEE178, 85000


def main():
    OUT.mkdir(exist_ok=True)
    pe = PE(EXE)
    assert hashlib.sha256(pe.data).hexdigest() == 'c79987b0548f7130337c3f295c8fe269e120ceddad55c1159e6f5cbc6aa26616'
    text = next(s for s in pe.sections if s['name']=='.text')
    cmd = [str(DUMPBIN), '/nologo', '/nopdb', '/disasm:nobytes',
           f'/range:0x{text["va"]:X},0x{text["va"]+text["size"]-1:X}', str(EXE)]
    proc = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    refs, methods, divisors = [], [], []
    all_ins = []
    for line in proc.stdout:
        m = re.match(r'\s*([0-9A-F]{8}):\s+(.+)', line)
        if not m:
            continue
        at, instruction = int(m[1], 16), m[2].strip()
        constants = [int(v, 16) for v in re.findall(r'\b([0-9A-F]+)h\b', instruction)]
        hits = [v for v in constants if BASE <= v < BASE+CAPACITY*20+8]
        row = dict(address=at, instruction=instruction)
        if hits:
            row['targets'] = hits
            refs.append(row)
        if 0x494300 <= at < 0x494500:
            methods.append(row)
        if CAPACITY in constants or CAPACITY-1 in constants:
            divisors.append(row)
        all_ins.append((at, instruction))
    error = proc.stderr.read()
    assert proc.wait()==0, error
    # Instruction boundaries come from the installed disassembler, while bytes
    # and operand sites are verified independently against the original PE.
    sizes = {a: b-a for (a,_),(b,_) in zip(all_ins,all_ins[1:]) if 0 < b-a <= 15}
    for row in refs+methods+divisors:
        n = sizes.get(row['address'])
        if n:
            row['bytes'] = pe.read(row['address'], n).hex()
        if 'targets' in row:
            row['operands'] = []
            for v in row['targets']:
                raw=pe.read(row['address'], n)
                offset=raw.find(struct.pack('<I',v))
                assert offset>=0,(row,v)
                row['operands'].append(dict(address=row['address']+offset,value=v,offset=v-BASE))
    index = {a:i for i,(a,_) in enumerate(all_ins)}
    calls = [int(a,16) for a in pe.refs(0x494390,True)]
    windows = []
    for a in calls:
        at = index[a]
        windows.append(dict(call=a,instructions=[dict(address=v,instruction=s) for v,s in all_ins[max(0,at-3):at+10]]))
    (OUT/'consumer_windows.json').write_text(json.dumps(windows,indent=2)+'\n')
    summary = dict(exe=str(EXE), sha256=hashlib.sha256(pe.data).hexdigest(),
                   base=BASE, capacity=CAPACITY, references=refs, methods=methods,
                   capacity_literals=divisors,
                   targets={f'{v:08X}':n for v,n in collections.Counter(v for row in refs for v in row['targets']).items()})
    (OUT/'instruction_audit.json').write_text(json.dumps(summary,indent=2)+'\n')
    print(json.dumps(dict(reference_instructions=len(refs),targets=summary['targets'],capacity_literals=divisors),indent=2))


if __name__=='__main__':
    main()
