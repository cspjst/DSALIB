# DSALIB notes

Owner: Jeremy; Claude keeps it current at the end of each session. Read `claude/claude-agreement.md` first.

## Handover (24 Dec 2026)

- **The repo:** created by Jeremy on 24 Dec 2026 (220d8f3, "Initial commit"): README.md and LICENSE only. Public on GitHub at https://github.com/cspjst/DSALIB. No build files and no code yet.
- **What it's for (README, Jeremy):** C99 data structures and algorithms for 16-bit DOS on the 8086. Fixed memory layouts that assembly code can use directly, header-only where possible, built with Open Watcom.
- **Trello:** board https://trello.com/b/0HjSy6nQ/dsalib (created by Claude at Jeremy's request, 24 Dec 2026), with the usual lists (Maybe, Backlog, Todo, Doing, Done) and labels (HIGH, MEDIUM, LOW, and DSALIB).
- **First work: a ring buffer** (card https://trello.com/c/3u9F20M8, Todo, HIGH; Jeremy wrote it on the ACTORLIB board, and Claude moved it here):
  - `dsa_ring_t`, the `dsa_` prefix;
  - a queue interface after Java's: offer, peek and poll, returning bool;
  - the card's checklist: `bool offer`, `bool poll`, `bool force`;
  - room later for other collections, sorting and searching.
- **`claude/`** was added on 24 Dec at Jeremy's request: the agreement (now naming eight libraries in every repo), these notes and the historiography.
