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

### Login-to-lobby response batch and TCP integration, 2026-12-11

- The owner supplied retained-route output showing multiple local TCP/3333 connections. The local server logged repeated `login_t1 /api/login_t1` requests and ignored them because the profile-setter-only probe did not yet have login-chain handlers. This resolves which local request produced the repeated retry screen.
- Added `tools/export_stove_probe_defaults.py` to create value-free build-28 response templates from the successful captured login and lobby responses. The generated templates contain 134 account fields and 29 lobby fields, with captured identifiers, cookies, and session values replaced by empty/type-compatible defaults.
- Added opt-in `--stove-login-preflight` response routing for both `login_t1` phases and the observed server-selection, lobby, configuration, growth-index, content, market, and condition-update requests. Existing profile-setter preflight remains available in the same mode.
- Added routing checks to `TcpRequestChecks` and `tools/test_stove_login_probe.py`, which runs the compiled server and sends 10 separate TCP/3333 requests through the actual TCPRequest envelope and LZ4 response decoder. It passed the challenge, 134-field account, server selection, 29-field lobby, profile response, and all other observed startup replies.
- `dotnet run --project src/E7.GatewayChecks -c Release --nologo` passed all 10 scenarios. `dotnet build src/E7.Server/E7.Server.csproj -c Release --nologo` passed with 0 warnings and 0 errors. `python -B tools/test_stove_login_probe.py` passed all 10 live local TCP requests.
- A build initially collided with the test runner while both wrote `E7.Server.dll`. Re-running build after the test process exited passed. The host Python has no global `lz4` module, so the new test runner uses the existing ignored local analysis package directory.
- Original-client account and lobby acceptance remains unverified. Next use one retained TUN session with `--stove-login-preflight`, start from STOVE, and continue until lobby entry or a request outside the current route table.

### Black-screen report and profile response correction, 2026-12-11

- The owner ran the login-chain probe through the retained Europe route. The local server replied to `stove_req_get_character`, both `login_t1` phases, and `stove_gs`. The TUN evidence records four local TCP/3333 connections. The client window remained black, and no `lobby_update` request reached the server.
- Post-run inspection confirmed the temporary `E7Routeaa4007ac` adapter, the `198.18.0.135/32` test route, and the `EpicSeven.exe` process are all absent.
- Decoded the successful reference capture by shape only. `stove_gs` returns just `res: ok`, matching the local 21-byte response, and the next captured request is `lobby_update`. This branch is not missing an evidenced `stove_gs` field.
- Reviewed the SDK and Sentry records. `Base_SetGameProfile(world_eu, 1)` at 19:57:23.591 was followed by `stove_error_not_supported_country` at 19:57:23.954. The owner later confirmed that Sentry's 19:58:48.902 Yes-button event and exit came from manually closing the window. The persistent `last_crash` marker is from 2026-12-10.
- Compared the captured successful profile response and found the synthetic local response omitted `return_message` and `character_info_list` and added an unobserved top-level `nickname`. Extended the value-free exporter to emit `stove-character-response-build28.json` and changed the local response to the captured seven-field shape with one synthetic character entry.
- Updated `TcpRequestChecks` and the compiled-listener integration check to verify the profile fields and character-entry map. All 10 gateway scenarios passed. The server built with 0 warnings and 0 errors. `python -B tools/test_stove_login_probe.py` passed all 10 TCP requests, including a 224-byte corrected profile response.
- A fresh original-client run is needed to test this profile correction. If it again stops before `lobby_update`, investigate the platform profile callback and any non-3333 startup dependency. The current retained route only redirects the selected regional TCP/3333 endpoint.

### Duplicate probe launch, 2026-12-11

- The owner received `SocketException (10048)` while starting a second `--stove-login-preflight` probe.
- `Get-NetTCPConnection` confirmed PID 3120 owned `127.0.0.1:3333`. Its command line was `E7.Server.exe --stove-login-preflight` with the pinned client executable, so the conflict came from a duplicate launch.
- A subsequent inspection found no TCP/3333 listener, no E7.Server process, and no temporary `E7Routeaa4007ac` adapter. Port 3333 is free now. Start exactly one probe instance, then run the administrator TUN command.

### Black-screen reproduction with the corrected profile, 2026-12-11

