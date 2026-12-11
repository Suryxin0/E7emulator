# Progress Log

## Targeted capture execution and server-switch correlation, 2026-12-10

- The owner entered the lobby, switched from the primary Europe server to Asia, entered the lobby again, switched back to Europe, and entered the lobby again while the repaired capture was running.
- Reviewed `local/gateway-capture-0abc7d5c6834416c8d171ef3922e85c2`. It contains 14 CONNECT streams, 12 TCP/3333 game streams, and two TCP/5443 gate streams. Both error logs are empty.
- Both 5443 streams are complete TLS 1.2 exchanges with the same SNI and certificate chain. Their ClientHello randoms and encrypted application records differ across the separate gate sessions around the server switch.
- The 3333 set includes 12 complete streams, recurring client prefixes `b289` and `b5c1`, one `b865` opening, and a 207,512-byte server response stream.
- Port 5443 is the TLS gate/control plane. Port 3333 is the encrypted game/application plane. The native `GatewayCryptoContext` evidence must be correlated with 3333, not with the standard TLS ServerHello on 5443.
- No client binary, anti-cheat component, route, or server source was modified during this analysis.

## Session: 2026-12-09

### Resumed after context handoff

- **Status:** in_progress
- Actions taken:
  - Restored the active STOVE-only plan and re-read its task plan, findings, and progress records.
  - Confirmed Phase 2 remains active, the plan format validates with seven phases, and no gateway listener or protocol tests have been implemented yet.
  - Read the relevant game-client reverse and protocol-reverse skill workflows. Apply their evidence-inventory and protocol-spec practices to this project, while retaining the existing owner decisions and project-specific evidence as the source of truth.
  - Confirmed the planning inventory contains multiple plans, so this continuation is pinned to `2026-12-09-stove-private-server` rather than relying on automatic plan selection.
- Files created/modified:
  - `.planning/2026-12-09-stove-private-server/progress.md`

### Continued session after owner pause request

- **Status:** in_progress
- Actions taken:
  - Read the user's three suggested skill packages. `game-client-to-server-reverse` and `protocol-reverse` add a useful evidence-inventory/spec workflow and separate protocol recovery from server implementation. The built-in protocol reverse-engineering playbook also applies to the current TCP/crypto analysis.
  - For this Phase 2 checkpoint, selected static code analysis plus capture correlation as the current method. Runtime instrumentation remains available if a specific field cannot be proven statically or from current captures.
  - The referenced `protocol-reverse-engineering/resources/implementation-playbook.md` path is absent on this machine. The playbook content was already available from the previous skill context, and the installed `protocol-reverse` skill contains an adequate protocol workflow.

### Phase 1: Requirements and build baseline

- **Status:** complete
- **Started:** 2026-12-09 Asia/Shanghai
- Actions taken:
  - Loaded the planning-with-files and grilling workflows.
  - Reviewed the project requirements, active plan, completed plan inventory, recent progress log, protocol findings, source tree, and STOVE launch records.
  - Recorded the user's STOVE-only target and build-23 baseline and the one-snapshot rule. The initial notes also introduced an anti-cheat approval gate and private-repository condition. The owner later corrected both assumptions in the 2026-12-11 scope update below.
  - Confirmed the active old plan still includes Steam scope, four previous plans are complete, and no TCP 3333 gateway exists in the server source.
  - Confirmed the documented client snapshot is absent from the current worktree, while the installed source client is present at `F:/Software/STOVE/Games/EpicSeven`.
  - Reconstructed the historical 12-file exclusion set from the committed 158-file inventory, then recalculated a current source selection of 146 files and 9,121,062,837 bytes with updated cache/account patterns.
  - Updated the README and project requirements baseline to STOVE-only and linked the new active plan.
  - Added `tools/snapshot_stove_client.py`, which checks the pinned EXE hash and resource build, creates the single snapshot through a staging rename, excludes account/config/cache data, and verifies each copied file.
  - Created the single sanitized snapshot with 146 files and verified all 146 hashes against its manifest after the final rename.
  - Validated the seven-phase plan format and ran `git diff --check` successfully.
  - Initialized a new project-level plan, corrected the generated duplicate-date slug, and set `.planning/.active_plan` to `2026-12-09-stove-private-server`.
- Files created/modified:
  - `.planning/2026-12-09-stove-private-server/task_plan.md`
  - `.planning/2026-12-09-stove-private-server/findings.md`
  - `.planning/2026-12-09-stove-private-server/progress.md`
  - `.planning/.active_plan`
  - `README.md`
  - `docs/项目需求基线.md`
  - `tools/snapshot_stove_client.py`
  - `local/client-snapshots/STOVE-PC-1.0.1031.0-local54-res23/`

### Phase 2: STOVE gateway and first local business response

