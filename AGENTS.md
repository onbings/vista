# evs-hwfw-ecafa – Agent Instructions

Scoped `AGENTS.md` files (for example `code/sources/evs-hwfw-ecafa-lib/AGENTS.md`
and `environment/AGENTS.md`) add rules for their directory and take precedence there.

## 1. Namespaces

Every library produced in this repository defines its namespace through macros in
a small header named after the lib (reference: `evs-hwfw-ecafa-lib/include/evs-hwfw-ecafa/ecafa.h`).

```cpp
#define ECAFA EVS::HwFw::Ecafa
// clang-format off
#define BEGIN_ECAFA_NAMESPACE() namespace EVS::HwFw::Ecafa {
#define END_ECAFA_NAMESPACE() }
// clang-format on
#define USE_ECAFA_NAMESPACE() using namespace ECAFA;
#define ILF EVS::HwFw::Ilf
```

| Lib | Header | Macros | Namespace |
| --- | --- | --- | --- |
| evs-hwfw-ecafa-lib | `ecafa.h` | `ECAFA`, `BEGIN_/END_ECAFA_NAMESPACE()` | `EVS::HwFw::Ecafa` |
| evs-hwfw-npp-io | `npp-io.h` | `NPPIO`, `BEGIN_/END_NPPIO_NAMESPACE()` | `EVS::HwFw::NppIo` |
| evs-hwfw-mm-generator | `mm-generator.h` | `MMGENERATOR`, `BEGIN_/END_MMGENERATOR_NAMESPACE()` | `EVS::HwFw::MmGenerator` |

Rules:
- Wrap declarations with `BEGIN_X_NAMESPACE()` / `END_X_NAMESPACE()`; never write
  `namespace EVS::HwFw::...` by hand outside that header.
- Refer to symbols from outside the namespace with `X::` (e.g. `NPPIO::Server`);
  use `USE_X_NAMESPACE()` in `.cpp` files/executables if convenient.
- Sub-namespaces are plain nested `namespace Protocol {}` inside the macros.
- Use `ILF::` for the ILF logging framework.
- **Only for libs produced here.** Leave external libs untouched
  (`boost::beast::flat_buffer`, `evs::hwfw::npp::...`, `std::`...). The legacy xts
  namespaces in `evs-hwfw-emul-core-services` (`evs::hwfw::xts::core_services`) stay as is.
- New lib → create its `<lib>.h` with the same macro set first.

## 2. Coding conventions

The rules below apply to every code file of the project:

- LF line endings, final newline, format with the root `.clang-format`.
- One final `return` per function; no exceptions for control flow (catch at library
  boundaries and convert to status/log/counters).
- Names: class members `m` prefix (`mpsX` shared_ptr, `mpuX` unique_ptr);
  **struct members have no prefix** (`StatusMessage::UptimeMs`); parameters `_` prefix;
  callbacks `On...`; owned virtuals `V_...`;
  type suffix on variables and parameters: `_S` / `_SV` (`std::string` /
  `std::string_view`), `_i` (`int`), `_B` (`bool`), `_U8`, `_S8`, `_U16`, `_S16`,
  `_U32`, `_S32`, `_U64`, `_S64`   (sized integers), no suffix for `size_t` or aliases whose underlying type may
  change (for example `TimeStamp`), `_lf` (`double`), `_f` (`float`),
  `_c` (`char`); `Item_S`, `Count_i`, `_index_i`. Do not use `long double`.
  Returned local result variable: `Rts` (`Rts_i`, `Rts_S`...), single `return Rts_i;`.
- `S_` prefix only for what is really `static`: static member functions/data, and
  static (non-const) variables. Its type suffix is dropped when it is not an obvious
  scalar (`S_Leave` is a `std::atomic<bool>`, not `S_Leave_B`).
  Functions in an anonymous namespace are **not** static keyword uses: no `S_`
  (`OnSignal`, `RunEventLoop`, `Run`).
- Constants are written in upper case without type suffix or prefix
  (`DEFAULT_ADDRESS`, `DEFAULT_PORT`), whether `constexpr`/`const` or `#define`.
  This also applies to `const` locals (`CONTROL_ENDPOINT`).
- Test/demo micro tools (e.g. `evs-hwfw-ecafa-writer`): keep them minimal; no
  class around signals (plain `OnSignal` + `S_` atomic flag), no option struct or helper
  layering, as few lines as possible.
- Rename an existing identifier only when asked; the user's manual corrections of
  generated code are the reference for these rules.
