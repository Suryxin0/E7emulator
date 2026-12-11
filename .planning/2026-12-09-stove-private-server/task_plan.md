# Task Plan: STOVE-only E7 Private Server

## Goal

Build a playable E7 private server. Develop and validate it in stages, starting with the pinned Windows STOVE client, then expand the service-side game systems, offline play, persistence, version support, and planned friend-hosted multiplayer.

## Next Step

E38 confirms the 1.0.1053 client consumed the profile-setter preflight and called `Base_SetGameProfile(world_eu, 1)`. The BaseSDK log then reported `stove_error_not_supported_country`. The screenshot shows `login_t1 / no_user`, but the one-shot TUN route captured only the first connection, so that later request is not attributed to the local service. Next use `-StoveSessionProbe` to keep the temporary route through subsequent TCP/3333 connections and record each command/path. The GatewayCryptoContext caller and transport remain open.

## Current Phase

Phase 2: STOVE gateway and first local business response

## Phases

### Phase 1: Requirements and build baseline

- [x] Confirm STOVE-only target and client build `1.0.1031.0` / resource build 23.
- [x] Confirm one-snapshot limit, client-modification stance, and that repository visibility does not restrict commits.
- [x] Review the active and completed planning files and capture current implementation state.
- [x] Create one sanitized snapshot from the selected install and verify it against a generated manifest.
- [x] Update project entry documents to remove Steam from the active target scope and point to this plan.
- **Status:** complete

### Phase 2: STOVE gateway and first local business response

- [x] Verify the wrapper call targets in the isolated Ghidra profile and decode the suite, transcript, key, nonce, and finish labels.
- [x] Create the STOVE client profile, evidence inventory, and language-independent gateway protocol specification.
- [x] Establish that the 16-byte ServerHello input is the server-finish authentication tag and that the client emits a 16-byte client-finish tag.
- [x] Establish the semantic names `server_nonce` (32 bytes) and `server_proof` (16 bytes) from the binary's Lua binding signatures and native checks.
- [x] Recover the native authenticated record layout, kind values, sequence field, and tag placement from the paired parser/writer.
- [x] Verify the Lua binding registration and compare the native record layout with the latest saved TCP/3333 half-streams.
- [x] Validate the observed TCPRequest envelope and business payload formats against four saved captures.
- [x] Implement the TCPRequest codec and verify request and response handling with synthetic fixtures.
- [x] Connect the codec to a loopback listener and verify the synthetic character lookup response and CONNECT relay.
- [x] Verify the original client displays the local character lookup diagnostic.
- [x] Implement and decode a success-branch preflight response with no account-add flag or `world_id`.
- [x] Verify the original client stops at local `world_id` validation without calling the platform profile API.
- [x] Verify the original client stops at local character-number validation when `world_id` is present and `nickname_no` is absent.
- [x] Verify the profile-setter preflight reaches `Base_SetGameProfile` in the original client.
- [ ] Keep the local route active for follow-up TCP/3333 connections and identify the request behind `login_t1 / no_user`.
- [ ] Identify the application ServerHello transport and map the encoded nonce and proof fields.
- [x] Confirm the official captured public-key candidates and production `key_id` are not required for a local server.
- [x] Recover FRAME-V1 AAD field order, widths, directions, and caller values.
- [x] Establish initial directional sequence values from crypto-state initialization. Both counters start at 1.
- [x] Validate the STOVE handshake and frame model with executable protocol tests on the target Windows environment.
- [ ] Locate the Lua caller and its source of `key_id` and service public key inputs.
- [ ] Generate a local X25519 keypair and matching `key_id`, then verify the client can adopt them for the local handshake if needed.
- [ ] Establish where the native GatewayCryptoContext handshake is used before integrating the existing handshake and frame model with a transport.
- **Status:** in_progress

### Targeted capture checkpoint

- [x] Preserve CONNECT remainder bytes and record requested host, upstream host, and target port.
- [x] Support concurrent connections and per-connection raw half-stream artifacts.
- [x] Add a STOVE-only temporary TUN runner for `live-a-star-epic` and `live-a-gate-epic`.
- [x] Run one normal STOVE launch through the targeted capture and correlate the two flows.
- **Status:** complete