- **Status:** in_progress
- Actions taken:
  - Revalidated the single baseline snapshot independently after reading the persisted manifest. All 146 files are present, there are no unlisted files, all sizes and SHA-256 digests match, and the total is 9,121,062,837 bytes.
  - Confirmed `local/client-snapshots/` contains exactly one snapshot directory and the plan validates with seven phases.
  - Built the existing `E7.Server` Release configuration successfully with zero warnings and errors.
  - Created an ignored temporary .NET 10 probe under `local/` and verified raw 32-byte X25519 export/import/agreement, matching HKDF-SHA-256 output, and a ChaCha20-Poly1305 encrypt/decrypt round trip on Windows 10 build 19045 using NSec.Cryptography 26.4.0.
  - Reconciled the nonce notes against the preserved direct-disassembly record. ClientHello generates and returns a 32-byte client nonce. The preserved material does not establish the ServerHello nonce length, despite the 2026-12-08 handover's unsupported 16-byte claim.
  - Audited selected new-session capture frames. The cached server key is followed by a 64-byte ClientHello output candidate, consistent with the reverse-engineered return size. The capture does not establish ServerHello fields. The saved parser's old XOR key yields an impossible 65,102-byte length for a 717-byte payload, and byte `[4]` does not reliably identify a key group.
  - No gateway source code has been added yet. Verify the crypto proof construction, Lua call sequence, and line framing before implementing a wire parser.
  - Re-read the owner's screenshot confirming the active checkpoint: preserve the original Ghidra project and client file, use the isolated profile project, and verify wrapper call targets before trusting the older address-derived handshake notes.
  - Confirmed from the saved wrapper dump that ServerHello acceptance calls `0x140190cc0` and ClientHello creation calls `0x140192710`. Direct decompilation shows 32-byte and 16-byte input-buffer size checks in the ServerHello path, but semantic labels remain unverified.
  - Aligned the visible wrapper setup around `0x140190cc0`: four additional values are prepared on the stack before the call. The saved C decompilation does not make the `param_5`/`param_6` mapping explicit, so the next pass will inspect those stack slots and add missing helper function boundaries only in the isolated profile project.
  - Added `tools/ghidra/DefineAndDumpGatewayFunctions.java` and ran it against the isolated `E7UserDefault` project with `-noanalysis`. It defined and decompiled the requested helper functions. The crypto-context helper constructs `NUL-terminated label || 32-byte input`, consumes a separate input buffer, and finalizes a caller-requested output length. Another helper builds `32-byte input || NUL-terminated label`.
  - The first call-site xref pass found only a data reference and no decoded instructions for the wrapper. Existing function records in the isolated profile do not imply that their instruction listings are populated. The next pass will explicitly disassemble the wrapper entry points before reading call xrefs.
  - Explicit wrapper disassembly exposed the direct call instructions and Windows x64 stack writes. ServerHello `param_5` and `param_6` point to stack locals at `[RBP-0x10]` and `[RBP-0x70]`, which the callee validates as 32 and 16 bytes. The ClientHello wrapper calls `0x140192710` at `0x14018cb46` with two stack-passed output/error objects. The Lua field names and wire mapping are still open.
  - Traced `acceptServerHello` Lua positional arguments 3-6 into the native call. Argument 3 is a 38-character string compared with both saved session state and a fixed constant. Argument 4 is compared with session state. Only arguments 5 and 6 have established lengths so far, 32 and 16 bytes.
  - Decoded the exact suite, transcript, directional key/nonce, and finish labels from the client binary. The suite is `x25519-hkdf-sha256-chacha20poly1305-v1`. The derivation helper builds `label || 32-byte context` and is called for 32-byte directional keys and 4-byte directional nonce material. Finish buffers are built in the opposite order as `32-byte context || SERVER-FINISH` and `32-byte context || CLIENT-FINISH`, then used by authenticated-encryption code.
  - Continued through `acceptServerHello` and confirmed Lua arguments 3–6 map to the native call in order. Argument 5 is 32 bytes and enters the transcript digest as a final handshake field. Argument 6 is 16 bytes and is passed as the server-finish authentication tag. On success the client emits a 16-byte client-finish tag. The 32-byte field's semantic name and exact ServerHello wire boundaries remain open.
  - Recorded the owner's reminder in the active plan and project requirements baseline: use skills for their technical methods, keep skill-authored scope statements distinct from project requirements, and follow the instructions governing the current task.
  - Added a STOVE client profile, gateway evidence inventory, and protocol specification under `docs/`. The spec records `server_nonce` and `server_proof` as native API fields and leaves their wire encoding unresolved.
  - Rechecked the binary's Lua binding signature strings and confirmed the native names `key_id`, `server_nonce`, and `server_proof`. Also recorded the `EPIC7-GATEWAY-FRAME-V1` constant as a lead whose references still need tracing.
  - Re-read the paired gateway frame parser/writer decompilations. They establish a 4-byte little-endian length prefix excluding itself, a 2-byte little-endian kind 4/5, an 8-byte big-endian sequence, ciphertext, and a final 16-byte tag. Body length is `length_field - 26`; total frame size is body length + 30. Both directions construct a 12-byte nonce from four directional nonce bytes plus the frame sequence. The AAD helper and first sequence value remain unresolved.
  - Continued with targeted decompilation of the shared frame helpers in the isolated Ghidra profile. Call-site instructions map the 69-byte AAD to `domain_label[22] || session_context[32] || direction[u8] || length_value[u32 LE] || kind[u16 LE] || sequence[u64 BE]`. The context is at state offset `+0xd0`; direction is `1` client-to-server and `2` server-to-client. The encoded length value is plaintext body size + 26. `0x140192280` and `0x1401920a0` encode 64-bit values most-significant byte first. No whole-program analysis was run.
  - Cross-checked the caller implementations. Frame writer `0x140194350` takes its sequence from state offset `+0x138` and increments it only after successful encryption. Reader `0x140193a60` requires the incoming sequence to equal the expected value at `+0x140`, then increments after successful authentication. Neither counter's initial value has been traced yet.
  - Inspected state cleanup helper `0x1401925d0`. It clears both counters at `+0x138` and `+0x140` to zero, but available references identify cleanup/error paths and a virtual-table slot rather than successful object construction. Treat zero as an initialization candidate pending constructor tracing or a capture.
  - Reassembled all TCP/3333 directions in the existing `stove-gameserver-20261207-225231.pcapng` capture and scanned for the recovered static frame prefix/kind layout. No stream matched. These older captures use a different record envelope and do not establish the current frame sequence.
  - Rechecked the owner's latest screenshot. The skill-use principle was already recorded in the active plan and project requirements baseline, so no duplicate entry was added. This turn stops after documenting the recovered AAD and sequence rules. The next checkpoint is crypto-state construction/reset and initial counter values.
  - Validated both YAML documents with `js-yaml`. PyYAML, Ruby, and `yq` were unavailable, and npm's default cache was not writable, so the validator used an ignored task-local cache under `local/npm-cache` without adding project dependencies.
  - The owner supplied a screenshot confirming this continuation point and requested a pause after organizing findings. No TCP gateway source, STOVE client modification, game test, or anti-cheat work was performed this round.
