# The leaves

A leaf is one file, `port/src/<leaf>.rs`, holding one function:

```rust
pub fn answer(input: &[u8], out: &mut [u8]) -> Result<usize, ()>
```

It writes its answer at the start of `out` and returns its length. `out` is zeroed and large enough for every right
answer. No leaf here refuses an input: `Err(())` is the answer of a leaf not written yet.

**What a leaf's file may hold** (checked on its text before it is built, `bee/reference/build-unit`): `core` alone, one
file, no `std`, no allocation, no `unsafe`. The words `static`, `unsafe`, `extern`, `macro_rules`, `include`,
`include_str`, `include_bytes`, `env`, `option_env`, `concat_idents`, `asm`, `global_asm`, `mod` and the character `#`
appear nowhere in it, comments included. So the byte of the comment sign, which `parse` compares with, is written `35`,
never as a character. A leaf cannot use another leaf: what it needs it holds itself.

**The original is the specification**, quirks included: `reference/ini.c` and `reference/ini.h`, inih's default build
(multi-line values, a UTF-8 BOM, inline comments with `;`, a line of 200 bytes, names and sections of 50, errors that
do not stop the parse, no handler call for a section, no pair without `=` or `:`). White space is C's `isspace` in the
« C » locale: the bytes 9 to 13 and 32, no other.

« The string of » some bytes is those before the first zero byte, all of them when there is none. Numbers are
little-endian.

| Leaf | The original | Given | Answers |
| --- | --- | --- | --- |
| `lskip` | `ini_lskip` | bytes | the string of the input from its first byte that is not white space |
| `rstrip` | `ini_rstrip` | bytes | the string of the input with the white space at its end removed |
| `find_chars_or_comment` | `ini_find_chars_or_comment` | a byte `c`, then bytes; empty input: `c` = 0 and no bytes | the offset (4 bytes) it returns in the string of the bytes, with `chars` = NULL when `c % 3` is 0, `"]"` when 1, `"=:"` when 2 |
| `strncpy0` | `ini_strncpy0` | a byte `c`, then bytes; empty input: `c` = 0 and no bytes | the string left in a block of `1 + c % 64` bytes after the string of the bytes is copied into it |
| `read_line` | `ini_reader_string`, the reader of `ini_parse_string` | a byte `num`, then the data (zero bytes are data here); empty input: `num` = 0 and no data | for each call that does not return NULL, until one does: the count of bytes it copied (2 bytes), then those bytes |
| `parse` | `ini_parse_string_length`, so the whole of `ini_parse_stream` | a byte `mode`, then the INI data; empty input: `mode` = 0 and no data | see below |
| `parse_string` | `ini_parse_string`, the same parser given a C string | a byte `mode`, then the data; empty input: `mode` = 0 and no data | as `parse`, but over the string of the data: the first zero byte ends the input |

## `parse`

The handler returns 0 on every `m`-th of its calls (the `m`-th, the `2m`-th…), where `m = mode % 4`, and 1 on every
other call; when `m` is 0 it always returns 1.

For each call of the handler, in order: the byte 1, then `section`, `name` and `value`, each as one byte of length and
that many bytes (without its zero byte). Then the byte 0, then what `ini_parse_string_length` returns, 4 bytes.

## `parse_string`

What `parse` answers, for the one difference of `ini_parse_string`: it takes a C string, so the input is the string of
the data (« the string of » above): the data up to its first zero byte, and a zero byte ends the whole parse, not just
the line that holds it. The handler, the answer and the return value are as for `parse`. A leaf cannot use another
leaf: this file holds its own helpers, which may be those of the tip's `parse.rs` once that leaf is written.
