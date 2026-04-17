# ProcessSpawner — Test Cases

## What is tested
Process spawner: fork/exec child process, capture stdout, wait for exit status.

## Why required
Zombie processes and uncaptured output are common bugs in process-management code.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-SYS-PS-01 | Spawn `/bin/echo hello` and capture "hello" | Stdout capture | Assert captured output == "hello\n" |
| TC-SYS-PS-02 | Exit code 0 for successful command | Exit status | Spawn `true`; assert `exitCode() == 0` |
| TC-SYS-PS-03 | Exit code 1 for failing command | Non-zero exit | Spawn `false`; assert `exitCode() == 1` |
| TC-SYS-PS-04 | No zombie process after `wait()` | Reaping | Spawn, wait; verify no zombie via `/proc` or `waitpid` |