- Locals declared at the top of the function (loop variables before the loop); use a small
  inner scope only when lifetime requires it (lock guards, Cap'n Proto readers) and never
  extend a lock lifetime to satisfy declaration placement.
- Explicit types over `auto`: never `auto` for POD/scalars; `auto` is tolerated only for
  complex types that obscure the code (iterators, `std::chrono` expressions...).
- Prefer named methods and straightforward control flow over lambdas, variadic templates
  or elaborate generic abstractions.
- Header/source file names: lib prefix + snake_case with `_`, never `-`
  (`ecafa_session_server_adapter.h`, `ecafa_session_server_adapter.cpp`). Existing files
  with `-` (npp-io, mm-generator) stay as they are until asked.
  Public headers are included as `<evs-hwfw-<lib>/<file>.h>`.
- A class is named after its file: `ecafa_session_server_adapter.h/.cpp` defines
  `EcafaSessionServerAdapter` (PascalCase of the file name). Its parameter struct, if any, follows
  the same base name (`ECAFA_SESSION_SERVER_ADAPTER_PARAM`).
- Variables holding an instance, pointer or reference of a class or struct are named after
  that type: `puEcafaSessionServerAdapter` (`std::unique_ptr<EcafaSessionServerAdapter>`),
  `mEcafaSessionServerAdapterParam_X` (`ECAFA_SESSION_SERVER_ADAPTER_PARAM`), e.g.
  `Connection_X.puEcafaSessionServerAdapter = std::make_unique<EcafaSessionServerAdapter>(EcafaSessionServerAdapterParam_X);`.
- Observability: each lib exposes a stats struct with a thread-safe snapshot
  (`EcafaServerStats`, `NPPIO::ServerStats/ClientStats` via `GetStats()`), and logs
  with ILF `LOG_INFO` (lifecycle, what the lib does), `LOG_WARNING`, `LOG_ERROR`
  (every failure path) and `LOG_DEBUG` (details).
- Struct members have no default member initializers (`= nullptr`, `= 0`): the struct
  gets a constructor that calls a `Reset()` method, and `Reset()` sets every member.
  Applies to structs holding pointers or state, e.g.:

  ```cpp
  struct CONNECTION
  {
    std::unique_ptr<EcafaSessionServerAdapter> puEcafaSessionServerAdapter;
    WebSocket *pControlSocket;
    WebSocket *pDataSocket;
    CONNECTION()
    {
      Reset();
    }
    void Reset()
    {
      puEcafaSessionServerAdapter = nullptr;
      pControlSocket = nullptr;
      pDataSocket = nullptr;
    }
  };
  ```
- Parenthesize every operand of a logical operator (`&&`, `||`):
  `if ((_rCommand.which() != eca::ControlCommand::INITIALIZE) && (!mSessionInfo_X.Initialized_B))`,
  not `if (_rCommand.which() != eca::ControlCommand::INITIALIZE && !mSessionInfo_X.Initialized_B)`.
- Never give a type suffix to a variable declared with `auto`; prefer an explicit type, and name
  the variable after what it really is (an array or a `std::pair` is not `rSize_U32`).
- Return a meaningful value when one exists: `bool` for operations that can succeed or fail;
  keep useful existing status codes. No invented status for pure notifications or
  framework-required `void` callbacks. Check or propagate failures.
- Explicit `throw` only in constructors. Catch at boundaries of throwing libraries
  (Cap'n Proto, callback invocation) and translate to status/logs/counters.
- Remove redundant `(void)` casts on variables that are actually used.
- Comment only what needs clarification.

> Note: `evs-hwfw-npp-io` and `evs-hwfw-mm-generator` apply the namespace, member,
> file-name, `V_`/`S_` and single-return rules. Overrides of external virtuals
> (npp, ILF) keep their mandated names. The same applies to the `evs-hwfw-emul-core-services`
> executable (`core-services-npp-io-server.cpp`) and the `ecafa-lib` core services client; its `customization/` and
> `config_file_parser.h` files keep the legacy xts style of the original branch.

## 3. Project overview

CMake + vcpkg monorepo (presets in `CMakePresets.json`, build dir `out/build/<preset>`).
All libs/tools are under `code/sources/`:

| Directory | Content |
| --- | --- |
| `evs-hwfw-ecafa-lib` | Main ECAFA library (ECA server, web server, stats) + unit tests |
| `evs-hwfw-ecafa`, `evs-hwfw-ecafa-service` | Aggregate package / service |

### Build and test

```console
$ cmake --preset all-pc-linux-debug -B out/build/all-pc-linux-debug
$ cd out/build/all-pc-linux-debug
$ cmake --build . --target <target> -j8        # binaries in binaries/bin
$ ctest                                        # or run <lib>-tests directly
```

Targets: `evs-hwfw-ecafa-lib` tests, `evs-hwfw-npp-io-tests`,
`evs-hwfw-emul-core-services`, `evs-hwfw-emul-ecafa-client`,
`evs-hwfw-emul-core-services-tests`, `evs-hwfw-mm-generator-tests`.

- Re-run the configure step after adding/renaming files listed in a `CMakeLists.txt`.
- Test output can contain binary data: use `grep -a`.
- npp-io tests use loopback port 29966 (~15 s); the emul server uses 127.0.0.1:9966.
  Don't run them in parallel with another instance.
- Always build and run the tests of every lib you touched; the full suite is ~70+ tests.

### VS Code

`.vscode/tasks.json` / `launch.json`: each executable normally has two entries,
prefix `LNX:` (local Linux) and `P6X:` (remote deploy + gdbserver on the P6X target).
`LNX:Client Qt C++` is the only exception. When adding an executable, add the build
task, the `P6X:Debug ...` deploy task, and both launch entries (plus tests variants).

### Working rules

- Prefer extending existing patterns over inventing new ones; keep changes surgical.
- Public headers: `include/evs-hwfw-<lib>/`; keep third-party types out of them when feasible.
- Keep docs in sync: lib `README.md`, `documentation/building.md`, root `README.md`
  "Components" section.
- Add/adjust unit tests for each behavior change (GoogleTest); check coverage with lcov when asked.
- Remaining legacy names (`ecafa_srp_server`, `Bha1`/`Bha2` in emul-core-services): SRP no
  longer exists in the project; don't propagate those names, rename only if asked.
- The user writes in French; answer in the user's language, concisely.

### Skills

Task-specific procedures are in `.github/skills/`:
- `build-and-test` – build/test commands and pitfalls.
