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

---

## 3. The first collections: arrays and the ring (30 Dec 2026)

### 3.1 The problem as it appeared
The ring buffer was next, with five questions open since 25 Dec: element type, capacity, storage, full and empty, and interrupt use. Jeremy instead began with a growable array, `dsa_array.h`, and once it was done asked for the ring from it: "so you see how i do C collections show me dsa_ring offer peek poll same style". The array's shape settled the first question, and the others were settled in the draft.

### 3.2 The array on the heap
- **The design (Jeremy):** three plain structs (`char`, `int`, `void*`) with values, size and capacity, and one append macro for all of them, which doubles the capacity through `realloc`.
- **Review (Claude):** a failed `realloc` lost the block and then wrote through NULL, and the byte count wraps in a 16-bit `size_t`. Jeremy chose an assert for the first and an `@warn` for the second. Offsets and struct packing: "not relevant".

### 3.3 The ring
- **Drafted by Claude at Jeremy's request**, in the array's style; Jeremy accepted it and set the comment style.
- **Expressions, not `do while`,** so that offer, peek and poll can return `bool` as the card asks.
- **Fixed capacity on the caller's storage:** a ring that grew would never be full, so offer could never return false.
- **Free-running head and tail, masked on use:** no slot left empty and no count field. The price is a power of 2 capacity.
- **Interrupts:** Jeremy asked for a volatile `isr_` example. With one side offering and the other polling, each writes only its own index. The disassembly shows the element copied first and the index then moved by a single `inc word ptr`, so no CLI is needed.
- **What it showed (DOSBox-X):** with INT 1Ch offering a letter a tick to a ring of 8, ten were polled as they arrived; after a stall eight were waiting in order and three had been refused.

### 3.4 The array splits in two
Seeing the ring's static storage in the demo, Jeremy preferred it: "i prefer how ring static char tick_buf[8]; static dsa_isr_char_ring_t ticks = {tick_buf, 0, 0, 8}; change array to that style". Claude first replaced the heap array; Jeremy had meant to keep it, renamed. So `dsa_array.h` became the fixed array, whose append returns `bool`, and the heap version became `dsa_dynamic_array.h`.

### 3.5 Dropped, and left open
`force`, from the card's checklist, was never written, and Jeremy deprecated it at the end of the session: the ring is offer, peek and poll. Nothing has run on 86Box or a real XT.

**What it adds up to:** DSALIB has a pattern for its collections: any struct with the right fields, storage from the caller, and expression macros returning `bool`. The heap is the named exception, "dynamic".

**Sources:** Claude Code session in `~/.claude/projects/-Users-jeremythornton-dosbox-cspjst-DSALIB/` (30 Dec 2026); DSALIB 858fbdf, c13278e, 841819a, caf3376, 7feb7fc, 7074b1b, 1659788; Trello cards https://trello.com/c/3u9F20M8 and https://trello.com/c/RuP51SPW.

---

## 4. The arrays filled out (30–31 Dec 2026)

### 4.1 The problem as it appeared
The arrays could be appended to and nothing else: the caller freed `values` by hand, and looped and popped through the fields. After the 0.1.0 release Jeremy asked for a free for the dynamic array, and the rest followed from it.

### 4.2 Freeing what the elements point to
- **The question (Jeremy):** "is there a way to call and interface function that does nothing by default but can be over ridden for pointers to things?"
- **The answer (Claude):** two macros. `free` does nothing extra; the second takes the function to call on each element. A function pointer in the struct was the alternative: it would add a field to every array, and `{0}` would need a NULL check. The price of the macro is that the array doesn't remember its function, so whoever frees it must name the right one.
- **The names:** Claude's `free_each` and `release` became `free_pointees` and `free_pointee`. Jeremy wanted "something with free in it also that relates to its pointee".
- **Then a loop (31 Dec, 0.2.1):** once `for_each` existed, Jeremy asked that `free_pointees` "use same approach as for each". It takes the same arguments, the caller writes the statement that frees one pointee, and the array is freed as the loop ends. The function parameter, and its name, are gone.
- **Then dropped (31 Dec, 0.2.2):** Jeremy asked whether the loop still needed `dsa_dynamic_array_free` after it. It didn't, but nothing in the line said so. A plain `for_each` that frees each pointee, followed by `free`, says both things and needs no macro of its own.

### 4.3 for_each
A loop, not a function applied to each element, so that the body can use the caller's locals and `break`. The element type has to be named, as C99 has no `typeof`.

### 4.4 The rest of the interface
- **Claude suggested four, Jeremy took all:** taking the last element, remove, clear, and initialisers that read the capacity from the buffer, so it isn't typed twice.
- **remove** fills the gap with the last element: quick, but the order is lost. It was suggested with ACTORLIB's live actors in mind.
- **C++'s names (Jeremy):** `pop` became `back` and `pop_back`, one looking and one taking, and then `append` became `push_back`.
- **get and put (Jeremy)** replaced a short-lived `at` that copied to an `out` pointer: `get` "returns value or asserts", so it can sit in an expression, and `put` returns `bool`.

### 4.5 Growing by 1.5
Jeremy disliked the bare `capacity *= 2` and had it defined out, "with a note that optimally its 1,5"; then made 1.5 the default (0.2.3). It is a macro, `DSA_DYNAMIC_ARRAY_GROW`, so that 1.5 can be written in integers. On a 16-bit `size_t` it also raises the most an array can hold before the byte count wraps: 49816 chars from 32768, 22141 ints from 16384, 14761 far pointers from 8192, each filled in DOSBox-X.

### 4.6 make, as an initialiser
Jeremy had `DSA_ARRAY(buf)` renamed `dsa_array_make`, as more familiar from C++, and `DSA_RING` to match (0.2.4). They then looked at making it a function. A `make` that returns the struct needs a C99 compound literal, which Open Watcom rejects; one that fills in a declared array works, but only once called. Jeremy kept the initialiser: one line, static, and ready before `main`.

### 4.7 at and slots
Jeremy renamed the arrays' `values` field to `at`, because "things.at[3] reads better", and then dropped `get` and `put`: indexing the field says the same in plain C. The price is `get`'s assert, on a machine with no memory protection; the header warns that `at[i]`, unlike C++'s `at()`, isn't checked. The ring didn't take `at`, since `ring.at[3]` would look like the fourth in the queue and is only a place in the buffer. Jeremy named its field `slots`, which says so.

**What it adds up to:** the two arrays share one interface, named after C++'s vector, and differ only in who owns the storage. Where plain C already says something clearly, the macro for it went: `free_pointees`, then `get` and `put`.

**Sources:** Claude Code session in `~/.claude/projects/-Users-jeremythornton-dosbox-cspjst-DSALIB/` (30–31 Dec 2026); DSALIB 10d034a, 5b4de60, efda61f, ae4f5b4.