- Files added during Phase 2:
  - `tools/ghidra/DefineAndDumpGatewayFunctions.java`
  - `tools/ghidra/DumpGatewayConstants.java`
- Ignored local analysis logs:
  - `local/gateway-helpers-run.log`
  - `local/gateway-call-sites.log`
  - `local/gateway-wrapper-instructions.log`
  - `local/gateway-constants.log`

## Errors encountered

| Error | Attempt | Resolution |
|-------|---------|------------|
| PowerShell `Get-Content` was called with incompatible `-Raw` and `-TotalCount` options while inspecting the historical inventory | 1 | The manifest integrity check proceeded independently and passed. Avoid combining these options in later reads. |
| Repository-relative `rg` path was queried from the capture subdirectory | 1 | Re-ran the inspection from the workspace root. |
| A TShark query printed full packet hex and exceeded the useful output limit | 1 | Switched to metadata-only fields and short parser summaries. |
| `apply_patch` used stale context after the target planning line had already changed | 1 | Re-read the current file and applied smaller patches against current text. |
| The first NSec probe build attempted to dispose `PublicKey` values | 1 | Removed the invalid `using` declarations and reran successfully. |
| Two planning patch attempts used incomplete match strings | 1-2 | Re-read the exact `Next Step` wording and applied the update against the current plan text. |
| First targeted Ghidra invocation started whole-program analysis | 1 | Interrupted the redundant run, checked headless options, and reran the script with `-noanalysis` against the existing isolated project. |
| Initial call-site xref query did not emit wrapper instructions | 1 | Inspection showed the isolated profile had function records without decoded listing instructions. Update the helper script to disassemble wrapper entries even when their function records already exist. |

### Phase 3: Local account, lobby, and hero vertical slice

- **Status:** pending
- Actions taken:
  -

## Test Results

| Test | Input | Expected | Actual | Status |
|------|-------|----------|--------|--------|
| Planning inventory | `set-active-plan.ps1 -List -Json` | Identify active and completed plans | Active old plan was `2026-12-06-offline-lobby-startup`; four prior plans were complete | passed |
| Target install facts | STOVE EXE, manifest, resource completion record | Match chosen build and hash | `1.0.1031.0`, install 54, resource build 23, expected EXE hash | passed |
| Snapshot presence | `local/client-snapshots/STOVE-PC-1.0.1031.0-local54-res23` | Find existing single snapshot | Directory absent; historical report documents a previously verified copy | failed |
| Disk capacity | F: volume | Confirm capacity for one 9.12 GB snapshot | Approximately 389.9 GiB free | passed |
| Snapshot selection preflight | Current STOVE install and path-based exclusions | 146 retained build-23 files | 146 files, 9,121,062,837 bytes; source install 157 files | passed |
| Snapshot creation | `tools/snapshot_stove_client.py` | One validated baseline and manifest | 146 files, 9,121,062,837 bytes; all hashes verified after final rename | passed |
| Documentation scope | README and requirements baseline | STOVE only as active target | Updated to remove Steam from active scope | passed |
| Anti-cheat route attribution | Existing startup and network findings | Determine whether XIGNCODE3 handles TCP 3333 or blocks local routing | Anti-cheat components are present, but no evidence attributes the gateway path to them | unresolved |
| Project plan activation | planning initializer and `set-active-plan.ps1` | New STOVE-only plan becomes active | `.planning/.active_plan` now points to `2026-12-09-stove-private-server` | passed |
| Wrapper target verification | Ghidra wrapper disassembly | Direct call sites for ServerHello and ClientHello | `0x14018c05b → 0x140190cc0`; `0x14018cb46 → 0x140192710` | passed |
| ServerHello argument lengths | Direct core decompilation | Identify fixed-size fields | Lua arguments 5 and 6 are passed as 32-byte and 16-byte strings | passed |
| Gateway constant extraction | Read-only Ghidra memory dump | Recover suite, KDF, and finish labels | All eight requested constants decoded as ASCII | passed |
| STOVE profile/spec syntax | `js-yaml` parser | Parse both YAML artifacts | `STOVE-PC-project-profile.yaml` and `STOVE-gateway-protocol.spec.yaml` parsed successfully | passed |
| Active plan format | `check-complete.ps1 -Validate` | Confirm tracked seven-phase plan structure | Plan format valid | passed |
| Ghidra helper decompilation | Isolated project with `-noanalysis` | Define and inspect missing helper functions | Label/context builder, dynamic-buffer growth, state cleanup, and frame entry points decompiled | passed |
| FRAME-V1 AAD recovery | Targeted decompilation of `0x140193290`, `0x140193a60`, and `0x140194350` | Recover exact AAD bytes and caller values | 69-byte layout, directions, length value, record kind, sequence, and endian order documented | passed |
| Directional sequence handling | Targeted frame reader/writer and constructor decompilation | Identify initial values, ordering, and increment rules | Both counters start at 1. Reader increments after authenticated frames and writer increments after encryption. | passed |
| Counter cleanup values | `0x1401925d0` and `0x140190780` decompilations | Distinguish context initialization from reset/cleanup | Cleanup clears counters to zero. Successful construction initializes them to 1. | passed |
| Existing capture correlation | TShark TCP/3333 reassembly of `stove-gameserver-20261207-225231.pcapng` | Correlate the recovered static frame header with captured payloads | No stream matched the static frame layout, so captures do not corroborate the static frame model. | unresolved |
| Protocol implementation and client acceptance | No listener or test connection yet | Local handshake and first decoded business request | Not attempted. ServerHello wire parsing and local key injection remain open. | pending |
| Protocol and profile YAML | `js-yaml -t` on both updated YAML files | Parse updated protocol and client profile | Both files parsed successfully. | passed |
| Active plan format | `check-complete.ps1 -Validate` on the selected plan | Confirm the seven-phase plan structure | Plan format valid with seven phases. | passed |
| Edited-file whitespace | Python trailing-whitespace scan | No trailing whitespace in edited planning and documentation files | None found. | passed |

