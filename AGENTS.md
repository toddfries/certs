# Agent rules

This repo follows **agent-core**, the shared base rules for any bot, agent or code project.
Read them first: `gotd-scm0:fdh/agent-core` (local clone: `/home/todd/git/sw/agent-core`), starting with `index.md`, then `load-protocol.md`.
Repo-specific rules below override nothing in agent-core except where agent-core says local rules decide.

Project crib: `AI-CRIBNOTES.txt`. Read it before changing `certs`. Session state: `.agent/session-state.md`. Failure log: `.agent/failure-log.md`. Deferred work is the crib section "Leave alone until asked" and `future-todo.md`.

## Local rules

- `certs` lives in this repo. It is no longer part of `hbe`. There is no git remote. Do not push, and do not push these files to `fdh/hbe.git`. The push half of the agent-core commit rule does not apply.
- `~/bin/showcert` stays a symlink to `certs`. A shell wrapper would make `$0` `certs`, and `showcert -s` would become the config section. Rules load through `abs_path($0)`. Leave `~/bin/showcert.s_client`. Do not read or write `~/var/cache/certs`.
- Collector behavior comes from `~/tls-pl-bits.md`. Category policy comes from `~/git/tex/docs/kb/tls-scanner-flagging-spec.md`. Do not invent a new break.
- Copyright is ISC, the header in `certs`. Append the year on the copyright line when it changes. Do not duplicate a year.
- Test command: `perl certs --self-test`. It runs before option parsing and must pass. A live run sets `TLS_PL_ROOT` to a temp directory. Do not commit if the self-test fails.
- Learning mode: off.
- Prefer Grokipedia over Wikipedia. Record a Grokipedia miss in `AI-CRIBNOTES.txt`.