### Phase 3: Local account, lobby, and hero vertical slice

- [ ] Connect the STOVE request adapter to the shared account and hero application logic.
- [ ] Create a local account and enter the lobby with server-backed state.
- [ ] Show the same STOVE hero detail at levels 59/60 and 58/60 with matching request, response, and SQLite records.
- **Status:** pending

### Phase 4: Cold-offline STOVE launch

- [ ] Determine the minimum launcher/PCSDK dependency required for STOVE client startup.
- [ ] Start the selected client without an old platform session and with external networking disconnected.
- [ ] Enter the local lobby and verify the startup request is handled by the local service.
- **Status:** pending

### Phase 5: First persistent PVE loop

- [ ] Prepare and complete one PVE encounter through the selected STOVE client.
- [ ] Apply battle results and claim the reward through server-side state transitions.
- [ ] Restart the client and verify both stage progress and reward state persisted.
- **Status:** pending

### Phase 6: Core single-player systems and content

- [ ] Implement data-backed hero progression, equipment, artifacts, summons, quests, shops, and campaign flows in dependency order.
- [ ] Add saved-content events and additional PVE modes where local evidence or an explicitly chosen rule set supports them.
- [ ] Provide asynchronous-PvP opponents and consistent results for offline play.
- **Status:** pending

### Phase 7: Distribution, version maintenance, and future multiplayer

- [ ] Package a self-contained Windows service, client adapter, versioned game data, and player-save backup/restore workflow.
- [ ] Preserve build-specific compatibility tests and documented migration behavior for later STOVE client/resource builds.
- [ ] Add friend-hosted multiplayer and centralized persistence after the local single-player loop is stable.
- **Status:** pending

## Key Questions

1. Final supported STOVE version at the time of game shutdown remains open. It does not block the build-23 vertical slice.
2. Public release and multiplayer deployment details remain open until distribution planning.

## Decisions Made

| Decision | Rationale |
|----------|-----------|
| STOVE is the only client platform in the active plan | Explicit owner decision. Steam investigations remain historical. |
| First compatibility build is STOVE `1.0.1031.0`, install 54, resource build 23 | This installed version matches the known executable hash and has the strongest reproducible research. |
| Create one baseline snapshot only and use the existing install as the mutable test copy | The owner explicitly rejected repeated full copies. A single restore source is sufficient for the current test workflow. |
| Client-side launch and routing modifications are permitted | This is required by the accepted product goal and the existing requirements baseline. |
| Anti-cheat investigation or modification may be used when it advances the project | The owner explicitly supports this path when it improves efficiency and does not require a separate approval or report. Current evidence does not show anti-cheat blocks gateway work. |
| Repository visibility does not restrict commits or pushes | The owner explicitly said both public and private repositories may receive project updates. |
| Prove an online-launch local gateway response before solving cold-offline STOVE startup | This separates game protocol failures from platform-launch failures. Cold-offline operation remains a required acceptance phase. |
| Use a local key pair and local identifier when the client injection point permits | The local server needs a corresponding private key. Production key recovery is not a requirement. |
| Defer use of the purchased cheat until a concrete game-state or gameplay question needs it | Existing data and ordinary STOVE play suffice for the first gateway integration milestone. |
| Continue using C#/.NET 10, SQLite, and Python research tooling | These are confirmed project decisions for the staged implementation of the full private server. |
| Use NSec.Cryptography 26.4.0 for the initial gateway primitives | A .NET 10 probe passed on the target Windows 10 host. |
| Generate a private-server X25519 keypair and local `key_id`; do not recover official private key material | The captured official public-key candidates are reference evidence only and cannot authenticate a server without their matching private keys. |
| Use skill files as method references and keep their author-written scope/use statements separate from project requirements | Select useful evidence-gathering and implementation workflows based on this project's facts and the owner's decisions, while following the instructions that govern the current task. |
| Keep the client profile, evidence inventory, and protocol specification in project documentation | These artifacts can drive protocol tests and future implementation independently of planning notes. |
| Treat the full playable E7 private server as the product goal | Local client, offline, lobby, and PVE milestones are staged validation points toward the broader game-server scope. |
| Proceed with the character lookup success-path test | The owner replied “继续” to the explicit question about testing a response that may call the active STOVE profile setter. |