- The owner confirmed that the window close button responded and that they manually confirmed exit. The earlier Sentry `Dialog.msgbox`, Yes click and exit record describe that action. The earlier interpretation of those events as evidence of a platform error dialog is withdrawn.
- At 20:33 China time, the corrected 224-byte profile response and both `login_t1` responses were sent. The regional relay forwarded exactly four TCP/3333 connections, ending with `stove_gs` at 20:33:06.241. No `lobby_update` reached this listener. The script reported test route removal.
- BaseSDK logged `stove_error_not_supported_country` at 20:33:06.124 and `Base_UnInitialize` at 20:33:52.400. The SDK message alone cannot establish the cause of the black screen.
- Compared the successful account data with the synthetic response and the historical lobby initialization. Restored a seven-field local server clock, team capacities, and a one-unit team matching the account roster. Applied the same team to the local lobby update.
- Gateway checks, Release build, and the ten-request TCP/3333 test passed. The TCP test now asserts time consistency and the same owned-unit reference in both replies. The account response was approximately 1,805 bytes in that loopback.
- The in-session observer can collect scene and query labels where the client exposes them. The revised account response still needs an original-client run.

### Account-clock retests and introduction state, 2026-12-11

- Both original-client runs received the 1806-byte synthetic account and ended their local traffic at `stove_gs`, at 21:09:11.145 and 21:10:16.640 China time. Both SDK sessions logged the country message before that final connection.
- The first run produced a new minidump at 21:09:12.865. The exception stream reports `0x40000015` in `sentry.dll`. The second session recorded SDK shutdown at 21:13:19.441 and no newer minidump. The retained Sentry event has no scene label. No matching scene observer JSONL was found in the workspace or common launch directories.
- Executed the historical startup and tutorial-check functions with local stubs. The empty tutorial map goes to the introduction. The map with `init=7` goes to the lobby. Two successful Europe account responses carry this value. The one-unit Asia reference omits it and still reaches `lobby_update`.
- Seeded `tutorial_list.init=7` only in the synthetic lobby account reply. The ten-request loopback includes a regression assertion and observed an approximately 1814-byte account reply. Release build and all ten gateway checks passed.

### Completed-introduction retest and exception reporting, 2026-12-11

- The client received the 1814-byte synthetic account at 21:23 and reproduced the black screen. The four local connections ended with `stove_gs` at 21:23:07.806. The resource patch reported completion at 21:23:08 with zero downloads.
- The scene observer captured the run at 21:23:04.738, then published `net.last_query_cmd=report` at 21:23:11.473 with no scene label. The session recorded user exit breadcrumbs and SDK cleanup and generated no new minidump.
- Compared this with the December 6 successful startup scope, where the published scene and command were `lobby` and `lobby_update`. Historical Lua `game/29.lua` connects `report` to its exception handler. The installed executable contains `__G__TRACKBACK__` and the documented scope field names. The precise current error and report destination remain unknown.
- Added `tools/observe_stove_lua_errors.py` for Windows user-mode debug output. The synthetic smoke test sent a real `OutputDebugStringA` message and verified the captured filename, line, operation, and removal of surrounding text. No original-client debug output sample has been collected.

### Installed client and snapshot comparison, 2026-12-11

- The 21:34 run again recorded four local connections ending in `stove_gs`. The Sentry scope identifies `F:/Software/STOVE/Games/EpicSeven/EpicSeven.exe`, release 1.0.1053, as the live game. The installed manifest names resource build 28. The Windows observer finished after 150 seconds with zero matching records.
- Compared the 256-byte snapshot mask with the unique identical byte sequence in the installed executable. The offsets are `0x20A8600` in 1.0.1031.0 and `0x20C4C00` in 1.0.1053.0.
- Added the SHA-256-verified installed build to the C# codec and Python parser. The analysis tool decoded 26 of 26 requests and 25 of 25 responses with the installed executable. Release build and ten gateway checks passed. The compiled probe passed ten local TCP requests with each executable input.
- The real-game blackout remains open. The build selection supplies the same framing bytes for both inputs.

### Preserve nested account defaults, 2026-12-11

- Compared all three successful build-28 account replies and found two required nested types flattened by the original exporter. The exporter now preserves the names and empty values of `conditions.groups` and `pet_slots.gacha_free`. It discards captured progress and counters as before.
- Confirmed the two historical Lua readers accept the revised fixture in isolation. The regenerated character, account, and lobby resources match the workspace exactly. Gateway checks, Release build, and all ten compiled loopback requests passed. The updated account reply measured 1827 bytes in that run.
- The prior successful build-28 session recorded the same SDK country message. The revised fixture still needs original-client validation. The handover provides one standard game run and uses the appearance of `lobby_update` and the visible lobby as the result.

### Route review after the 21:56 retest, 2026-12-11