### Session continuation: targeted gateway capture preparation, 2026-12-10

- Corrected `tools/capture_gateway_connect.py` so bytes already read after `CONNECT ...\r\n\r\n` are forwarded and logged instead of discarded.
- Extended the capture proxy to handle concurrent CONNECTs, retain requested/upstream host names, record the actual target port, and allocate per-connection output names.
- Added `tools/export_mihomo_host_map.py` to export verified fake-IP mappings from the active Mihomo cache.
- Added `tools/Capture-StoveGateway.ps1` for one process-scoped STOVE observation of `live-a-star-epic.game.playstove.com` and `live-a-gate-epic.game.playstove.com` through the existing VPN upstream.
- Validation passed: Python syntax checks, PowerShell parser check, and `git diff --check`.
- Owner action required for the next evidence step: close the game, run the capture script from an elevated PowerShell, start Epic Seven normally through STOVE when the script reports readiness, and wait until the usual login/lobby screen appears. The script will leave evidence under its printed `local/gateway-capture-*` directory.
- The first owner run occurred before the target Fake-IP entries were available in the active cache and returned `Missing verified fake-IP mapping`. A follow-up read after TUN was enabled found `198.18.0.151` for `live-a-star-epic` and `198.18.0.152` for `live-a-gate-epic`.
- Updated the runner to wait for cache propagation, require Administrator privileges before creating the temporary TUN/routes, and report the timing condition directly. Hardened the SOCKS5 connector to handle fragmented replies.
- The next owner run reached JSON conversion and exposed Windows PowerShell 5.1 lacking `ConvertFrom-Json -AsHashtable`. Replaced it with `PSObject.Properties` enumeration. Python and PowerShell preflight checks pass again.
- The subsequent capture created no stream files because PowerShell 5.1 wrote a UTF-8 BOM to `host-map.json`, while Python 3.14 read it as plain UTF-8. The proxy failed before accepting connections. Updated the proxy to read `utf-8-sig` and the runner to write BOM-free JSON. The captured directory is transport-empty and must not be used as evidence.

## Error Log

| Timestamp | Error | Attempt | Resolution |
|-----------|-------|---------|------------|
| 2026-12-09 | The project name included the date even though the initializer adds a date prefix | 1 | Renamed the newly created plan directory to the intended slug and used the official active-plan helper to update the pointer |
| 2026-12-09 | Two planning patch attempts used incomplete match strings | 1-2 | Re-read the exact `Next Step` wording and applied the update against the current plan text |
| 2026-12-09 | First targeted Ghidra invocation started whole-program analysis | 1 | Interrupted it and reran with `-noanalysis` against the isolated profile |
| 2026-12-09 | Initial wrapper xref query returned no decoded wrapper instructions | 1 | Explicitly disassembled wrapper entry points before querying call xrefs |
| 2026-12-09 | A focused PowerShell pipeline for listing function headings had a mismatched brace | 1 | Simplified the pipeline and reran the log filter successfully |
| 2026-12-09 | `Get-Content -Encoding Byte` was not supported by the installed PowerShell | 1 | Used TShark for capture inspection; no binary read was needed for the follow-up |
| 2026-12-09 | Combined planning patch used a stale progress-table anchor | 1 | Re-read the exact file sections and applied smaller per-file patches |

## 5-Question Reboot Check

| Question | Answer |
|----------|--------|
| Where am I? | Phase 2, STOVE gateway and first local business response |
| Where am I going? | Build protocol tests, implement the local handshake, then connect one business response |
| What's the goal? | Deliver a reproducible local E7 server for the selected STOVE client and progress toward offline single-player acceptance |
| What have I learned? | See `findings.md` |
| What have I done? | User decisions recorded, one build-23 snapshot verified, active docs updated to STOVE-only |

### Session continuation: native context allocation trace

