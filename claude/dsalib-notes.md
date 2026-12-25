# DSALIB notes

Owner: Jeremy; Claude keeps it current at the end of each session. Read `claude/claude-agreement.md` first.

## Audit (24 Dec 2026)

Audit against `claude/retrolib-new-repo.md` (Claude, at Jeremy's request, 24 Dec 2026); uncommitted until Jeremy reviews it.
- passes every check except one: the README's first line is Jeremy's own text, not the GitHub description (left for Jeremy)
- Builds with no warnings.
- Jeremy's decisions on the audit (24 Dec): ignore the generated Makefile everywhere, one standard .gitignore, tidy up (except *.old), bump CGALIB, fix the warnings, the unified description in DSALIB, and the guide and audit script referenced from the agreement. `claude/retrolib-audit.sh --github --build` now prints ok for all eight repos.
- README description now the unified one, as on GitHub (Jeremy)
- `transfer.sh` and `vendor.sh` (Claude, at Jeremy's request, 24 Dec), identical in every repo: transfer.sh releases the library to lib/ and include/ from its own MAKE_LIB=ON build, refusing on any warning; vendor.sh copies a sibling's release in and updates the README table. Tested end to end in a scratch copy of all eight repos. DSALIB has no release yet (nothing vendors it).
- Style fixes to the draft C style guide (DSALIB/claude/retrolib-c-style.md, Jeremy's decisions of 25 Dec), across all eight repos: 200 `if(` / `for(` / `while(` / `switch(` to `if (`, 19 `f(void)` to `f()`, 2 `void *p` to `void* p`, tabs expanded (465 lines, tab stop 4), one `} else {` joined. Machine code checked identical before and after for every changed file that builds, apart from assert line numbers in DOSLIB's test. The audit now checks these rules.
- Releases and style guide (25 Dec): BIOSLIB 0.9.1, DOSLIB 0.8.5, ENVLIB 0.0.2 and MEMLIB 0.6.2 re-released with transfer.sh at Jeremy's request, and every consumer re-vendored from them (ENV←BIOS, MEM←DOS, CGA/MOUSE/ACTOR←BIOS+ENV), so vendored copies carry the renamed names. `retrolib-c-style.md` signed off by Jeremy and copied to every claude/ folder and the cspjst root; the agreement, setup guide and CLAUDE.md point to it, and the audit checks it is identical everywhere. The audit's vendored check now compares the files and the .lib, not only the version string.

## Handover (24 Dec 2026)

- **The repo:** created by Jeremy on 24 Dec 2026 (220d8f3, "Initial commit"): README.md and LICENSE only. Public on GitHub at https://github.com/cspjst/DSALIB. No build files and no code yet.
- **What it's for (README, Jeremy):** C99 data structures and algorithms for 16-bit DOS on the 8086. Fixed memory layouts that assembly code can use directly, header-only where possible, built with Open Watcom.
- **Trello:** board https://trello.com/b/0HjSy6nQ/dsalib (created by Claude at Jeremy's request, 24 Dec 2026), with the usual lists (Maybe, Backlog, Todo, Doing, Done) and labels (HIGH, MEDIUM, LOW, and DSALIB).
- **First work: a ring buffer** (card https://trello.com/c/3u9F20M8, Todo, HIGH; Jeremy wrote it on the ACTORLIB board, and Claude moved it here):
  - `dsa_ring_t`, the `dsa_` prefix;
  - a queue interface after Java's: offer, peek and poll, returning bool;
  - the card's checklist: `bool offer`, `bool poll`, `bool force`;
  - room later for other collections, sorting and searching.
- **Banner, versioning and build (Claude, at Jeremy's request, 24 Dec):** laid out like MOUSELIB.
  - README.md.in has the ANSI Shadow banner, using the siblings' letters, and CMake generates README.md from it, so edit README.md.in. It keeps Jeremy's first README text.
  - src/CMakeLists.txt is DSALIB 0.0.0, with the sibling flags and no dependencies. Unlike the siblings, `MAKE_LIB` is an `option()`, default OFF: `cmake -D MAKE_LIB=ON` builds DSA.lib without editing the file. src/ is on the include path, so tests include "DSA/dsa_*.h". Header-only parts need no CMake entry. It also configures src/DSA/dsa_version.h from dsa_version.h.in. dsa_version.c has `dsa_version()` (0xMMmm) and `dsa_version_string()`.
  - cmk.sh, bld.sh and .gitignore are copied from MOUSELIB and ACTORLIB. bin/ holds the Makefile and TEST.exe, tracked as in the siblings.
  - src/main.c prints "DSALIB! v 0.0.0", and returns 1 if the header and library versions differ. It runs in headless DOSBox-X: exit 0. DSA.lib builds with `MAKE_LIB` on (checked in scratch).
- **`claude/retrolib-new-repo.md` (Claude, at Jeremy's request, 24 Dec):** how to set up a new RETROLIB repo, written from DSALIB's setup. Its scaffold script rebuilds DSALIB's files byte for byte. Copies are in all eight `claude/` folders and the `cspjst` root; keep them identical.
- **GitHub (24 Dec):** the description now follows the siblings' "C99/8086 library ..." pattern. Topics were added to all eight repos: c99, dos, 8086, ibm-pc, open-watcom, retrocomputing, plus a few for each repo. Here: data-structures, algorithms, ring-buffer.
- **`claude/`** was added on 24 Dec at Jeremy's request: the agreement (now naming eight libraries in every repo), these notes and the historiography.
