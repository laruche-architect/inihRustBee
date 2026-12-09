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

Six leaves (`port/LEAVES.md`): five small ones, then `parse`, the whole parser, which is the one that matters.
The cases were drawn and checked on 2026-12-09 against solutions kept outside the repository.

## What is never a task

A change of `reference/`, `harness/`, `bee/` or of a leaf's given and answer; a way round a leaf's rules; speed.

## Opening

A trial: one account, the architect's own (`members.only`). Its age floor is 30 days (`members.min_account_age_days`,
the architect's decision of 2026-12-09, after the first run): that account is younger than the default 90, and no other
account is read. Go back to 90 or more before naming another account. Nobody else is invited, the project is opened to no one
else, it is not listed among the hive's projects and it is announced nowhere, until the architect says so.
