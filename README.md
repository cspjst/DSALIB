```
██████╗ ███████╗ █████╗ ██╗     ██╗██████╗
██╔══██╗██╔════╝██╔══██╗██║     ██║██╔══██╗
██║  ██║███████╗███████║██║     ██║██████╔╝
██║  ██║╚════██║██╔══██║██║     ██║██╔══██╗
██████╔╝███████║██║  ██║███████╗██║██████╔╝
╚═════╝ ╚══════╝╚═╝  ╚═╝╚══════╝╚═╝╚═════╝
 © Jeremy Simon Thornton 2026 v 0.1.0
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
| Storage | caller's buffer, fixed | heap, doubles when full | caller's buffer, fixed, power of 2 |
| Start with | `{buf, 0, 16}` | `{0}` | `{buf, 0, 0, 16}` |
| Append | `dsa_array_append`, returns `bool` | `dsa_dynamic_array_append`, asserts if realloc fails | `dsa_ring_offer`, returns `bool`; read with `dsa_ring_peek` and `dsa_ring_poll` |
| Loop | `dsa_array_for_each` | `dsa_dynamic_array_for_each` | |
| Free | nothing to free | `dsa_dynamic_array_free`, or `dsa_dynamic_array_free_pointees` to free what the elements point to as well | nothing to free |
| Types | `dsa_char_array_t` and so on | `dsa_dynamic_char_array_t` and so on | `dsa_char_ring_t`, and `dsa_isr_char_ring_t` to share with an interrupt handler |

## Dependencies

None.
