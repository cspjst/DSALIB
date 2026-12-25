# DSALIB historiography

Why DSALIB is the way it is: what was considered, what the measurements said, and who decided. Chapters run in date order; times are GMT. Earlier chapters are only changed to correct facts.

DSALIB is the data structures and algorithms member of RETROLIB, C99 under Open Watcom, for the IBM PC, XT and clones.

---

## 1. Founding (24 Dec 2026, reconstruction)

*Reconstructed from the git log, the README and the Trello card; no design discussion of it took place in a Claude session.*

### 1.1 The problem as it appeared
ACTORLIB's planning (ACTORLIB historiography, chapter 3) and the libraries under it each need small collections, and RETROLIB had no general home for them. Jeremy wrote a card on the ACTORLIB board on 24 Dec: "start a new git repo project and Trello board for data structures and algorithms starting with dsa_ring_t".

### 1.2 What was decided, and by whom
Jeremy decided, on the card and in the README of the first commit (220d8f3, 24 Dec 2026, 15:53):
- a library of its own, with the `dsa_` prefix;
- fixed memory layouts that assembly code can use directly, header-only where possible;
- a ring buffer first, with a Java-style queue interface (offer, peek, poll) whose calls return bool; the card's checklist also has force;
- room later for other collections, sorting and searching.

**What it adds up to:** DSALIB begins as a README and one card. Its constraints — layouts fixed for asm, headers where possible — are set before any code.

**Sources:** DSALIB 220d8f3 (README.md); Trello card https://trello.com/c/3u9F20M8; Claude Code session in `~/.claude/projects/-Users-jeremythornton-dosbox-cspjst-ACTORLIB/` (24 Dec 2026), where the board and this folder were set up.

---

## 2. Scaffold and shared conventions (24–25 Dec 2026)

### 2.1 The problem as it appeared
DSALIB had a README and a card but nothing to build with, and there was no written recipe for a RETROLIB repo: the pattern lived only in the seven existing repos. Jeremy: "do we have an md file that tells how to set up a new repo as per the big 8?" — there wasn't one.

### 2.2 What was done, and by whom
- **Scaffold (Claude, at Jeremy's request, 24 Dec):** banner, README template, CMake with `MAKE_LIB` as an `option()`, version files, `main.c`, laid out like MOUSELIB. Jeremy asked for the `@author` headers and "an optimal cmakelists".
- **The setup guide (Claude, at Jeremy's request):** `claude/retrolib-new-repo.md`, written from DSALIB and tested by regenerating DSALIB byte for byte. DSALIB is therefore the reference repo: the guide describes it.
- **The audit (Jeremy asked for it; Claude ran it):** all eight repos brought to the guide; `retrolib-audit.sh`, `transfer.sh` and `vendor.sh` written. Jeremy's decisions: ignore the generated Makefile, one `.gitignore`, the unified description (which replaced the README's first line here), fix all warnings.
- **The C style guide (25 Dec):** Claude drafted `retrolib-c-style.md` from Jeremy's code. Jeremy decided `if (` with a space and `f()` for empty parameter lists, asked for legacy names and guards to be fixed, and signed it off. DSALIB's code was written to it from the start.

**What it adds up to:** DSALIB begins as the cleanest member of the family: the setup guide is written from it and the style guide applies to it before its first line of real code. The ring buffer is the first test of both.

**Sources:** Claude Code session in `~/.claude/projects/-Users-jeremythornton-dosbox-cspjst-ACTORLIB/` (24–25 Dec 2026); DSALIB 648cdf0, b42a7c6; `claude/retrolib-new-repo.md`, `claude/retrolib-c-style.md`.
