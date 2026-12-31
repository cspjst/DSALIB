```
██████╗ ███████╗ █████╗ ██╗     ██╗██████╗
██╔══██╗██╔════╝██╔══██╗██║     ██║██╔══██╗
██║  ██║███████╗███████║██║     ██║██████╔╝
██║  ██║╚════██║██╔══██║██║     ██║██╔══██╗
██████╔╝███████║██║  ██║███████╗██║██████╔╝
╚═════╝ ╚══════╝╚═╝  ╚═╝╚══════╝╚═╝╚═════╝
 © Jeremy Simon Thornton 2026 v 0.4.1
```
# DSALIB
C99/8086 library of data structures and algorithms: fixed layouts for assembly, header-only where possible.

Part of RETROLIB: C99 and 8086 assembly for the 16-bit IBM PC, XT, AT and clones, built with Open Watcom (large model).

> [!NOTE]
> I write my own code and use Claude for code review, test harnesses and planning; it writes library code only when I ask.
>
> How I work with Claude, and what it may do here: [claude/claude-agreement.md](claude/claude-agreement.md)

## Collections

| | `dsa_array.h` | `dsa_dynamic_array.h` | `dsa_ring.h` |
|---|---|---|---|
| Storage | caller's buffer, fixed | heap, grows by half when full | caller's buffer, fixed, power of 2 |
| Start with | `dsa_array_make(buf)` | `{0}` | `dsa_ring_make(buf)` |
| Add | `dsa_array_push_back`, returns `bool` | `dsa_dynamic_array_push_back`, asserts if realloc fails | `dsa_ring_offer`, returns `bool` |
| Read and write by index | `arr.at[i]`, not checked | `arr.at[i]`, not checked | |
| Look at the next out | `dsa_array_back` | `dsa_dynamic_array_back` | `dsa_ring_peek` |
| Take the next out | `dsa_array_pop_back` | `dsa_dynamic_array_pop_back` | `dsa_ring_poll` |
| Find a value | `dsa_array_find`, returns the index, or `size` if none | `dsa_dynamic_array_find`, the same | |
| Erase by index, order kept | `dsa_array_erase` | `dsa_dynamic_array_erase` | |
| Erase by index, order not kept | `dsa_array_erase_unordered` | `dsa_dynamic_array_erase_unordered` | |
| Loop | `dsa_array_for_each` | `dsa_dynamic_array_for_each` | |
| Empty | `dsa_array_clear` | `dsa_dynamic_array_clear` | |
| Free | nothing to free | `dsa_dynamic_array_free`; first free what the elements point to, with `dsa_dynamic_array_for_each` | nothing to free |
| Types | `dsa_char_array_t` and so on | `dsa_dynamic_char_array_t` and so on | `dsa_char_ring_t`, and `dsa_isr_char_ring_t` to share with an interrupt handler |

## Dependencies

None.
