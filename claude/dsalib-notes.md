# DSALIB notes

Owner: Jeremy; Claude keeps it current at the end of each session. Read `claude/claude-agreement.md` first.

## Start here (handover, 31 Dec 2026)

**State:** three header-only collections, each with a demo, all committed and pushed. Version 0.2.5 is released (c0a306a) and vendored by ACTORLIB (38c3f1f), whose `actor_component_array_t` is declared to suit the dynamic array. 0.2.0 renamed 0.1.0's `append` to `push_back`. 0.2.2 dropped 0.2.0's `free_pointees`, and since 0.2.3 the dynamic array grows by `DSA_DYNAMIC_ARRAY_GROW`, x 1.5 where it was x 2. 0.2.4 renamed the initialisers `DSA_ARRAY` and `DSA_RING` to `dsa_array_make` and `dsa_ring_make`. 0.2.5 renamed the `values` field, to `at` in the arrays and `slots` in the ring, and dropped `get` and `put`. The ring buffer and dynamic array cards are in Done.

**Next: Jeremy picks.** Two cards, neither decided:
- **Generic algorithms** (Backlog, https://trello.com/c/XscKxhWW): `dsa_shuffle` and `dsa_swap` for both arrays. The draft is on the card, tested in scratch, not in the repo.
- **Hash table** (Maybe, https://trello.com/c/edlE5px8): musing only. The aim, a sketch and two open questions are on the card.

| Header | Storage | Start with | Macros |
|---|---|---|---|
| `dsa_array.h` | caller's buffer, fixed | `dsa_array_make(buf)` | `dsa_array_` `push_back`, `back`, `pop_back`, `find`, `erase`, `erase_unordered`, `clear`, `for_each` |
| `dsa_dynamic_array.h` | heap, 64 then x 1.5 | `{0}` | `dsa_dynamic_array_` and the same eight, plus `free` |
| `dsa_ring.h` | caller's buffer, power of 2 | `dsa_ring_make(buf)` | `dsa_ring_` `offer`, `peek`, `poll` |

- Return `bool`, with any value through an `out` pointer: `back`, `pop_back`, `erase`, `erase_unordered`, the ring's three, and the fixed array's `push_back`. The dynamic `push_back` asserts if realloc fails.
- Both arrays' elements are the field `at`, so callers read and write `arr.at[i]`, unchecked. It was `values` up to 0.2.4, with `get` and `put` macros. The ring's elements are `slots`, also `values` up to 0.2.4: a slot is a place in the buffer, not in the queue, so leave them to the macros.
- **`erase` and `erase_unordered`, from 0.3.0** (Jeremy, 31 Dec), replace `remove`, which was only the unordered one. Named after C++: `erase` keeps the order, as `vector::erase`, moving the rest down with `memmove`, O(n). `erase_unordered` moves the last element into the gap, O(1): the swap and pop, EASTL's `erase_unsorted`. Jeremy chose these names over Rust's `remove` / `swap_remove`, because DSALIB already follows `vector`. Inside a `for_each` either one skips an element, so loop down by index.
- **`find` and `erase` are inline helpers, from 0.4.0** (Jeremy, 31 Dec). `find` (first in 0.3.1, as a statement that left the index in a variable) now returns the index of the first match, or `arr.size` if there is none, as C++'s `find` returns `end()`, so it chains: `erase(arr, find(arr, x))`. Behind the macros are `static inline` helpers in `dsa_bytes.h`: `dsa_find_bytes`, `dsa_erase_bytes` and `dsa_erase_unordered_bytes`. The macros pass them the elements, the count and `sizeof` one element, so the library stays header only and element-type free, and `i` is evaluated once. Costs, Claude's: `val` must be a variable, since the macro takes its address (C99 has no `typeof` to make a temporary); comparison is byte for byte with `memcmp`, so numbers and pointers, and structs only without padding; and about 15 more instructions per element than an inline `!=`. `erase_unordered` went the same way the same day (Jeremy: "helper unordered too"), as `dsa_erase_unordered_bytes`, so it chains too.
- **The dynamic array's first capacity is 64 from 0.2.6** (Jeremy, 31 Dec), down from 256: an actor composite's first child cost 1 KB of far pointers. 0.2.6 wasn't released on its own; it went out as part of 0.3.0.
- An array of pointers is freed in two lines: `for_each(void*, p, arr) free(*p);` then `free(arr)`. Jeremy dropped `free_pointees` (31 Dec), which hid the second.

**Not done:**
- The audit reports "has a demo but no ## Gallery in README.md.in".
- Nothing has been run on 86Box or the XT.

**How the collections are written** (Jeremy's style, 30 Dec; copy it for the next one):
- A collection is any struct with the named fields; the macros work on any such struct, whatever the element type. The header declares a few basic examples.
- The caller supplies the storage: `static char buf[8]; static dsa_char_ring_t r = dsa_ring_make(buf);`. `buf` must be static: Open Watcom rejects an automatic array's address in an initialiser under `-za99` (E1054). They are brace initialisers, so they work only in a declaration: a `make` that returned the struct would need a compound literal, which Open Watcom does not support.
- Macros take the struct, not a pointer (`*p` works), and are expressions where they can be. The struct argument is evaluated more than once.
- Array names follow C++'s vector (`push_back`, `back`, `pop_back`); the ring's follow Java's queue.
- Index checks are written `(i) < (arr).size ? ... : false`: the other way round, a constant 0 index gets W136 from Open Watcom, and `transfer.sh` refuses any warning.
- Ring: `head` and `tail` run free and are masked on use, so no slot is wasted. `dsa_isr_char_ring_t` has volatile elements and indexes, for one side offering and the other polling without CLI.
- Comments: fields as a `+` list in the file block, `@note` and `@warn` tags, a `/** */` block above each macro, none on the struct fields.
- `force`, from the ring card's checklist, is deprecated (Jeremy, 30 Dec): the ring is offer, peek and poll.
- Struct offsets and `#pragma pack` were raised for `dsa_array.h` and Jeremy ruled them not relevant.

**How to work here:**
- Code follows `claude/retrolib-c-style.md` (signed off 25 Dec).
- Build: `cd src && ./cmk.sh && ./bld.sh` → `bin/TEST.exe`, which runs the three demos. src/ is on the include path. Header-only parts need no CMake entry; `DSA/*.c`, `DEMO/*.c` and `TEST/*.c` are compiled automatically, so a demo committed without its header breaks a fresh clone.
- Demos are Claude's (`src/DEMO/`). There are no tests in `src/TEST/`; Jeremy asked for demos, not tests.
- Headless DOSBox-X: Jeremy's config already mounts C: as `~/dosbox`, so mount the scratch folder on another letter (R:), or output lands in `~/dosbox`.
- Release: `src/transfer.sh`, then `src/vendor.sh DSA` in each consumer (ACTORLIB so far).
- Check: `claude/retrolib-audit.sh --build` (also in the cspjst root).
- Edit README.md.in, never README.md (it is generated by cmk.sh).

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