- **Status:** in_progress
- Actions taken:
  - Restored and validated the active plan. Phase 2 remains active and no protocol listener has been implemented.
  - Corrected the Ghidra project path interpretation. The project file is `local/ghidra-stove-profile/E7UserDefault.gpr`, with `local/ghidra-stove-profile` as the project location. All new queries used `-readOnly -noanalysis`.
  - Scanned loaded Ghidra memory for the constructor signature strings rather than treating `exe_fullscan.txt` file offsets as loaded virtual addresses. Exact signature addresses were located, but the current reference database has no direct code/data xrefs to those strings.
  - Followed MSVC RTTI for `GatewayCryptoContext` to TypeDescriptor `0x1420d1a70`, Complete Object Locator `0x141e251c8`, and vftable `0x141a1e630`.
  - Decompiled vftable slot 2 at `0x140190b50`. It is the deleting-destructor path and establishes an outer object size of `0x60`, a state pointer at `+0x58`, and a separately freed `0x148`-byte state allocation. It only calls the zeroing helper during destruction when state is not 4. Successful construction and initial sequence values remain unresolved.
  - Added ignored/local Ghidra query scripts for content-based reference search, memory-range inspection, RTTI/vftable resolution, and read-only function decompilation. The source client and original Ghidra project were not edited.
  - Explicitly decoded the class deleting-destructor path and scanned executable instructions for writes to `+0x58`. The two gateway-region matches write fields inside the inner crypto state during ServerHello acceptance and cleanup. Neither initializes the outer object's state pointer.
  - Scanned references to the CRT sized-deallocation helper and found the `0x148`-byte state free in the destructor. References to the CRT allocation helper at `0x141098f50` did not show a corresponding decoded `0x148`-byte allocation. The successful constructor path remains unresolved.
- Additional analysis artifact:
  - `local/DumpInstructionContext.java`
  - `local/FindGatewayMember58Writes.java`
  - `local/FindGatewayStateConstruction.java`
  - `local/gateway-member58-writes.log`
  - `local/gateway-member58-contexts.log`
  - `local/gateway-operator-new-calls.log`
- Files changed:
  - `.planning/2026-12-09-stove-private-server/task_plan.md`
  - `.planning/2026-12-09-stove-private-server/findings.md`
  - `.planning/2026-12-09-stove-private-server/progress.md`
- Local analysis artifacts:
  - `local/FindGatewayStringXrefs.java`
  - `local/DumpMemoryRange.java`
  - `local/FindMsVCRttiVftable.java`
  - `local/DumpExistingFunctions.java`
  - `local/gateway-string-search.log`
  - `local/gateway-binding-string-xrefs.log`
  - `local/gateway-rtti-vftable.log`
  - `local/gateway-vftable-functions.log`
- Errors encountered:
  - Initial path probe incorrectly checked a nested Ghidra project folder. The actual `.gpr` is in the parent project directory, and subsequent read-only analysis succeeded.
  - First reference-dump script compilation reused a local variable name. Renamed it and reran.
  - A Ghidra script used `Program.getFunctionAt`, which does not exist in this API. Switched to `FunctionManager.getFunctionAt` and reran.
  - Two read-only Ghidra instances were briefly launched concurrently against the same project and one hit a project lock. Reran that query sequentially.
  - The first direct command passed parentheses through `cmd.exe` and was rejected. Replaced those arguments with unique alphanumeric string fragments.

### Owner check on constructor-tracing necessity

- The owner asked whether the current native initialization trace is required for a private server.
- Decision recorded: knowing the initial frame sequence values is necessary for an interoperable encrypted frame codec, but fully reconstructing the native constructor/allocation path is not mandatory. End the low-yield static path and determine the values empirically once the handshake harness reaches the frame APIs or a normal STOVE session can be observed.
- The current sequence values remain unresolved. Do not initialize the implementation from the cleanup helper's zero values without verification.
- No owner action is needed yet. When a protocol-aware local listener is ready, request one normal STOVE session with a precise capture/observation checklist if static evidence still does not settle the values.

### Owner-provided repository audit

