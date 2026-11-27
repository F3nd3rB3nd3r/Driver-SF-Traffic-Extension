"""R11 isolated native UID-table/storage tests; no game entry point or ASI load."""
import hashlib,json,re
from pathlib import Path
import subprocess
import xml.etree.ElementTree as ET
from static_streaming_audit import DUMPBIN
from verify_replay_read1m import sdk_lib

ROOT=Path(__file__).resolve().parents[1]
BUILD=ROOT/'build/uid_r11_fixtures'
OUT=ROOT/'analysis/uid_table_r11_2026-11-20'


def main():
    BUILD.mkdir(exist_ok=True);OUT.mkdir(exist_ok=True)
    project=ET.parse(ROOT/'DriverSF_V29s_ARENA_REUSE.vcxproj')
    defines=[v for v in project.find('.//{*}PreprocessorDefinitions').text.split(';') if not v.startswith('%')]
    lib=sdk_lib()
    cmd=[str(DUMPBIN.with_name('cl.exe')),'/nologo','/O2','/Oi-','/GS-','/GR-','/Zl','/EHs-c-','/std:c++17','/W4']
    cmd+=['/D'+v for v in defines]
    cmd+=['/Fo'+str(BUILD/'uid.obj'),str(ROOT/'tests/UidTableTest.cpp'),'/link','/NODEFAULTLIB','/ENTRY:UidTestMain','/SUBSYSTEM:CONSOLE','/MACHINE:X86','/BASE:0x50000000','/DYNAMICBASE:NO','/STACK:0x100000','/OUT:'+str(BUILD/'uid.exe'),str(lib),str(lib.with_name('psapi.lib'))]
    build=subprocess.run(cmd,cwd=BUILD,capture_output=True,text=True)
    (OUT/'fixture_build.log').write_text(build.stdout+build.stderr)
    assert build.returncode==0,build.stdout+build.stderr
    # Build current inherited fixtures into a separate directory; never replace
    # R10's retained executables or output-selection evidence.
    for program,source,entry in [('logging','LoggingPolicyTest.cpp','LoggingTestMain'),('trace','AudioSetupTraceTest.cpp','AudioSetupTestMain'),('wide','WideLimitsTest.cpp','WideTestMain')]:
        command=[str(DUMPBIN.with_name('cl.exe')),'/nologo','/O2','/Oi-','/GS-','/GR-','/Zl','/EHs-c-','/std:c++17','/W4']+['/D'+v for v in defines]
        command+=['/Fo'+str(BUILD/(program+'.obj')),str(ROOT/'tests'/source),'/link','/NODEFAULTLIB','/ENTRY:'+entry,'/SUBSYSTEM:CONSOLE','/MACHINE:X86','/BASE:0x50000000','/DYNAMICBASE:NO','/STACK:0x100000','/OUT:'+str(BUILD/(program+'.exe')),str(lib),str(lib.with_name('psapi.lib'))]
        built=subprocess.run(command,cwd=BUILD,capture_output=True,text=True);(OUT/(program+'_build.log')).write_text(built.stdout+built.stderr)
        assert built.returncode==0,built.stdout+built.stderr
    runs=[]
    cases=[[],['initialized'],['parent'],['full'],['stock','full'],['active'],['root'],['signature'],['badhead'],['badlink'],['badbucket'],['guard']]
    for args in cases:
        run=subprocess.run([str(BUILD/'uid.exe'),*args],cwd=ROOT,capture_output=True,text=True,timeout=60)
        row=dict(args=args,exit=run.returncode,stdout=run.stdout,stderr=run.stderr);runs.append(row)
        (OUT/'fixtures.json').write_text(json.dumps(runs,indent=2)+'\n')
        print(dict(args=args,exit=run.returncode,last=run.stdout.splitlines()[-3:]),flush=True)
        assert run.returncode==0,row
    for program,args in [('logging',[]),('trace',[])]+[('wide',[str(n)]) for n in [18,150,255,256,280,320,500,700,1000]]+[('wide',[str(n),'startup','profile'+str(n)]) for n in [150,280,320]]:
        run=subprocess.run([str(BUILD/(program+'.exe')),*args],cwd=ROOT,capture_output=True,text=True,timeout=60)
        row=dict(program=program,args=args,exit=run.returncode,stdout=run.stdout,stderr=run.stderr);runs.append(row)
        (OUT/'fixtures.json').write_text(json.dumps(runs,indent=2)+'\n')
        print(dict(program=program,args=args,exit=run.returncode,last=run.stdout.splitlines()[-1:]),flush=True)
        assert run.returncode==0,row
    dependencies={}
    def visit(path):
        path=path.resolve();name=str(path.relative_to(ROOT))
        if name in dependencies:return
        dependencies[name]=hashlib.sha256(path.read_bytes()).hexdigest()
        for child in re.findall(r'^\s*#include "([^"]+)"',path.read_text(),re.M):visit(path.parent/child)
    for name in ['UidTableTest.cpp','LoggingPolicyTest.cpp','AudioSetupTraceTest.cpp']:visit(ROOT/'tests'/name)
    for path in [Path(__file__),ROOT/'DriverSF_V29s_ARENA_REUSE.vcxproj',ROOT/'scripts/analyze_generic_limits_log.py',ROOT/'dist/USERCAP_R11/DriverSF_Unlimiter.ini']:
        dependencies[str(path.relative_to(ROOT))]=hashlib.sha256(path.read_bytes()).hexdigest()
    manifest=dict(result='passed',processes=len(runs),dependencies=dependencies,
                  binaries={name:hashlib.sha256((BUILD/(name+'.exe')).read_bytes()).hexdigest() for name in ['uid','logging','trace','wide']},
                  scope='Isolated copied native routines, helpers/consumers and combined cold startup; no game entry point or ASI loading')
    (OUT/'fixture_manifest.json').write_text(json.dumps(manifest,indent=2)+'\n')
    print('UID and inherited fixture processes passed:',len(runs))


if __name__=='__main__':
    main()
