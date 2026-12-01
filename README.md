# DB Browser for SQLite (Qt6 Fork)

![DB Browser for SQLite Screenshot](images/sqlitebrowser.png "DB Browser for SQLite Screenshot")

An actively maintained **Qt6 / C++17** fork of _DB Browser for SQLite_ (DB4S), bringing modern Qt6 compatibility, critical crash fixes, architectural cleanups, and numerous quality-of-life enhancements over the unmaintained upstream version.

## Table of Contents

- [What it is](#what-it-is)
- [What it is not](#what-it-is-not)
- [What's New in This Fork](#whats-new-in-this-fork)
  - [Qt6 & C++17 Migration](#qt6--c17-migration)
  - [Key Bug & Crash Fixes](#key-bug--crash-fixes)
  - [SQL Editor & Query Execution](#sql-editor--query-execution)
  - [Data Browser & Cell Editing](#data-browser--cell-editing)
  - [Schema, CSV/TSV & Project Improvements](#schema-csvtsv--project-improvements)
  - [Architecture, Testing & CI](#architecture-testing--ci)
- [Building from Source](#building-from-source)
- [License](#license)

## What it is

_DB Browser for SQLite_ (DB4S) is a visual, open-source tool to create, design, and edit database files compatible with SQLite.

DB4S is for users and developers who want to create, search, and edit databases using a familiar spreadsheet-like interface, without needing to memorize SQL commands for routine tasks.

Controls and wizards are available to:

* Create and compact database files
* Create, define, modify, and delete tables (including generated columns)
* Create, define, and delete indexes
* Browse, edit, add, and delete records
* Search and filter records
* Import and export records as text
* Import and export tables from/to CSV files
* Import and export databases from/to SQL dump files
* Issue SQL queries and inspect the results
* Examine a log of all SQL commands issued by the application
* Plot simple graphs based on table or query data

## What it is not

Even though DB4S comes with a spreadsheet-like interface, it is not meant to replace your spreadsheet application. It focuses on being a reliable, fast, and practical frontend for SQLite databases.

## What's New in This Fork

This fork builds upon the original DB4S codebase with a full Qt6 migration, dozens of bug fixes, and enhancements that never landed in the stalled upstream project.

### Qt6 & C++17 Migration

* **Full Qt6 cutover**: Dropped legacy Qt5 support and migrated the build system and codebase to **Qt6** and **C++17**.
* **Removed `Qt6Core5Compat` / `QTextCodec`**: Replaced deprecated Qt5 compatibility APIs with native Qt6 equivalents.
* **Modernized UI connections & deprecations**: Dropped legacy `uic` string-based signal/slot connections and resolved Qt6 deprecation warnings across the codebase and test suite.

### Key Bug & Crash Fixes

* **Priority crash fixes**: Resolved crashes in the Edit Table dialog, SQL editor (`ExtendedScintilla`), and table model, as well as double-closing the `sqlite3` handle during database creation.
* **Uncached row paste crash**: Fixed an `std::out_of_range` crash when pasting into rows not yet loaded into the sparse table cache.
* **Cell editor re-entrancy & clipboard fixes**: Fixed cell editor prompt re-entrancy issues, clipboard quote parsing, and paste range warnings.
* **Foreign key & constraint renames**: Fixed an iterator bug where renaming a column could skip updating subsequent foreign keys; `CHECK` constraint expressions are now updated on column rename as well.
* **Large tables & error reporting**: Prevented row count integer wrap-around on tables with more than `INT_MAX` rows, and properly surfaced query preparation errors in `RowLoader` instead of silently showing an empty table.
* **Broken project files**: Prevented hangs when opening malformed project files and allowed empty settings files.

### SQL Editor & Query Execution

* **`WITH ... INSERT ... RETURNING` & `VALUES` queries**: Fixed execution and result display for CTE `RETURNING` statements and standalone `VALUES` queries.
* **Sortable query results**: Click any column header in the Execute SQL results view to sort results.
* **`EXPLAIN QUERY PLAN` tree view**: Displays query plan details as an indented tree for easier reading.
* **Statement detection & line execution**: Correctly detects statement types despite leading comments, fixes executing the current line without running the next line's statement, and fixes line/selection execution following multibyte characters.
* **Editor ergonomics**: Added an option to comment/uncomment lines by clicking their line numbers, plus additional zoom shortcuts and zoom reset.

### Data Browser & Cell Editing

* **JSONB viewer**: Detects SQLite JSONB blobs (SQLite 3.45+) and renders them as readable JSON in the Edit Cell dock.
* **Small BLOBs as hex**: Added an option to display small BLOB values as hex strings directly in table cells.
* **Sorting & column management**: Added an option to cycle column header sorting through ascending, descending, and none; added "Resize columns to contents" to the column menu; preserved Browse Data column settings across schema changes; and showed column numbers in header tooltips.
* **Formatting & layout**: Added preferences for data browser row padding and displaying numbers in the system number format.
* **Record & clipboard improvements**: Added keyboard shortcuts for New Record, Delete Record, and Revert Changes; preserved binary data as BLOB when pasting multiple cells; fixed Duplicate Record for composite `WITHOUT ROWID` keys and `UNIQUE` columns; and avoided quoting numbers in exact-match filters.

### Schema, CSV/TSV & Project Improvements

* **Generated columns in Edit Table**: Full UI support for creating and editing `VIRTUAL` and `STORED` generated columns.
* **Multi-object deletion**: Select and delete multiple database objects at once with dependency-ordered `DROP` statements.
* **`ON CONFLICT` clauses**: Added parsing and preservation of `ON CONFLICT` clauses on table `CHECK`, `NULL`, and index constraints.
* **CSV/TSV import & export**:
  * Improved RFC 4180 compliance and proper quoting of Unicode line breaks in CSV/TSV export.
  * Added options to match CSV columns to table columns by name, skip leading rows on import, choose target schema on import, and import quoted CSV values as text.
  * Added detection for incomplete writes during CSV and JSON export.
* **Project loading**: Automatically refreshes browser tabs when loading a project file.

### Architecture, Testing & CI

* **Core refactoring**: Extracted `ProjectFile` and `SqlExecutionController` into a dedicated `db4s_core` library and wired `MainWindow::executeQuery` through the controller with hardened bounds checks.
* **Expanded test suite**: Added `add_db4s_test()` CMake helper and automated regression tests covering table models, Edit Table dialog, Edit Cell / JSONB, SQL execution, and SQL objects.
* **Sanitizers & Release CI**: Added an AddressSanitizer/UndefinedBehaviorSanitizer (ASan/UBSan) GitHub Actions workflow and a release build workflow targeting Windows x64 (`.exe` + `.zip`) and Ubuntu 26.04 x64.

## Building from Source

### Prerequisites

* A C++17-compatible compiler (GCC, Clang, or MSVC)
* **CMake** (3.16+)
* **Qt 6** (`Core`, `Gui`, `Widgets`, `Network`, `PrintSupport`, `Concurrent`, `LinguistTools`, `Test`)
* **SQLite 3** (or SQLCipher) development headers and libraries

### Build Steps

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

To build and run the test suite:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug -DENABLE_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## License

See the [LICENSE](LICENSE) file for licensing information.
