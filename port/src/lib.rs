//! The port: inih's leaves, one module each, rewritten in Rust.
//!
//! This file is the project's own (a candidate cannot change it). A leaf is one file, `src/<leaf>.rs`, and one
//! function, `answer`: the bytes it is given in, the bytes it answers written at the start of `out` (which is
//! zeroed and large enough for every right answer), and their count; or `Err(())`, a refusal. What each leaf
//! answers is said in `port/LEAVES.md`. A leaf uses `core` and nothing else: no `std`, no allocation, no `unsafe`.
//!
//! One leaf is built at a time (`--cfg unit="<leaf>"`, bee/reference/build-unit): a leaf's binary holds that leaf
//! and nothing of the others.
#![no_std]
#![forbid(unsafe_code)]

/// What every leaf is: bytes in, bytes out at the start of `out` and their count, or a refusal.
pub type Leaf = fn(&[u8], &mut [u8]) -> Result<usize, ()>;

#[cfg(unit = "lskip")]
pub mod lskip;
#[cfg(unit = "lskip")]
pub const ANSWER: Leaf = lskip::answer;

#[cfg(unit = "rstrip")]
pub mod rstrip;
#[cfg(unit = "rstrip")]
pub const ANSWER: Leaf = rstrip::answer;

#[cfg(unit = "find_chars_or_comment")]
pub mod find_chars_or_comment;
#[cfg(unit = "find_chars_or_comment")]
pub const ANSWER: Leaf = find_chars_or_comment::answer;

#[cfg(unit = "strncpy0")]
pub mod strncpy0;
#[cfg(unit = "strncpy0")]
pub const ANSWER: Leaf = strncpy0::answer;

#[cfg(unit = "read_line")]
pub mod read_line;
#[cfg(unit = "read_line")]
pub const ANSWER: Leaf = read_line::answer;

#[cfg(unit = "parse")]
pub mod parse;
#[cfg(unit = "parse")]
pub const ANSWER: Leaf = parse::answer;

#[cfg(unit = "parse_string")]
pub mod parse_string;
#[cfg(unit = "parse_string")]
pub const ANSWER: Leaf = parse_string::answer;
