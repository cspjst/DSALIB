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
