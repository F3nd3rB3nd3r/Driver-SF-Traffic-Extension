"""Inspect the existing R11 PE/contracts and parser fixtures; no native/game run."""
import hashlib,json,re,struct,subprocess,tempfile
from pathlib import Path
from static_streaming_audit import PE,DUMPBIN
from analyze_generic_limits_log import analyze
from test_generic_limits_log import run as parser_regressions

ROOT=Path(__file__).resolve().parents[1]
OUT=ROOT/'analysis/uid_table_r11_2026-11-20'
ASI=ROOT/'build/v29s_usercap_r11/DriverSF_Unlimiter_USERCAP_R11.asi'


def digest(path):return hashlib.sha256(path.read_bytes()).hexdigest()


def main():
    fixture=json.loads((OUT/'fixture_manifest.json').read_text())
    assert fixture['result']=='passed' and fixture['processes']==26
    for name,expected in fixture['dependencies'].items():assert digest(ROOT/name)==expected,name
    for name,expected in fixture['binaries'].items():assert digest(ROOT/'build/uid_r11_fixtures'/(name+'.exe'))==expected,name
    pe=PE(ASI);native=PE(Path(r'E:\Games\Driver San Francisco SS Test\Driver.exe'))
    assert struct.unpack_from('<H',pe.data,pe.pe+4)[0]==0x14c
    symbols={m[1]:int(m[2],16) for line in ASI.with_suffix('.map').read_text().splitlines() if (m:=re.match(r'\s+\w{4}:\w{8}\s+(\S+)\s+([0-9A-Fa-f]{8})',line))}
    def address(prefix):return next(v for k,v in symbols.items() if k.startswith(prefix))
    def body(a):return pe.read(a,min(v for v in symbols.values() if v>a)-a)
    def resolve(a):
        for _ in range(8):
            code=pe.read(a,5)
            if code[0]!=0xE9:return a
            a=(a+5+struct.unpack_from('<i',code,1)[0])&0xffffffff
        raise AssertionError('jump chain')
    assert struct.unpack('<I',pe.read(address('?g_uidEntries@'),4))[0]==340000
    plan=json.loads((OUT/'patch_plan.json').read_text())
    kinds=['UidBase','UidHigh','UidRefs','UidCount','UidBuckets','UidLast','UidLastLink','UidLastBucket','UidHead','UidLinks','UidCapacity','UidRefOffset','UidBackLinks']
    expected=sorted(plan,key=lambda r:r['address']);table=address('?kUidPatches@')
    assert len(expected)==128
    for i,row in enumerate(expected):
        at,n,offset,kind=struct.unpack('<4I',pe.read(table+i*28,16))
        assert (at,offset,kinds[kind])==(row['address'],row['offset'],row['kind'])
        assert pe.read(table+i*28+16,n)==native.read(at,n)==bytes.fromhex(row['bytes'])
    hooks=address('?kUidHooks@')
    sites=[]
    for i,expected_at in enumerate([0x494300,0x494390,0x4943B4,0x494412,0x494450,0x494350,0x494370]):
        at,n,bridge=struct.unpack('<3I',pe.read(hooks+i*12,12));assert at==expected_at and 5<=n<=12
        code=body(resolve(bridge))
        for pattern in ['9c60','0fae0424','0fae0c24','fc','8be5619d','ff25']:assert bytes.fromhex(pattern) in code,(hex(at),pattern)
        sites.append(dict(address=f'{at:08X}',length=n,native_bytes=native.read(at,n).hex(),preserve_gp_flags_fx=True))
    for token in [b'DSFV29s_usercap_r11_',b'DSFV29s_UID_START',b'DSFV29s_UID_STATUS',b'DSFV29s_UID_BOUNDARY',b'DSFV29s_UID_FATAL',b'UidEntries',b'uidTableLayout',b'freeHeadInvalid',b'capacityExhausted',b'nativeNotCold']:
        assert token in pe.data,token
    imports=subprocess.run([str(DUMPBIN),'/nologo','/imports',str(ASI)],capture_output=True,text=True,check=True).stdout
    (OUT/'imports.txt').write_text(imports)
    libraries=re.findall(r'^\s+([\w.-]+\.dll)\s*$',imports,re.M|re.I)
    assert {s.lower() for s in libraries}=={'kernel32.dll','psapi.dll'},libraries
    # Verify the audit's complete set of actual address operands, including the
    # three direct high-DWORD reads missed by a base-only reference search.
    audit=json.loads((OUT/'instruction_audit.json').read_text())
    actual={o['address'] for r in audit['references'] for o in r['operands'] if o['value'] in [0xFEE178,0xFEE17C,0x113A1F8]}
    assert actual=={r['address']+r['offset'] for r in plan if r['kind'] in kinds[:3]} and len(actual)==87
    fixtures=json.loads((OUT/'fixtures.json').read_text())
    parent=next(r['stdout'] for r in fixtures if r.get('args')==['parent'])
    healthy=next(r['stdout'] for r in fixtures if r.get('args')==[] and 'UID_PASS' in r['stdout'])
    status=next(line for line in healthy.splitlines() if line.startswith('DSFV29s_UID_STATUS'))
    with tempfile.TemporaryDirectory(prefix='dsf_uid_parser_') as t:
        path=Path(t)/'DSFV29s_usercap_r11_fixture.log';path.write_text(parent+status+'\n')
        result=analyze(path);assert result['checks']['uid_start'] and result['checks']['uid_status']
        assert not result['recorded_integrity_pass'] # cold-startup fixture is not gameplay
        for before,after,key in [('capacity=340000','capacity=84999','uid_start'),('operandPatches=128','operandPatches=127','uid_start'),('failures=0','failures=1','uid_status')]:
            path.write_text((parent+status+'\n').replace(before,after));assert not analyze(path)['checks'][key],key
        path.write_text(parent);assert not analyze(path)['checks']['uid_status']
    assert parser_regressions()['result']=='passed'
    r10=analyze(ROOT/'config/DSFV29s_usercap_r10_41664.log')
    assert {k for k,v in r10['checks'].items() if not v}=={'audio_setup','logging_full_trace'}
    r10_asi=ROOT/'dist/USERCAP_R10/DriverSF_Unlimiter_USERCAP_R10.asi'
    assert digest(r10_asi)=='11df34ddf0700f9032f5f75d7e8e71547c366d89b6b7384ce853ac63b96825f9'
    result=dict(result='passed',asi=str(ASI.relative_to(ROOT)),bytes=ASI.stat().st_size,sha256=digest(ASI),fixture_processes=26,
                uid_default=340000,operand_patches=128,address_operands=87,hooks=sites,imports=libraries,
                parser_negative_cases=4,legacy_parser_negative_cases=13,r10_unchanged=True,live_gameplay=False,installed=False)
    (OUT/'build_verification.json').write_text(json.dumps(result,indent=2)+'\n')
    print(json.dumps({k:v for k,v in result.items() if k!='hooks'},indent=2))


if __name__=='__main__':main()