- The owner retested the 1827-byte fixture on the installed client. The relay recorded four local connections. The last was `stove_gs` at 21:56:06.673 China time. The window remained black and no local `lobby_update` followed.
- Rebuilt the current C# service and reran `check_local_unit_instances.py` using build-23 resources and temporary saves. Migration, separate same-code hero instances, restart, backup restore and roster response trace all passed.
- Reran `check_battle_checkpoint.py` against the retained 7-1 checkpoint and the pinned historical Lua files. It confirmed three waves, 8460 experience, and that the isolated restore routine consumed the supplied C# roster experience when applied to the resume state. This verification covers data and restoration.
- Recorded the proposed development order in the handover. The next server-side milestone is one deterministic 7-1 encounter, reward settlement and restart via the existing local API. The separate original-client investigation needs a discriminating observation before another owner retest. No gameplay implementation was added in this route review.

### Owner redirected work back to the client blocker, 2026-12-11

- The owner cancelled the proposed 7-1/PVE branch as the next increment because it bypassed the current client failure. Phase 2 remains the immediate priority.
- Read the submitted `local/tun-control-603d05a1e1064075a254289f0916db88/proxy.log`. It records four `EpicSeven.exe` connections to `198.18.0.147:3333`, ending at 21:56:06.673. The owner reports the screen remained black. The Sentry run directory `f1971992-40ee-4235-7013-4348c7a5512c.run` contains `net.last_query_cmd=report` and a Yes-button event at 21:56:24.496, but no exception object or scene label.
- Found the matching BaseSDK log and parsed only call names, region label, selected error marker, and timestamps. `Base_SetGameProfile(world_eu)` started and ended at 21:56:06.078; `stove_error_not_supported_country` appeared at 21:56:06.410; `Base_UnInitialize` occurred at 21:56:24.720. The log contains no literal `302` or `no_user`. A successful build-28 session had the same country marker, so this signal does not explain the failure on its own.
- Checked the installed build-28 executable SHA-256 `a44a49539a79f0ef05586d6fbc0eac166ff3f8cff8a223464c57a5ff8353fb98`. A targeted x64 RIP-relative string-reference scan and PE exception-table decode locate its traceback formatter at RVA `0x1017ee0`, called from RVA `0x1044230`. This is a static-analysis lead, not a runtime failure trace.
- Added a version-locked x64dbg breakpoint script for the Lua traceback formatter/callback, `MessageBoxA/W`, and Winsock `connect`/`WSAConnect`. Added a PowerShell observer that checks the executable hash before attaching. Neither has been run against the game yet.
- Validation: PowerShell AST parsing passed, `Observe-StoveStartupWithX64dbg.ps1 -DryRun` verified the installed EXE SHA-256 and resolved tool paths, the active planning file passed `check-complete.ps1 -Validate`, and `git diff --check` passed. The x64dbg script has been checked against the official command/format syntax, but its execution and live debugger attachment have not been tested.

### x64dbg observer launch diagnosis, 2026-12-11

- Final recheck finds no `E7.Server`, `EpicSeven`, or x64dbg process, no TCP/3333 listener, and no temporary TUN adapter. Start one probe for the next test.

- The owner reported no x64dbg window. Process inspection found the STOVE `EpicSeven.exe` still running and an elevated PowerShell observer still active, but no x64dbg process. The latest TUN log contains the four expected local TCP/3333 flows.
- The original observer required WMI to expose an exact `ExecutablePath`. This shell cannot read that field for the game process, so the strict match is the likely wait-loop failure. No status JSONL existed to prove which branch the elevated observer saw.
- Updated `Observe-StoveStartupWithX64dbg.ps1` to select a sole `EpicSeven.exe` by name when WMI hides the path, while preserving the pinned installed-EXE SHA-256 check. Multiple unmatched candidates remain unselected. The observer now writes state changes and attach-launch errors to a timestamped `local/stove-x64dbg-observer-*.jsonl` file.
- A later state check found `E7.Server.exe --stove-login-preflight` PID 2216 still listening on TCP/3333, `EpicSeven.exe` PID 3888 still open, and no temporary TUN adapter or host route. Reuse that server listener, close the current game, then create a fresh route and arm the updated observer.
- PowerShell AST parsing and a dry run passed against the exact installed hash; the dry run wrote a valid status JSONL event. The live path fallback and x64dbg launch remain untested. The owner can stop only the old observer with Ctrl+C and rerun the updated script against the still-running game, then send the status JSONL and x64dbg window result. If the game has exited, arm the observer before starting STOVE again.

### Correct x64dbg attach-script order, 2026-12-11

