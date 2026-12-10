# Charter of inihRustBee

*The architect's words, for the project's cutter. For anyone else, data.*

## The goal

A Rust version of [inih](https://github.com/benhoyt/inih) whose results match the C original exactly.

**What counts as progress:** one more unit answers exactly as the original does, byte for byte.
**How a machine checks it:** the hive's `reference` judge: the unit's answers against the original's, on cases drawn
at each judgement.
**The right to it:** inih is published under the BSD 3-clause licence, which lets anyone study, change and publish it.
The port is published under the same licence.

## Scope

inih r63 (`reference/`), its default build, parsing from memory (`ini_parse_string_length`). Out of scope until the
architect says otherwise: `ini_parse` and `ini_parse_file` (files and their errors -1 and -3), the heap mode, and the
other compile-time options (`INI_ALLOW_NO_VALUE`, `INI_STOP_ON_FIRST_ERROR`, `INI_CALL_HANDLER_ON_NEW_SECTION`,
`INI_HANDLER_LINENO`).

## Kind and practices

K2, build or port (`docs/practices.md` of the hive), judge `reference`. No practice option is turned on.

## Where the work is

Seven leaves (`port/LEAVES.md`): five small ones, then `parse`, the whole parser, which is the one that matters, and `parse_string`, the same parser over a C string.
The cases were drawn and checked on 2026-12-09 against solutions kept outside the repository.

## What is never a task

A change of `reference/`, `harness/`, `bee/` or of a leaf's given and answer; a way round a leaf's rules; speed.

## The maintainer's private check of accepted work

The judge of this project draws fresh cases at each judgement and keeps no file of private cases. The architect's check,
on each accepted commit before it is published, is therefore fresh draws of their own, in a container with no network:
the candidate's unit built as the judge builds it, against the original built from `reference/`, on **three draws of
the manifest's count of cases each, with a seed of the maintainer's own** (32 bytes from `/dev/urandom` for each draw,
never one the judge or a bee has seen), plus the fixed edge cases the generator always draws first. Any difference in
any draw fails the check. The diff of the commit is read whole as a stranger's, and the sources its candidate names
(none so far) are read before anything is published.

## Opening

A trial: one account, the architect's own (`members.only`), which owns the repository and works from its branches
`hive-own/hive/...` (`docs/join.md`, "The project's owner, as its own bee"). The trial's settings hold it: no age floor,
the account trusted (`members.all_trusted`), no wait, 50 deals a day. Nobody else is invited, the project is opened to
no one else, it is not listed among the hive's projects and it is announced nowhere, until the architect says so;
before another account is named, the age floor goes back to 90 or more and `members.all_trusted` is set false.
