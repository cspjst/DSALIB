# DSALIB notes

Owner: Jeremy; Claude keeps it current at the end of each session. Read `claude/claude-agreement.md` first.

## Start here (handover, 25 Dec 2026)

**State:** scaffolded, building, no data structures yet. All committed and pushed (b42a7c6). Version 0.0.0; no release yet (nothing vendors DSALIB).

**Next: the ring buffer**, card https://trello.com/c/3u9F20M8 (DSALIB board, Todo, HIGH). Jeremy's spec, from the card:
- `dsa_ring_t`, a queue after Java's: offer, peek, poll, each returning `bool`;
- the card's checklist: `bool offer`, `bool poll`, `bool force` (force: offer that overwrites the oldest when full — Claude's reading, not yet confirmed);
- fixed memory layout that asm can use directly, header-only where possible (README).

**Open questions for Jeremy before code** (Claude's list; nothing decided):
1. Element type: bytes only, fixed-size elements (size in the struct), or a macro that stamps out a typed ring?
2. Capacity: power of two, so the index wraps with a mask (cheap on the 8086), or any size?
3. Storage: caller-supplied buffer (no malloc, suits asm and ISRs) or `dsa_ring_new` / `_free`?
4. Full and empty: count field, or one slot left empty?
5. Interrupt use (e.g. a keyboard or mouse ISR producer): does one side need to be safe without CLI?

**How to work here:**
- Code follows `claude/retrolib-c-style.md` (signed off 25 Dec): `dsa_` prefix on everything, `if (`, `f()`, `type* p`, no tabs, guards named after the file, `#pragma pack(1)` layouts with offset comments.
- Build: `cd src && ./cmk.sh && ./bld.sh` → `bin/TEST.exe`. src/ is on the include path: `#include "DSA/dsa_ring.h"`. Header-only parts need no CMake entry; `DSA/*.c` is compiled automatically.
- Tests: `src/TEST/test_ring.c`, called from `main.c` (the convention in the style guide, section 10). Run headless in DOSBox-X for logic; nothing here is timing-sensitive.
- Release: `./transfer.sh` when another library first needs DSALIB; consumers then `./vendor.sh DSA`.
- Check: `claude/retrolib-audit.sh --build` (also in the cspjst root) must print ok for all eight.
- Edit README.md.in, never README.md (it is generated).

## Audit (24 Dec 2026)

Audit against `claude/retrolib-new-repo.md` (Claude, at Jeremy's request, 24 Dec 2026); committed 25 Dec.
- Builds with no warnings.
- Jeremy's decisions on the audit (24 Dec): ignore the generated Makefile everywhere, one standard .gitignore, tidy up (except *.old), bump CGALIB, fix the warnings, the unified description in DSALIB, and the guide and audit script referenced from the agreement. `claude/retrolib-audit.sh --github --build` now prints ok for all eight repos.
- README description now the unified one, as on GitHub (Jeremy)
- `transfer.sh` and `vendor.sh` (Claude, at Jeremy's request, 24 Dec), identical in every repo: transfer.sh releases the library to lib/ and include/ from its own MAKE_LIB=ON build, refusing on any warning; vendor.sh copies a sibling's release in and updates the README table. Tested end to end in a scratch copy of all eight repos. DSALIB has no release yet (nothing vendors it).
- Style fixes to the draft C style guide (DSALIB/claude/retrolib-c-style.md, Jeremy's decisions of 25 Dec), across all eight repos: 200 `if(` / `for(` / `while(` / `switch(` to `if (`, 19 `f(void)` to `f()`, 2 `void *p` to `void* p`, tabs expanded (465 lines, tab stop 4), one `} else {` joined. Machine code checked identical before and after for every changed file that builds, apart from assert line numbers in DOSLIB's test. The audit now checks these rules.
- Releases and style guide (25 Dec): BIOSLIB 0.9.1, DOSLIB 0.8.5, ENVLIB 0.0.2 and MEMLIB 0.6.2 re-released with transfer.sh at Jeremy's request, and every consumer re-vendored from them (ENV←BIOS, MEM←DOS, CGA/MOUSE/ACTOR←BIOS+ENV), so vendored copies carry the renamed names. `retrolib-c-style.md` signed off by Jeremy and copied to every claude/ folder and the cspjst root; the agreement, setup guide and CLAUDE.md point to it, and the audit checks it is identical everywhere. The audit's vendored check now compares the files and the .lib, not only the version string.

## History of the setup (24 Dec 2026)

- **The repo:** created by Jeremy on 24 Dec 2026 (220d8f3, "Initial commit"): README.md and LICENSE only. Public on GitHub at https://github.com/cspjst/DSALIB.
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