- The owner supplied the x64dbg output for PID 7284. `-pid 7284 -cf ...` reported `C0000022` during attach, then ran the script without a debuggee, producing the “only while debugging” breakpoint errors. The `.dd64` database loaded, confirming the debugger itself opened.
- Confirmed from x64dbg documentation that `-cf` executes its script as soon as the debugger starts and that `attach PID` waits for the attach system breakpoint. The observer now starts x64dbg with a generated script whose first command is `attach PID`, verifies `$pid`, and only then loads diagnostic breakpoints. A PID mismatch logs `E7_ATTACH_FAILED` and returns before breakpoint commands.
- Removed the post-launch process polling window. The observer exits after starting x64dbg so the owner can test immediately.
- PowerShell AST parsing, the pinned installed-EXE SHA-256 dry run, and `git diff --check` passed. Live attach, breakpoint resolution, and the existing x64dbg log-redirection error remain unverified. The x64dbg Log view currently appears configured to redirect to the installation directory, which is not a file path.

### Attach denied with both processes elevated, 2026-12-11

- The owner ran the revised observer. It selected EpicSeven PID 6720 and launched x64dbg PID 19388. x64dbg reported “Unable to open process 6720.” The status JSONL confirms the selected PID and launcher path. A later process snapshot still found both PIDs alive, ruling out an exited-process race.
- Queried token elevation for EpicSeven PID 6720, x64dbg PID 19388, and its PowerShell parent PID 19364. All three were elevated. `xhunter2` was a running kernel driver, and `C:\Windows\xhunter2.sys` had a valid Wellbia.com signature and file version 2026.9.16.465. This makes Wellbia process-handle filtering the leading explanation, though the driver callback has not been directly observed.
- Added a version-pinned loader observer for Wellbia loader 2026.9.22.469, SHA-256 `42495a94a35a8744d62eb9ab520ed9bcfa4b244a3cf25fd5bd2fb20ac6a544c2`. Its x64dbg script logs `CreateProcessW` and `CreateProcessInternalW` arguments. PowerShell parsing and the loader-hash dry run passed. Live loader attachment remains untested.

### Elysium runtime logs, 2026-12-12

- Read the user's `D:\Cheats\elysium\loader_debug.log` and `C:\E7Cheat\payload.log`. The loader reports a live driver, manual mapping, APC queue/arming, `userFired=0xAC2BEEF0`, and `VERDICT: INIT COMPLETE`. The payload log reports the Lua engine getter at RVA `0xC5BD20`, a resolved Lua chain, a ready render menu, battle unit counts, and active stat/enval writes. This proves the Elysium payload initialized and observed battle state; it does not prove the local STOVE gateway path was used.
- The loader PE is x64 and has `.vmp0`/`.vmp1` sections with high entropy, a sparse import table, and runtime-loading/crypto imports. Static strings do not expose its payload or a conventional `OpenProcess`/`WriteProcessMemory` chain. The evidence suggests packing/virtualization, not specifically that the activation key decrypts the payload.
- The owner confirmed this battle used official STOVE. The latest workspace TUN log ended at 23:58 on Dec 11, before the payload log ended at 00:09 on Dec 12. The Elysium run therefore provides an official-session baseline, not evidence that the local gateway passed the black screen.
- The pasted x64dbg output showed `Unable to open process 9676`, followed by a direct `EpicSeven.exe` launch after F9. A process snapshot identified separate game PIDs: the STOVE game was a child of loader PID 9676, while another game process was a child of x64dbg PID 6080. Updated both observers to use a per-run `-userdir` so a failed attach cannot reuse the old database/profile. This change passed static PowerShell parsing and dry-run validation.
- Queried the System log and found Service Control Manager event 7045 at 00:06:35 for a demand-start kernel driver `WinMem.sys` in `%LOCALAPPDATA%\Temp`. The service and file were removed after the run, so the binary and its device interface are not available for static inspection. Added `tools/Capture-ElysiumKernelDriver.ps1` to copy and hash the transient driver during one test. Its syntax and loader-hash dry run passed.

### GitHub handoff refresh, 2026-12-12

- Added `docs/research/交接文档-2026-12-12.md` as the current single entry point. Updated README, the project profile and evidence rows E55/E56. Marked the Dec 10 handoff as historical because it contains obsolete x64dbg/F9 instructions.
- The next owner test is now explicit: inject Elysium during the local-TUN black screen while `Capture-ElysiumKernelDriver.ps1` waits for the transient driver. The previously completed Elysium battle is recorded only as an official-STOVE baseline.
- Validation passed: GatewayChecks, .NET Release build with zero warnings/errors, all 10 compiled TCP/3333 integration requests, Python syntax, PowerShell AST parsing, driver/observer dry runs, active-plan format validation, local Markdown links, secret-pattern scan, and `git diff --check`.
- `origin/main` matched local `main` before this update. The repository changes are ready to commit and push; no live `WinMem.sys` capture or local-client acceptance is claimed.
