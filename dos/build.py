"""Clean build of INFRM.DLL (RingMasters 5.0, Worldgroup 3 DOS, 1998-04-19), then the comparison with the original.

    python3 build.py        # exit 0 only if the DLL is byte-identical

Deletes build/, ref/ and INFRM.DLL, stages everything again (prepare.py), then in headless DOSBox Staging: WGSMSX,
BCC, IMPLIB, TASM (start-up object), TLINK.  TLINK's output is the DLL; nothing is changed after the link."""
import shutil, subprocess, sys
from hashlib import sha256
from pathlib import Path
sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
import dos, prepare

HERE, OUT = prepare.HERE, prepare.OUT
TOOLS = {
    dos.MOUNTS['b'] / 'BIN/BCC.EXE': '538956c320d6835f',
    dos.MOUNTS['b'] / 'BIN/TLINK.EXE': '56119244595b4568',
    dos.MOUNTS['b'] / 'LIB/MATHH.LIB': '147253ccf4a88be1',
    dos.MOUNTS['i'] / 'BIN/TASM.EXE': '30b5dd70bb8d9770',
    dos.MOUNTS['p'] / 'BC4/LIB/FPDMY.OBJ': 'a06d4598b3090723',
    dos.MOUNTS['p'] / 'BC4/LIB/PHAPI.LIB': '9a3858381611d55b',
}


def main():
    digest = lambda p: sha256(p.read_bytes()).hexdigest()
    for tool, sha in TOOLS.items():
        assert digest(tool).startswith(sha), f'{tool} is not the expected file'
    dll = HERE / 'INFRM.DLL'
    dll.unlink(missing_ok=True)
    for d in (OUT, prepare.REF): shutil.rmtree(d, ignore_errors=True)
    prepare.main()
    rc = dos.run(OUT, 'RUN.BAT', 600)
    for d in OUT.glob('xdg-*'): shutil.rmtree(d)
    read = lambda n: next((p.read_text('cp437') for p in OUT.iterdir() if p.name.upper() == n), '')
    bad = 0
    for o in prepare.OBJECTS:
        lines = read(o + '.LOG').splitlines()
        errors = [l for l in lines if l.startswith(('Error', 'Fatal'))]
        warnings = [l for l in lines if l.startswith('Warning')]
        made = any(p.name.upper() == o + '.OBJ' for p in OUT.iterdir())
        bad += bool(errors or not made)
        print(f'{o}: {len(errors)} errors, {len(warnings)} warnings, object {"made" if made else "MISSING"}')
        for l in errors + warnings: print('   ', l)
    c0 = OUT / 'C0WGDLL.OBJ'
    if not c0.exists() or digest(c0) != prepare.C0OBJ_SHA: bad += 1; print('C0WGDLL.OBJ is not the expected object')
    code = read('LINK.RC').strip() or '?'
    print(f'DOSBox exit {rc}; TLINK exit {code}')
    if bad or rc or code != '0' or not (OUT / 'INFRM.DLL').exists():
        print(read('LINK.LOG')); return 1
    shutil.copyfile(OUT / 'INFRM.DLL', dll)
    return subprocess.run([sys.executable, '-B', str(HERE / 'compare.py')]).returncode


if __name__ == '__main__':
    sys.exit(main())
