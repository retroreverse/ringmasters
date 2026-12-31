"""Write the build inputs of INFRM.DLL (RingMasters 5.0, Worldgroup 3 DOS) into build/: the sources from ../src/,
the staged vendor files, INC.CFG, BUILD.LNK and RUN.BAT.  Nothing is taken from the original DLL."""
from hashlib import sha256
from pathlib import Path
import io, os, shutil, time, zipfile

HERE = Path(__file__).resolve().parent
SRC, OUT, REF = HERE.parent / 'src', HERE / 'build', HERE / 'ref'
DEDOS = Path(os.environ.get('RETRO_WORKSPACE', '.'))
SDK = Path.home().joinpath('agent/wgmod/wg312-recovery/older-cd/dos/unpacked/GALSRC')     # Worldgroup 3.00 DOS SDK
REF_ZIP = Path.home().joinpath('Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/2 Modules/Games/RingMasters/'
               'RingMasters 5.0 DOS.zip')
SHA = 'e6fe75d72109a65780f40ff9dc8bdad490b219f0439e74b29607e190d9960765'
AIN = SDK / 'SRC__SRCDOS2.ZIP/WGSRC/AIN.H'                               # FSD.H includes it
OBJECTS = ['INFRM', 'ACTVCODE']                                    # link order = code segments 2 and 3
DEFS = ['WGSERVER', 'GALGSBL', 'GALME']
# The start-up object of the Worldgroup 3 kit (bc5\lib\c0phdll.obj) is lost; this is the workspace's
# reconstruction of it, with the empty far-data segment that Borland's C0DL.OBJ declares as well.
C0ASM = DEDOS / 'research/dos-gsbl-wg3/src96/c0wgdll.asm'
C0ASM_SHA = 'c587051caa0e38f11fb90a87581c01d3baf27420454e570415761a2f93fed540'
C0OBJ_SHA = '959d1e6cc70f0b7c10cfc3461109d8a2908623a92d3e404bd52ac58fe929f918'
FARORDER = "FARORDER segment word public 'FAR_DATA'\nFARORDER ends\n"
C0ASM_TIME = (2026, 12, 11, 8, 38, 56, 0, 0, -1)                   # TASM stores the file time in the object
# GCRULES.MAK of the SDK, OS=DOS MODEL=P
CFIG = ['-2 -DGCDOS -DGCDOSP -DPACSOFT -P-c -d -DTSC_C -mh! -h -Tt', '-K -c -Ob -Oe -Os -k- -Ol -Op',
        '-w-sus -w-sig -w-pin -w-pro -g0']


def put(name, lines):
    (OUT / name).write_bytes(('\r\n'.join(lines) + '\r\n').encode('ascii'))


def parse_def(src, defined=('GCDOS',)):
    """Resolve the #ifdef blocks of the SDK's .DEF templates (one template serves all systems)."""
    out, live = [], [True]
    for line in src.read_text('cp437').splitlines():
        word = line.split()
        if word[:1] == ['#ifdef']: live.append(live[-1] and word[1] in defined)
        elif word[:1] == ['#ifndef']: live.append(live[-1] and word[1] not in defined)
        elif word[:1] == ['#else']: live[-1] = live[-2] and not live[-1]
        elif word[:1] == ['#endif']: live.pop()
        elif line.startswith('#'): raise ValueError(line)
        elif live[-1]: out.append(line.rstrip())
    assert len(live) == 1
    return out


def reference():
    """A fresh copy of the released DLL (for the comparison) and its message file (for the message numbers)."""
    with zipfile.ZipFile(REF_ZIP) as outer, zipfile.ZipFile(io.BytesIO(outer.read('INFRM.ZIP'))) as inner:
        data, msg = inner.read('INFRM.DLL'), inner.read('INFRM.MSG')
    assert sha256(data).hexdigest() == SHA, 'reference DLL changed'
    REF.mkdir(exist_ok=True)
    (REF / 'INFRM.DLL').write_bytes(data)
    (OUT / 'INFRM.MSG').write_bytes(msg)


def main():
    if OUT.exists(): shutil.rmtree(OUT)
    OUT.mkdir()
    reference()
    for f in SRC.iterdir(): put(f.name, f.read_text('ascii').splitlines())
    for name in DEFS: put(name + '.DEF', parse_def(SDK / f'SRC__DLIBDOS.ZIP/DLIB/{name}.DEF'))
    shutil.copyfile(SDK / 'SRC__DLIBDOS.ZIP/DLIB/NODEF.DEF', OUT / 'NODEF.DEF')
    shutil.copyfile(DEDOS / 'research/dos-ico/toolchain/PHAR312/BC4/LIB/PHAPI.LIB', OUT / 'PHAPI.LIB')
    shutil.copyfile(SDK / 'SRC__TOOLSDOS.ZIP/WGTOOLS/WGSMSX.EXE', OUT / 'WGSMSX.EXE')
    shutil.copyfile(AIN, OUT / 'AIN.H')
    raw = C0ASM.read_bytes(); assert sha256(raw).hexdigest() == C0ASM_SHA
    text = raw.decode('ascii').replace('\r\n', '\n')
    put('C0WGDLL.ASM', text.replace('_TEXT   ends\n', '_TEXT   ends\n' + FARORDER, 1).removesuffix('\n').split('\n'))
    os.utime(OUT / 'C0WGDLL.ASM', (time.mktime(C0ASM_TIME),) * 2)
    put('INC.CFG', CFIG + ['-Is:\\;c:\\;b:\\include;p:\\inc'])
    put('BUILD.LNK', ['C0WGDLL.OBJ P:\\BC4\\LIB\\FPDMY.OBJ +'] + [o + ' +' for o in OBJECTS[:-1]] +
        [OBJECTS[-1], 'INFRM.DLL', 'INFRM.MAP', 'PHAPI WGSERVER GALGSBL GALME B:\\LIB\\MATHH /m /n /s /Twd', 'NODEF.DEF'])
    bat = ['@echo off', 'path b:\\bin;i:\\bin', 'WGSMSX INFRM.MSG nul INFRMMSG.H > MSX.LOG']
    bat += [f'b:\\bin\\bcc @INC.CFG {o}.C > {o}.LOG' for o in OBJECTS]
    bat += [f'b:\\bin\\implib {d}.LIB {d}.DEF >> IMPLIB.LOG' for d in DEFS]
    bat += ['i:\\bin\\tasm /m2 C0WGDLL.ASM > TASM.LOG', 'b:\\bin\\tlink @BUILD.LNK > LINK.LOG',
            'if errorlevel 1 goto failed', 'echo 0 > LINK.RC', 'goto done', ':failed', 'echo 1 > LINK.RC', ':done', 'exit']
    put('RUN.BAT', bat)


if __name__ == '__main__':
    main()
