# Building and checking a leaf

Everything of this project runs inside a sandbox: no network, nothing of your machine.

- With Docker: `docker build -t bee-inih bee/sandbox` (with network; before any project code has run since the clone),
  then `bee/sandbox/docker.sh sh bee/check.sh <leaf>`.
- On a disposable Linux machine without Docker, with `gcc`, `libc6-dev`, `rustc` and `lld` installed:
  `bee/sandbox/sans-docker.sh sh bee/check.sh <leaf>`.

`<leaf>` is one of `lskip`, `rstrip`, `find_chars_or_comment`, `strncpy0`, `read_line`, `parse`, `parse_string`: see
[`port/LEAVES.md`](../port/LEAVES.md).

`bee/judge/known-failure/` is a wrong `lskip` that the project's judge check expects the judge to refuse. It is no
part of the port.

The files adapted from [cjsonRustBee](https://github.com/Bee-ruche/cjsonRustBee) say so at their top; their licence
is `bee/LICENSE-cjsonRustBee` (MIT).