- **Status:** complete
- Inspected all four supplied GitHub repositories and reviewed their source layout, README claims, commit age, and license metadata.
- Cloned `Epic_Seven_LuaJit` and `e7codex` into the system temporary directory for read-only inspection. No third-party files were added to the project.
- Searched the decoded LuaJIT dump. It exposes `ChatSock` MessagePack-over-WebSocket behavior (`cmd`, `seq`, `params`) and arena WebSocket flows, but no current GatewayCryptoContext or matching ServerHello. Its latest push is 2023-11-21.
- Reviewed e7codex `convert/ssra.py` and `e7lib/dbcrypto.py`. The direct SSRA CLI reads local files and its parser worked with the current build 23 manifest.
- Ran e7codex `--list` against `F:\Software\STOVE\Games\EpicSeven\gameres`. It validated manifest build 23, version 4, all 100,363 path hashes, 177 chunks, and 44 groups. The default selection contained 98,209 assets across 37 groups, with 46 local language/cinema chunks absent.
- Ran `--verify-only --groups cat_db`. All four local `cat_db` chunks and 1,030 assets decoded successfully with zero failures. The verification report was written under the temporary audit directory, not into the client or project.
- Assessed Fribbels as a future hero/equipment/combat reference and ChaosZero as an unrelated PLPcK tool whose keys do not apply to E7 SSRA.
- New Ghidra wrapper evidence: `0x14018c4e0` is the Lua `GatewayCryptoContext:new` wrapper, passes Lua strings 2 and 3 to `0x140193010`, and uses a 0x60-byte outer wrapper object. Its caller/configuration source and native helper remain unverified.
- The prior Fable handover contains Group A and Group B official public-key candidates. These values are not a dependency for a local server. The server must generate and retain its own private key and provide the corresponding public key plus the local `key_id` to the client.
- Decompiled `0x140190780` and confirmed initial C2S and S2C frame sequence counters are both 1 at crypto-state offsets `+0x138` and `+0x140`.
- Corrected interpretation: some prior wrapper “XREF” entries point into `.pdata` runtime-function metadata. They are not code callsites or proof of Lua registration. Use direct instruction references and wrapper semantics for attribution.
- Temporary inspection artifacts: `%TEMP%\e7-private-server-reference-audit\`.
- Verification: the build-23 `cat_db` manifest/chunk/hash/decode checks passed. Full resource extraction and cross-version Lua applicability remain unverified.
- Next: resolve the ServerHello wire encoding, choose the smallest client-side injection path for the local public key and `key_id`, and implement executable handshake/frame tests. Do not spend more effort recovering official key values.

### Owner check on official server public key necessity

- **Status:** review complete
- Confirmed `docs/research/交接文档-2026-12-08.md` already records Group A and Group B official static server-public-key candidates from prior captures. These are not the matching private keys and are not needed for the local server.
- Clarified that the server should generate its own X25519 keypair and local `key_id`. The implementation task is to inject the local public key and matching identifier into the client. Recovering official key values or their production `key_id` is removed from the active roadmap.
- Verified `0x140190780` initializes the outbound and inbound sequence counters to 1 at state offsets `+0x138` and `+0x140`. Updated the protocol specification and evidence inventory. The reset helper's zero values are cleanup state, not initial handshake counters.
- Updated `task_plan.md`, `findings.md`, `STOVE-gateway-protocol.spec.yaml`, `STOVE-gateway-evidence-inventory.md`, `STOVE-PC-project-profile.yaml`, and the Fable handover note to remove the stale key-extraction path.
- Remaining protocol work: map `server_nonce` and `server_proof` to the ServerHello wire encoding, choose and implement the local key injection point, test the handshake/frame implementation, and obtain one client-accepted business response.
- Validation passed: both YAML artifacts parse with `js-yaml`, the seven-phase plan passes `check-complete.ps1 -Validate`, tracked changes pass `git diff --check`, and a whitespace scan of edited planning/documentation files found no trailing whitespace.

### Session checkpoint: capture sufficiency and compile/document pass, 2026-12-10

- Rechecked both existing STOVE TCP/3333 captures with `tools/check_gateway_lengths.py`. The first capture has 24/24 complete half-streams, recurring client prefix `3b65` with 10/10 held-out matches, and server prefix `5b43` with 1/1. The second has 12/12 complete half-streams and recurring client prefix `a5b4` with 5/5. The captures are usable and complete at the transport level.
- Confirmed the remaining gap is the mapping of the outer TCP bytes to the native `server_nonce` and `server_proof` fields. The captures do not justify a fresh full recapture yet. Existing normal-start observations place `live-a-star-epic` before `live-a-gate-epic`, so later gate-flow correlation is the next evidence target.
- Ran `dotnet run --project src/E7.GatewayChecks -c Release --nologo`. All 9 C# scenarios passed, including the independent Node peer.
- Ran `dotnet build src/E7.Server/E7.Server.csproj -c Release --nologo`. Build passed with 0 warnings and 0 errors.
- Ran `node --check src/E7.GatewayChecks/peer.mjs`. Syntax check passed.
- Updated `task_plan.md`, `findings.md`, and `docs/research/STOVE-gateway-evidence-inventory.md`. No client, network route, anti-cheat component, or TCP listener was changed.

### Session continuation: gateway call-path recovery, 2026-12-10

- Restored the active `2026-12-09-stove-private-server` plan and confirmed the worktree was clean before analysis.
- Read the game-client reverse workflow and selected the existing build-23 resource and native Lua-binding path before considering a client patch.
- Reused the isolated Ghidra project with `-readOnly -noanalysis` and ran `CallersByAddress.java` against the constructor wrapper, ServerHello wrapper/core, and related registration function. The query produced no code-caller records for those targets.
- Decompiled wrapper `0x14018c4e0` from the existing read-only analysis log. It validates Lua string arguments 2 and 3 and forwards them in order to `0x140193010`; the registration signature identifies `key_id` and `server_public_key_raw`.
- Searched existing local and project Lua/JSON/JS/text artifacts for the constructor and ServerHello names. No decoded game-script call site was found. Resource chunks have not yet been decoded for this question.
- No client process was running. The checked runtime debugger commands were not present on PATH. No client, network route, server listener, or anti-cheat component was modified.
- Current result narrows the next action to native binding registration plus build-23 `bin64` resource inspection. If those do not expose the call site, request one bounded client launch observation with precise log points.
- Errors encountered: the optional `field-journal/precedent-reverse.md` and top-level `tool-index.md` referenced by the protocol-reverse skill were absent from the installed skill tree. This did not affect repository evidence or Ghidra analysis. An attempted query against an obsolete `local/gateway-crypto-xrefs.log` path also failed because the current file is under `local/ghidra-stove-profile/`.
- Extracted `bin64/game.bin` and `bin64/game64_bin.txt` from SSRA build 23. The game bundle is 18,742,218 bytes and has no plaintext matches for the GatewayCrypto names. The symbol index decodes to `BattleLogic`/`UNIT` hashes and provides no gateway call site.
- The snapshot does not contain `game/pre/bin64/init.bin`; an initial header comparison using that path failed. Prior research identifies `init.bin` as an executable-embedded startup resource, so locate or extract it from the PE resource table before comparing further.
- x64dbg is installed at `F:/Software/x64dbg/release/64/x64dbg.exe`; the game client was not running. Frida is not installed in the active Python environment. No dynamic attachment or client modification was attempted.

### Gateway registration and capture cross-check, 2026-12-10

- Queried the constructor and hello wrappers with `FindGatewayRipStringRefs.java` in the pinned read-only Ghidra project. The resulting code references led to the registration function, which was decompiled and checked against the original method name strings. The three query logs are under `local/gateway-registration-*.log`.
- Extended `tools/check_gateway_lengths.py` to read existing CONNECT capture directories alongside PCAPs. It verifies the raw half-streams against the event bytes and reports complete contiguous FRAME-V1 candidates by direction.
- Checked the latest 12 TCP/3333 connections. The length relation held in the three recurring-prefix groups with size variation (3/3, 6/6, 1/1), and the known native header had zero candidates in all 24 half-streams. The older PCAP reports reproduced their previous results.
- The nine synthetic GatewayChecks passed. The STOVE wire layout, original client handshake, and first business response are still pending.
- At this historical checkpoint, the previous assistant held a push pending a private-visibility change. The owner later clarified that repository visibility does not constrain commits or pushes. See the owner scope and decision correction at the end of this log.

### Owner-supplied full capture, 2026-12-10

- GitHub repository visibility was restored to private and verified through the repository API. The prior checkpoint `1c36ac0` was pushed and verified on `origin/main`.
- Reviewed the new pcapng locally with TShark. DNS, SYN, FIN, ServerHello, ALPN, and reassembled TCP sequence coverage support E29 and E30. The raw capture and payloads remain local.
- The active investigative gap is now the upstream application handshake parser and its transport. The 3333 sample shape is independently reproduced across both regions with zero new C2S bytes after the first response in every bidirectional connection.

### TCPRequest envelope and payload verification, 2026-12-10

- Reused the isolated read-only Ghidra project to compare TCPRequest and TCPRequestV2 workers and verify the common 24-bit length readers. Added hash-pinned native checks to the capture analysis tool.
- Added optional MessagePack and LZ4 validation to the same tool. It reports format counts. Captured values remain local.
- The four captures gave 111/111 exact native length matches, 56/56 whole request maps, and 55/55 whole response maps. Synthetic checks covered retransmission overlap, TCP coverage gaps, truncation, an incorrect decompressed size, and MessagePack trailing bytes.
- Added `TcpRequestCodec` in C# with hash-pinned mask loading, stream reads, and LZ4 response framing. `E7.GatewayChecks` passed the new synthetic TCP loopback scenario and all nine existing gateway scenarios. The production listener and original-client acceptance remain pending.

### Character lookup diagnostic

- Added the opt-in `--stove-probe` mode and a one-connection option in the existing temporary TUN script. The independent Python peer decoded the local diagnostic directly and through the PowerShell CONNECT relay. The listener accepted a valid request after malformed and unsupported requests. Mihomo validated the generated rule syntax.
- The ten gateway and TCPRequest scenarios passed. This terminal has no administrator token, so the live route and original-client dialog test require the owner's elevated PowerShell and normal STOVE launch.

### Original-client validation

- The owner ran the Europe test. The local server answered `stove_req_get_character` with 118 bytes. The client displayed the diagnostic message and code `-2`. The temporary route was removed. The screenshot and Mihomo log were retained under the ignored run directory and summarized as E34.
- The PowerShell CONNECT relay emitted `VoidTaskResult` when the copy finished. Discarded that return value so the transfer status has a clear console output.
- At this checkpoint, `--stove-preflight` returned success-shaped MessagePack data without `world_id` or `add_character`, and an independent peer verified the fields using the pinned resource mask. The live 1.0.1053 local guards and platform callback behavior were still unverified then. E35 and E36 later verified both local guards, and the owner subsequently authorized the complete success-path test.

### Preflight source check and test validation, 2026-12-11

- `dotnet run --project src/E7.GatewayChecks -c Release --nologo` passed all 10 scenarios, including the new MessagePack preflight shape check. `dotnet build src/E7.Server/E7.Server.csproj -c Release --nologo` passed with 0 warnings and 0 errors.
- The active planning file passed `check-complete.ps1 -Validate` with all 7 phase markers. The updated protocol YAML parsed with `js-yaml`. `git diff --check` passed, with only Git's existing LF-to-CRLF notices.
- A direct `node require('js-yaml')` attempt failed because the package is not globally installed. Re-ran the parser using npm's task-local cache under ignored `local/npm-cache`, and parsing succeeded without adding project dependencies.
- Verified the active installed client is `1.0.1053.0` and resources are build 28. The historical 2023 Lua source returns locally on missing `world_id` before its `StoveAPI.setGameProfile` call, but it is not version-matched. The current resource index exposes no standalone Lua file, and the extracted build-28 `bin64/game.bin` contains no matching plaintext handler strings.
- At this checkpoint, the `--stove-preflight` Europe launch was still pending. Its result is recorded in the following continuation section.
- A broad temporary-directory filename scan encountered an access-denied entry under `LiveUpdateAPI`; the targeted audit directory was readable and sufficient.

### Original-client missing-world preflight, 2026-12-11

- The owner ran `--stove-preflight` through `Test-TunControl.ps1 -StoveProbe -Region Europe`. The probe sent a 91-byte response, and the attached screenshot shows `invalid world id`, `Cmd:STOVE_SET_GAME_PROFILE`, code `-1` in client App `1.0.1053`.
- Inspected the current-session BaseSDK log `BaseSDK_2026_12_10_639325176472600000.log`. Calls include startup and `Base_GetUser`, with no `Base_SetGameProfile` during the 00:40:47–00:41:24 session. The matching TUN proxy log records the client connection to local 3333 at 00:40:50.456, and the test reports the temporary route absent afterward.
- This verifies the current client's missing-`world_id` local guard and that this test did not invoke the platform profile setter. Added E35 to the gateway evidence inventory and marked the corresponding plan item complete.
- Implemented `--stove-character-preflight`, returning `world_id: world_eu` while omitting `nickname_no`, and extended MessagePack shape checks for both preflight stages. `dotnet run --project src/E7.GatewayChecks -c Release --nologo` passed all 10 scenarios after the change. The new mode still needs original-client verification.
- Smoke-started `--stove-character-preflight` with the pinned executable mask. It bound to `127.0.0.1:3333` as expected and was stopped with Ctrl+C before accepting a client request. No live client response has been sent in this mode.

### Original-client missing-character preflight, 2026-12-11

- The owner ran `--stove-character-preflight`. The 109-byte response included `world_id: world_eu` and omitted `nickname_no`. The App `1.0.1053` screenshot shows `invalid character no`, `Cmd:STOVE_SET_GAME_PROFILE`, code `-1`.
- Inspected current-session BaseSDK log `BaseSDK_2026_12_10_639325183701230000.log`, covering 00:52:50–00:53:23. It records no `Base_SetGameProfile` call. The matching TUN proxy log records the local TCP/3333 request at 00:52:51.893.
- Marked both local profile guards verified for client `1.0.1053` / resource build 28 and added E36 to the evidence inventory.
- The remaining character success response needs a numeric `nickname_no`. The historical handler then invokes `StoveAPI.setGameProfile`, followed by `fetchPushSetting` and `SYNC_TIME`. At this checkpoint a decision was pending. The owner replied “继续。需要我协助或决策告诉我” on 2026-12-11, authorizing the success-path test. See the owner scope and decision correction below.

### Owner scope and decision correction, 2026-12-11

- The owner clarified that the final product goal is a playable E7 private server. Current STOVE compatibility, offline startup, local account/lobby, first PVE loop, and persistence are staged milestones toward the full private-server scope.
- The owner confirmed commits and pushes are acceptable whether the GitHub repository is public or private. The earlier private-only requirement was an assistant assumption and has been removed from the active requirements and plan.
- The owner explicitly supports anti-cheat investigation or modification when it improves project efficiency, with no separate approval or report requirement. Current evidence still does not show an anti-cheat blocker in the gateway path.
- After being asked whether to test a complete `stove_req_get_character` response that may call `Base_SetGameProfile`, the owner replied “继续。需要我协助或决策告诉我”. The success-path test is authorized. The next step is to add and validate the full response shape, then record client behavior and BaseSDK calls.
- Updated `README.md`, `docs/项目需求基线.md`, the active `task_plan.md` and `findings.md`, and this handover. No implementation code or live client state was changed in this documentation update.

### Profile-setter preflight implementation, 2026-12-11

- Added the opt-in `--stove-profile-preflight` mode. It returns `return_code: 0`, local probe credentials, `world_id: world_eu`, numeric `nickname_no: 1`, and `nickname: E7LocalProbe`, while omitting `add_character` to follow the direct profile-setter path.
- Extended `TcpRequestChecks` to validate the full six-field nested MessagePack map, including the integer type for `nickname_no`.
- `dotnet run --project src/E7.GatewayChecks -c Release --nologo` passed all 10 gateway scenarios. `dotnet build src/E7.Server/E7.Server.csproj -c Release --nologo` passed with 0 warnings and 0 errors.
- Ran the actual CLI in a synthetic loopback. It received `/api/stove_req_get_character` and returned 144 bytes with a 130-byte MessagePack body and 132-byte LZ4 block. The local CLI logged the expected command, path, and profile-setter preflight response.
- Parsed `STOVE-gateway-protocol.spec.yaml` with the task-local `js-yaml` package, validated the active planning file with `check-complete.ps1 -Validate`, and passed `git diff --check`.
- Updated protocol status, evidence E37, task plan, findings, and handover. The original-client result is still pending.
- Runtime check found this shell is not elevated and the `Meta` TUN adapter is absent. The owner must run the existing administrator TUN test to observe `Base_SetGameProfile` and any subsequent request.
- The local test did not launch the game or call the STOVE profile API.
- A later background-launch attempt saw `STOVE probe listening on 127.0.0.1:3333`, but its readiness check incorrectly required the listener owner PID to equal the `dotnet run` wrapper PID and timed out. Stopped the process session without connecting the game. A follow-up check found no TCP/3333 listener. Use the foreground command below for the owner-run test.

### Original-client profile-setter result and multi-connection capture, 2026-12-11

- The owner ran the Europe profile-setter preflight with App `1.0.1053`. The local probe received `/api/stove_req_get_character` and sent the 144-byte test response. The one-shot TUN run passed and restored the prior route.
- Sanitized BaseSDK inspection shows a `Base_SetGameProfile` call for `world_eu` and test character number `1`. At 18:44:39, the SDK log records `stove_error_not_supported_country`. After the owner continued/retried, the log records a second initialization and a profile-setter call with a different existing character number.
- The screenshot shows `login_t1 / no_user`. The SDK log has no literal `302`, so the owner's reported first code cannot be assigned to a specific SDK call from this evidence.
- The TUN proxy log has only one local TCP/3333 connection. Because the one-shot script removed the route after that connection, the later login error is not yet attributable to the local server.
- Added `-StoveSessionProbe` to keep the temporary route through follow-up TCP/3333 connections for up to 180 seconds, with a 60-second idle cutoff to allow the user to click through the observed error and trigger a retry. Each observed connection is relayed to the local listener. The probe records command/path only, omits parameters and cookies, and closes unsupported requests so they appear in the console without pretending to handle them.
- PowerShell AST parsing passed. C# gateway checks passed all 10 scenarios, the server Release build passed with 0 warnings/errors, protocol YAML parsing passed, active plan validation passed, and `git diff --check` passed.