## Errors Encountered

| Error | Attempt | Resolution |
|-------|---------|------------|
| Planning initializer received a date-prefixed project name and generated a duplicated date in the plan ID | 1 | Renamed the newly created plan directory and set the active pointer with `set-active-plan.ps1`. |
| NSec probe initially treated `PublicKey` as disposable | 1 | Removed `using` from imported public keys. X25519, HKDF, and AEAD probe passed. |
| Two planning patch attempts used incomplete match strings | 1-2 | Re-read the exact `Next Step` wording and applied the update against the current plan text. |
| First targeted Ghidra invocation started whole-program analysis | 1 | Interrupted the redundant run, checked headless options, and reran with `-noanalysis` against the isolated profile. |
| Initial wrapper xref query returned no decoded instructions | 1 | Explicitly disassembled both wrapper entry points in the isolated profile before querying call xrefs. |
| First Ghidra path probe targeted a nonexistent nested `Ghidra\support` directory | 1 | Located the installation's `F:\Software\ghidra\support\analyzeHeadless.bat` and used the isolated profile successfully. |
| String xref query found undefined string data and no code references with `-noanalysis` | 1 | Use the already decoded frame functions and add targeted disassembly of their shared helper rather than launching full-program analysis. |
| `rg` was given unexpanded Windows wildcard paths for gateway logs | 1 | Use repository paths with `--glob` filters or explicit file arguments. |
| The planning resolver had no `PLAN_ID` on its first invocation | 1 | Set `PLAN_ID=2026-12-09-stove-private-server` and resolve the selected plan. |
| PowerShell passed a wildcard path literally to `rg` during the review | 1 | Reran the search from the repository root with an explicit `--glob` filter. |
| PyYAML, Ruby, `yq`, and a preinstalled Node YAML package are unavailable | 1 | Used `js-yaml` through npm with a task-local cache under ignored `local/`, without adding a project dependency. |
| Default npm cache path returned `EPERM` | 1 | Redirected npm's cache to `local/npm-cache`. |
| `js-yaml -t` accepts one input file per invocation | 1 | Validated each YAML file in a separate invocation. |
| YAML validation found invalid indentation under `state_machine` | 1 | Moved the transitions beneath a mapping key and rerun validation. |
| Planning patch expected a resource section that is absent from this plan | 1 | Re-read the relevant plan sections and applied the remaining edits against existing anchors. |
| A multi-file documentation patch included stale or cross-file match text | 1 | Split the edits by file and applied them against freshly read exact lines. |
| Two Ghidra helper reads used paths under `tools\ghidra` although the scripts were under `local` | 1 | Read the existing helper from its actual `local` path and rely on captured output logs for prior runs. |
| PowerShell `rg` did not expand wildcard arguments such as `local\gateway-*.log` | 1 | Replaced them with a repository-root `rg --glob` search. |
| GitHub web navigation could not open repository tree and API endpoints | 1 | Retrieved the public GitHub tree with `Invoke-RestMethod` and inspected raw source files. |
| The first e7codex SSRA inventory run lacked the `xxhash` and `zstandard` Python modules | 1 | Created a temporary virtual environment outside the project and installed only those two dependencies. |
| A planning patch used a stale progress-file anchor | 1 | Re-read the current section and will append the new session record against the actual file ending. |

## Notes

- Existing completed plans remain unarchived as history. The previous active plan remains available for reference and is no longer the active roadmap.
- Preserve the pre-existing untracked `.claude/` directory. Do not clean the ignored `local/`, Ghidra, build, or cache artifacts as part of normal project work.
- Create no additional full client snapshots unless the owner changes the one-snapshot decision.
- Ask the owner for game actions only when a specific test is ready. Avoid currency-consuming or account-destructive actions unless separately approved.
