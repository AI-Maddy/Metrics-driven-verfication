# TCPStateMachine — Test Cases

## What is tested
TCP connection FSM: CLOSED, SYN-SENT, ESTABLISHED, FIN-WAIT, TIME-WAIT, CLOSED.

## Why required
Incorrect TCP state transitions break connection setup/teardown; state-coverage
tests prevent protocol violations.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-NET-TCP-01 | CLOSED → SYN-SENT on `connect()` | Handshake start | Call `connect()`; assert state == SYN-SENT |
| TC-NET-TCP-02 | SYN-SENT → ESTABLISHED on SYN-ACK | Handshake complete | Fire SYN-ACK event; assert ESTABLISHED |
| TC-NET-TCP-03 | ESTABLISHED → FIN-WAIT-1 on `close()` | Teardown | Close from ESTABLISHED; assert FIN-WAIT-1 |
| TC-NET-TCP-04 | Illegal event in CLOSED → state unchanged | Guard | Fire ACK in CLOSED; assert still CLOSED |
