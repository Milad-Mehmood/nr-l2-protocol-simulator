# NR Layer-2 Protocol Simulator

An experimental C++20 simulator for exploring deterministic interactions between
the MAC, RLC and PDCP layers of a 5G NR user-plane stack.

This repository is a personal systems project. Its current baseline provides
the simulation kernel, packet model, virtual clock, bidirectional
UE/gNB entities, and an impaired channel. Future milestones will add selected
MAC, RLC and PDCP procedures incrementally.

## Current baseline

- Deterministic discrete-event scheduler with stable event ordering.
- Explicit SDU/PDU packet model with bearer and sequence metadata.
- Configurable delay, loss and duplication in a bidirectional channel.
- UE and gNB stack endpoints with transmit/receive traces.
- Queue occupancy and delivery statistics.
- CMake build, compiler warnings and unit tests.

## Planned milestones

1. MAC logical-channel queues, grants and HARQ processes.
2. RLC AM segmentation, reassembly, STATUS PDUs and retransmission.
3. PDCP sequence handling, duplicate detection and reordering.
4. End-to-end MAC/RLC/PDCP integration and fault injection.
5. Long-run regression scenarios and performance measurements.

The simulator intentionally uses an abstract channel. It does not claim to be
a complete 3GPP implementation. Each procedure will be documented against the
relevant specification release as it is added.

## Build and run

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
./build/nr_l2_demo
```

## Scope and data

The repository contains synthetic traffic and no credentials, personal data,
employer code or confidential material.
