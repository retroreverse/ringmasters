# RingMasters 5.0 for Worldgroup, DOS and NT, 1998-04-19: HANDOFF (2026-12-23)

**Status: both DLLs byte-identical**, from one source, after full clean rebuilds. Each is the linker's own output.

| | built file | bytes | SHA-256, built and released | `cmp -s` |
|---|---|---|---|---|
| NT | `nt/out/infrm.DLL` | 40,960 | `e3c2baed064f328da35fa44382bd1806d8691f16d99262187b8efc9f6e1dc900` | 0 |
| DOS | `dos/INFRM.DLL` | 49,668 | `e6fe75d72109a65780f40ff9dc8bdad490b219f0439e74b29607e190d9960765` | 0 |

    cd nt  && python3 build.py      # deletes ref/ obj/ out/ .wine/, rebuilds everything, compares; exit 0 = identical
    cd dos && python3 build.py      # deletes build/ ref/ INFRM.DLL, the same
    python3 compare.py              # in either folder: against a fresh extraction, then by section or segment

NT: headers, 5 of 5 sections and all 1,208 relocations equal. DOS: header and NE tables, 8 of 8 segments and all 1,669
relocation records equal.

## Reference

- NT: `INFRM.Z` in `RingMasters 5.0 NT.zip`; the DLL is dated 1998-04-19 13:14:04.
- DOS: `INFRM.ZIP` in `RingMasters 5.0 DOS.zip`; the DLL is dated 1998-04-19 13:14:16.
- Vendor: `INFRM.MDF` names InfiNetwork as the developer. "Elwynor" occurs in neither release.
- Not built: the 4.0 DOS releases (`[63f899]`; `[667587]` and `_Cracks` are cracked copies).

## Files

- `src/INFRM.C`, `src/INFRM.H`: the game, 73 functions, shared by both builds without an `#ifdef`.
- `src/ACTVCODE.C`: the vendor's activation check, 3 functions and their table. **Do not publish or commit it.** The same
  goes for the DLLs, `ref/`, `obj/`, `out/` and `dos/build/` (vendor files).
- `nt/vendor/inc`, `nt/vendor/lib`: Worldgroup headers and import libraries, copied from `../gunfighter-nt`, plus `fsd.h`,
  `fsdbbs.h`, `ain.h`. `nt/tools/iszextract.py`: InstallShield 3 extractor.
- `dos/{prepare,dos,ne}.py`: from `../gunfighter-dos`. The DOS SDK is read where it lies (`SDK` in `prepare.py`).

The message numbers are generated from each archive's own `INFRM.MSG`.

## Toolchain

NT: Borland C++ 5.0, files of 8 August 1996, under Wine; `build.py` checks the hashes.

- `BCC32 -c -w -w-pro -w-sig -w-par -3 -a8 -WM -D_RTLDLL -DGCWINNT -d -K -k- -N- -Ob -Oe -Ot -Ol -Oc -Z -Om`
- `TLINK32 -Tpd -ap -c -m -V3.10`, no `.DEF` file. `ACTVCODE.OBJ` goes through a library, so it follows the C runtime.
- `GALGSBL.LIB` is made by Borland's IMPLIB from the SDK's `GALGSBL.DEF`. That file names no module, so IMPLIB uses the
  file's name; this DLL imports `GALGSBL.dll` in capitals, gunfighter's in lower case.
- libfaketime holds 1998-04-19 13:14:04 (UTC) for the compiler and linker. TimeDateStamp `69c22493` is a DOS date and time.
- Wine prefix `nt/.wine`, `winemenubuilder.exe=d`. A Wine helper reports "Unhandled division by zero" in the logs under
  libfaketime; compiler and linker are not affected.

DOS: Borland C++ 5.01 (BCC, TLINK 7.1) and TASM 4.0 in headless DOSBox Staging, with the Worldgroup 3.00 SDK's own rules:
`-2 -DGCDOS -DGCDOSP -DPACSOFT -P-c -d -DTSC_C -mh! -h -Tt -K -c -Ob -Oe -Os -k- -Ol -Op -g0`. The start-up object is the
workspace's reconstruction `research/dos-gsbl-wg3/src96/c0wgdll.asm`, as in `../gunfighter-dos`. It is the only assembler
file; the module's own source has none.

## Forms that must stay as they are

The two compilers constrain the source together. These look odd or redundant, and changing them breaks a match:

- `round_tick`: the two early `return`s. With nested `else` branches BCC stops with an internal compiler error.
- `count_tick`: the `return` after the technical knockout decides which copy of a shared tail BCC keeps. In
  `module_input` the `else` chain of `AT_FIGHT` does the same.
- `choose_punch`, `choose_location`, `choose_intensity`, `cmd_challenge`: the assignment inside the `if`.
- `finish_match`: `winner_division` copied to `old_division`; the variable `climbed`.
- `init__infrm`: `i` holds the size of the table before it counts.
- The order of local variables. BCC gives out stack slots in that order.

## Oddities of the original, kept

- The editor offers NONE, BLOCKING, DODGING for the favorite defense, but fills in an existing opponent from NONE, DODGING,
  BLOCKING: blocking and dodging trade places on the form.
- `KO1` and `TKO1` print a `LONG` with `%d`; on DOS only its low word is shown.
- The option `NLVBOX` is read and never used.

## Limits

The match proves code and data, not names, comments or layout; the names are ours. Neither DLL was run on a BBS. The
archives were only read. Nothing outside this directory was changed, and nothing was committed.
