# garrysmod-dasein-menustate

Credit: replica

Internal x64 Garry's Mod DLL that hooks Source engine / Lua interfaces and exposes a menu-state Lua API for scripting and runtime inspection.

> **Status:** Legacy codebase. Interfaces, signatures, and hooks target the Garry's Mod x64 Windows build and may require updates for newer game versions.

## Features

- **DLL injection entrypoint** - `DllMain` initializes on `DLL_PROCESS_ATTACH`.
- **Console logging** - allocates a console titled `Dasein x64` for debug/hook status output.
- **Source interface resolution** - resolves common Garry's Mod/Source interfaces, including:
  - Lua: `LUASHARED003`
  - Client: `VClientEntityList003`, `VClient017`, `VClientPrediction001`, `GameMovement001`
  - Engine: `VEngineClient015`, `VEngineModel016`, `VEngineRenderView014`, `VDebugOverlay003`, `GAMEEVENTSMANAGER002`, `VModelInfoClient006`, `EngineTraceClient003`
  - Materials/VGUI/Input: `VMaterialSystem080`, `VGUI_Surface030`, `VGUI_Panel009`, `InputSystemVersion001`, `VEngineCvar007`
  - Direct3D9 device pointer (pattern-based)
- **MinHook-based detours** - creates VMT and signature hooks for engine/game functions.
- **Menu-state Lua hook bridge** - dispatches selected engine events into Garry's Mod menu Lua via `hook.Call`.
- **RunString interception** - `RunStringEx` hook can inspect/override code run through Lua interfaces before execution.
- **Lua VM event suppression** - optional `lj_vmevent_call` suppression flag for LuaJIT VM event control.
- **Menu-state Lua API** - registers `dasein`/utility tables in menu state with functions for Lua state access, script loading, ConVar flags, and entity list queries.
- **Lua class/metatable scaffolding** - creates metatypes for `CUserCmd` and `Entity` with exposed/native method bindings declared in headers.

## Hooked Events / Detours

| Hook | Purpose | Menu Lua hook |
|---|---|---|
| `CLuaShared->CreateLuaInterface` | Tracks Lua interface creation | `CreateLuaInterface(state, isNew)` |
| `CLuaShared->CloseLuaInterface` | Tracks Lua interface shutdown | `CloseLuaInterface(state)` |
| `CLuaInterface->RunStringEx` | Intercepts Lua code execution; can replace code when hook returns string | `RunStringEx(state, filename, code)` |
| `VPanelWrapper->PaintTraverse` | VGUI panel paint traversal | `PaintTraverse(panelName)` |
| `CMatSystemSurface->OnScreenSizeChanged` | Surface resize notification | `OnScreenSizeChanged(oldW, oldH, newW, newH)` |
| `CMatSystemSurface->PaintTraverseEx` | Surface paint traversal | `PaintTraverseEx(panelName)` |
| `CNetChan->SendNetMsg` | Net message send observation | `SendNetMsg(forceReliable, voice)` |
| `CHLClient->CreateMove` | Post client create move | `PostCreateMove(seq, sampleTime, active)` |
| `CHLClient->FrameStageNotify` | Frame stage notification | `FrameStageNotify(stage)` |
| `ClientModeShared->OverrideView` | View override; can modify origin/angles/fov from hook returns | `OverrideView(origin, angles, fov)` |
| `ClientModeShared->CreateMove` | Pre create move with usercmd | `PreCreateMove(cmd)` |
| `MakeLuaNULLEntity` | NULL entity creation notification | `MakeLuaNULLEntity()` |
| `lj_vmevent_call` | LuaJIT VM event suppression when enabled | n/a |
| `IDirect3DDevice9->EndScene` / `Present` | D3D9 render hooks (present in code, currently commented out) | `EndScene` / `GameOverlayEndScene` / `RenderPresent` |

## Menu-State Lua API

The DLL initializes menu-state globals/tables during startup.

### `luaState`

| Function | Description |
|---|---|
| `PushSpecial(id)` | Pushes a Lua special table/value. |
| `LoadString(state, code)` | Loads and runs code in a target Lua state with a `dasein` environment. |
| `RunStringEx(state, code, [filename], [printErrors])` | Runs code in a target Lua state via `RunStringEx`. |
| `SupressVMEvents(bool)` | Enables/disables LuaJIT VM event suppression hook behavior. |

### `conVar`

| Function | Description |
|---|---|
| `GetFlags(name)` | Returns ConVar flags, or `0` if not found. |
| `SetFlags(name, flags)` | Sets ConVar flags; returns previous flags or `false` if not found. |

### `entitylist`

| Function | Description |
|---|---|
| `GetEntity(index)` | Returns entity userdata for client entity index, or `nil`. |
| `GetCount([includeNonNetworkable])` | Returns client entity count. |
| `GetHighestEntityIndex()` | Declared in headers; returns highest client entity index. |

## Project Layout

```text
.
├── Dasein64.sln                # Visual Studio solution
├── Dasein64.vcxproj             # Visual Studio project (x64)
├── include/                     # SDK headers, interfaces, hack declarations
│   ├── Hack.h
│   ├── hack/                    # Hook/Lua/interface declarations
│   ├── garrys-mod/lua/          # Garry's Mod Lua interface headers
│   └── source-engine/           # Source engine type/interface headers
├── source/                      # Implementation
│   ├── Main.cpp                 # DllMain
│   ├── Hack.cpp                 # Initialization / deinitialization
│   ├── hack/                    # Active hook/interface/Lua state implementation
│   └── ...
├── third-party/                 # Third-party dependencies (e.g. MinHook)
└── LICENSE                      # Unlicense
```

## Building

This repository contains a Visual Studio C++ project:

1. Open `Dasein64.sln` in Visual Studio.
2. Select an x64 configuration.
3. Build the solution.
4. Inject the produced DLL into the Garry's Mod x64 process using your preferred injector.

### Dependencies / Expectations

- Windows + Visual Studio with C++ toolchain.
- Garry's Mod x64 client.
- Direct3D9 SDK/lib availability as referenced by the project.
- MinHook (included under `third-party/`).

## Usage Notes

- The DLL targets the **menu Lua state** for hook dispatch and startup API registration.
- Hook signatures/patterns are version-sensitive; broken patterns may prevent hook creation or cause instability.
- Use in environments where you have permission to inject and modify the game process.
- This project is low-level and can crash the game if interfaces, offsets, or signatures are incorrect.

## License

Released into the public domain under [The Unlicense](LICENSE).
