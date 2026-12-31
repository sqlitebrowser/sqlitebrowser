include_directories("${CMAKE_CURRENT_BINARY_DIR}" ..)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(${QT_MAJOR} REQUIRED COMPONENTS Test Widgets)
if(QT_MAJOR STREQUAL "Qt6")
    find_package(Qt6 REQUIRED COMPONENTS Core5Compat)
    set(QT5_COMPAT Qt6::Core5Compat)
endif()

# test-sqlobjects

set(TESTSQLOBJECTS_SRC
    ../sql/sqlitetypes.cpp
    ../sql/Query.cpp
    ../sql/ObjectIdentifier.cpp
    testsqlobjects.cpp
    ../sql/parser/ParserDriver.cpp
    ../sql/parser/sqlite3_lexer.cpp
    ../sql/parser/sqlite3_parser.cpp
)

set(TESTSQLOBJECTS_HDR
    ../sql/sqlitetypes.h
    ../sql/Query.h
    ../sql/ObjectIdentifier.h
    ../sql/parser/ParserDriver.h
    ../sql/parser/sqlite3_lexer.h
    ../sql/parser/sqlite3_location.h
    ../sql/parser/sqlite3_parser.hpp
    testsqlobjects.h
)

add_executable(test-sqlobjects ${TESTSQLOBJECTS_HDR} ${TESTSQLOBJECTS_SRC})
target_link_libraries(test-sqlobjects ${QT_MAJOR}::Test)
add_test(NAME test-sqlobjects COMMAND $<TARGET_FILE:test-sqlobjects>)

# test-import

set(TESTIMPORT_SRC
    ../csvparser.cpp
    TestImport.cpp
)

set(TESTIMPORT_MOC_HDR
    TestImport.h
)

add_executable(test-import ${TESTIMPORT_MOC_HDR} ${TESTIMPORT_SRC})
target_link_libraries(test-import ${QT_MAJOR}::Test)
add_test(NAME test-import COMMAND $<TARGET_FILE:test-import>)

# test regex

set(TESTREGEX_SRC
    TestRegex.cpp
    ../Data.cpp
)

set(TESTREGEX_HDR
    ../Data.h
    TestRegex.h
)

add_executable(test-regex ${TESTREGEX_HDR} ${TESTREGEX_SRC})
target_link_libraries(test-regex ${QT_MAJOR}::Test ${QT_MAJOR}::Widgets ${QT5_COMPAT})
add_test(NAME test-regex COMMAND $<TARGET_FILE:test-regex>)

# test global filter

set(TESTGLOBALFILTER_SRC
    TestGlobalFilter.cpp
    GlobalFilterTestSupport.cpp
    ../GlobalFilter.cpp
    ../CondFormat.cpp
    ../Data.cpp
    ../Settings.cpp
    ../sql/Query.cpp
    ../sql/ObjectIdentifier.cpp
)

set(TESTGLOBALFILTER_HDR
    TestGlobalFilter.h
    ../GlobalFilter.h
    ../CondFormat.h
    ../Data.h
    ../Settings.h
    ../sql/Query.h
    ../sql/ObjectIdentifier.h
)

add_executable(test-global-filter ${TESTGLOBALFILTER_HDR} ${TESTGLOBALFILTER_SRC})
target_link_libraries(test-global-filter ${QT_MAJOR}::Test ${QT_MAJOR}::Widgets ${LIBSQLITE_NAME} ${QT5_COMPAT})
add_test(NAME test-global-filter COMMAND $<TARGET_FILE:test-global-filter>)
if(WIN32)
    set(_gf_extra_paths "")
    foreach(_p IN LISTS CMAKE_PREFIX_PATH)
        list(APPEND _gf_extra_paths "${_p}" "${_p}/bin")
        # OpenSSL 3 Universal installer layout: bin/x86, bin/x64
        if(CMAKE_SIZEOF_VOID_P EQUAL 8)
            list(APPEND _gf_extra_paths "${_p}/bin/x64")
        else()
            list(APPEND _gf_extra_paths "${_p}/bin/x86")
        endif()
    endforeach()
    # SQLite and SQLCipher are built as DLLs in the CMake prefix by the Windows CI jobs.
    string(REPLACE ";" "\\;" TESTGLOBALFILTER_PATH "${_gf_extra_paths};$ENV{PATH}")
    set_tests_properties(test-global-filter PROPERTIES ENVIRONMENT "PATH=${TESTGLOBALFILTER_PATH}")
endif()

# test drop order

set(TESTDROPORDER_SRC
    TestDropOrder.cpp
    ../sql/DropOrder.cpp
    ../sql/ObjectIdentifier.cpp
)

set(TESTDROPORDER_HDR
    TestDropOrder.h
    ../sql/DropOrder.h
    ../sql/ObjectIdentifier.h
)

add_executable(test-drop-order ${TESTDROPORDER_HDR} ${TESTDROPORDER_SRC})
if(QT_MAJOR STREQUAL "Qt6")
    set_target_properties(test-drop-order PROPERTIES
        AUTOUIC_OPTIONS "--connections=string"
    )
endif()
target_link_libraries(test-drop-order ${QT_MAJOR}::Test ${LIBSQLITE_NAME})
add_test(NAME test-drop-order COMMAND $<TARGET_FILE:test-drop-order>)
set_tests_properties(test-drop-order PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
if(WIN32)
    set(_do_extra_paths "")
    foreach(_p IN LISTS CMAKE_PREFIX_PATH)
        list(APPEND _do_extra_paths "${_p}" "${_p}/bin")
        # OpenSSL 3 Universal installer layout: bin/x86, bin/x64
        if(CMAKE_SIZEOF_VOID_P EQUAL 8)
            list(APPEND _do_extra_paths "${_p}/bin/x64")
        else()
            list(APPEND _do_extra_paths "${_p}/bin/x86")
        endif()
    endforeach()
    # SQLite and SQLCipher are built as DLLs in the CMake prefix by the Windows CI jobs.
    string(REPLACE ";" "\\;" TESTDROPORDER_PATH "${_do_extra_paths};$ENV{PATH}")
    set_tests_properties(test-drop-order PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen;PATH=${TESTDROPORDER_PATH}")
endif()

# test cache

set(TESTCACHE_SRC
    TestRowCache.cpp
)

set(TESTCACHE_HDR
    TestRowCache.h
)

add_executable(test-cache ${TESTCACHE_HDR} ${TESTCACHE_SRC})
target_link_libraries(test-cache ${QT_MAJOR}::Test)
add_test(NAME test-cache COMMAND $<TARGET_FILE:test-cache>)

# test table model

set(TESTTABLEMODEL_SRC
    TestTableModel.cpp
    ../sqlitetablemodel.cpp
    ../RowLoader.cpp
    ../RunSql.cpp
    ../sqlitedb.cpp
    ../CipherSettings.cpp
    ../CipherDialog.cpp
    ../CondFormat.cpp
    ../Data.cpp
    ../Settings.cpp
    ../sql/sqlitetypes.cpp
    ../sql/Query.cpp
    ../sql/ObjectIdentifier.cpp
    ../sql/parser/ParserDriver.cpp
    ../sql/parser/sqlite3_lexer.cpp
    ../sql/parser/sqlite3_parser.cpp
)

set(TESTTABLEMODEL_HDR
    TestTableModel.h
)

add_executable(test-table-model ${TESTTABLEMODEL_HDR} ${TESTTABLEMODEL_SRC})
target_link_libraries(test-table-model ${QT_MAJOR}::Test ${QT_MAJOR}::Widgets ${QT_MAJOR}::Concurrent ${LIBSQLITE_NAME} ${QT5_COMPAT})
if(QT_MAJOR STREQUAL "Qt6")
    # Same as for the main target: the .ui files connect to slots that only exist in Qt5 unless connections are by string
    set_target_properties(test-table-model PROPERTIES AUTOUIC_OPTIONS "--connections=string")
endif()
add_test(NAME test-table-model COMMAND $<TARGET_FILE:test-table-model>)
if(WIN32)
    # Like test-global-filter, this needs to find the SQLite DLL built by the CI jobs
    set_tests_properties(test-table-model PROPERTIES ENVIRONMENT "PATH=${TESTGLOBALFILTER_PATH}")
endif()

# test import csv dialog

set(TESTIMPORTCSVDIALOG_SRC
    TestImportCsvDialog.cpp
    ../ImportCsvDialog.cpp
    ../csvparser.cpp
    ../sqlitedb.cpp
    ../sqlitetablemodel.cpp
    ../RowLoader.cpp
    ../CipherDialog.cpp
    ../CipherSettings.cpp
    ../CondFormat.cpp
    ../Data.cpp
    ../Settings.cpp
    ../sql/sqlitetypes.cpp
    ../sql/Query.cpp
    ../sql/ObjectIdentifier.cpp
    ../sql/parser/ParserDriver.cpp
    ../sql/parser/sqlite3_lexer.cpp
    ../sql/parser/sqlite3_parser.cpp
)

set(TESTIMPORTCSVDIALOG_HDR
    TestImportCsvDialog.h
    ../ImportCsvDialog.h
    ../csvparser.h
    ../sqlitedb.h
    ../sqlitetablemodel.h
    ../RowLoader.h
    ../RowCache.h
    ../CipherDialog.h
    ../CipherSettings.h
    ../CondFormat.h
    ../Data.h
    ../Settings.h
    ../sql/sqlitetypes.h
    ../sql/Query.h
    ../sql/ObjectIdentifier.h
    ../sql/parser/ParserDriver.h
    ../sql/parser/sqlite3_lexer.h
    ../sql/parser/sqlite3_location.h
    ../sql/parser/sqlite3_parser.hpp
)

add_executable(test-import-csv-dialog ${TESTIMPORTCSVDIALOG_HDR} ${TESTIMPORTCSVDIALOG_SRC} ../ImportCsvDialog.ui ../CipherDialog.ui)
target_include_directories(test-import-csv-dialog SYSTEM PRIVATE ${CMAKE_SOURCE_DIR}/libs/json)
if(QT_MAJOR STREQUAL "Qt6")
    set_target_properties(test-import-csv-dialog PROPERTIES AUTOUIC_OPTIONS "--connections=string")
endif()
target_link_libraries(test-import-csv-dialog ${QT_MAJOR}::Test ${QT_MAJOR}::Widgets ${QT_MAJOR}::Concurrent ${LIBSQLITE_NAME} ${QT5_COMPAT})
add_test(NAME test-import-csv-dialog COMMAND $<TARGET_FILE:test-import-csv-dialog>)
if(WIN32)
    set(_icd_extra_paths "")
    foreach(_p IN LISTS CMAKE_PREFIX_PATH)
        list(APPEND _icd_extra_paths "${_p}" "${_p}/bin")
        # OpenSSL 3 Universal installer layout: bin/x86, bin/x64
        if(CMAKE_SIZEOF_VOID_P EQUAL 8)
            list(APPEND _icd_extra_paths "${_p}/bin/x64")
        else()
            list(APPEND _icd_extra_paths "${_p}/bin/x86")
        endif()
    endforeach()
    # SQLite and SQLCipher are built as DLLs in the CMake prefix by the Windows CI jobs.
    string(REPLACE ";" "\;" TESTIMPORTCSVDIALOG_PATH "${_icd_extra_paths};$ENV{PATH}")
    set_tests_properties(test-import-csv-dialog PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen;PATH=${TESTIMPORTCSVDIALOG_PATH}")
else()
    set_tests_properties(test-import-csv-dialog PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endif()

# test edit table dialog

set(TESTEDITTABLEDIALOG_SRC
    TestEditTableDialog.cpp
    ../EditTableDialog.cpp
    ../ForeignKeyEditorDelegate.cpp
    ../SelectItemsPopup.cpp
    ../sqltextedit.cpp
    ../ExtendedScintilla.cpp
    ../FindReplaceDialog.cpp
    ../SqlUiLexer.cpp
    ../sqlitedb.cpp
    ../sqlitetablemodel.cpp
    ../RowLoader.cpp
    ../CipherDialog.cpp
    ../CipherSettings.cpp
    ../CondFormat.cpp
    ../Data.cpp
    ../Settings.cpp
    ../sql/sqlitetypes.cpp
    ../sql/Query.cpp
    ../sql/ObjectIdentifier.cpp
    ../sql/parser/ParserDriver.cpp
    ../sql/parser/sqlite3_lexer.cpp
    ../sql/parser/sqlite3_parser.cpp
)

add_executable(test-edit-table-dialog TestEditTableDialog.h ${TESTEDITTABLEDIALOG_SRC})
if(QT_MAJOR STREQUAL "Qt6")
    set_target_properties(test-edit-table-dialog PROPERTIES AUTOUIC_OPTIONS "--connections=string")
endif()
target_link_libraries(test-edit-table-dialog ${QT_MAJOR}::Test ${QT_MAJOR}::Widgets ${QT_MAJOR}::Concurrent ${QT_MAJOR}::PrintSupport QScintilla::QScintilla ${LIBSQLITE_NAME} ${QT5_COMPAT})
add_test(NAME test-edit-table-dialog COMMAND $<TARGET_FILE:test-edit-table-dialog>)
if(WIN32)
    # Like test-import-csv-dialog, this needs to find the SQLite DLL built by the CI jobs
    set_tests_properties(test-edit-table-dialog PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen;PATH=${TESTIMPORTCSVDIALOG_PATH}")
else()
    set_tests_properties(test-edit-table-dialog PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endif()

# test row loader

set(TESTROWLOADER_SRC
    TestRowLoader.cpp
    ../sqlitedb.cpp
    ../sqlitetablemodel.cpp
    ../RowLoader.cpp
    ../CipherDialog.cpp
    ../CipherSettings.cpp
    ../CondFormat.cpp
    ../Data.cpp
    ../Settings.cpp
    ../sql/sqlitetypes.cpp
    ../sql/Query.cpp
    ../sql/ObjectIdentifier.cpp
    ../sql/parser/ParserDriver.cpp
    ../sql/parser/sqlite3_lexer.cpp
    ../sql/parser/sqlite3_parser.cpp
)

set(TESTROWLOADER_HDR
    TestRowLoader.h
    ../sqlitedb.h
    ../sqlitetablemodel.h
    ../RowLoader.h
    ../RowCache.h
    ../CipherDialog.h
    ../CipherSettings.h
    ../CondFormat.h
    ../Data.h
    ../Settings.h
    ../sql/sqlitetypes.h
    ../sql/Query.h
    ../sql/ObjectIdentifier.h
    ../sql/parser/ParserDriver.h
    ../sql/parser/sqlite3_lexer.h
    ../sql/parser/sqlite3_location.h
    ../sql/parser/sqlite3_parser.hpp
)

add_executable(test-row-loader ${TESTROWLOADER_HDR} ${TESTROWLOADER_SRC} ../CipherDialog.ui)
target_include_directories(test-row-loader SYSTEM PRIVATE ${CMAKE_SOURCE_DIR}/libs/json)
if(QT_MAJOR STREQUAL "Qt6")
    set_target_properties(test-row-loader PROPERTIES AUTOUIC_OPTIONS "--connections=string")
endif()
target_link_libraries(test-row-loader ${QT_MAJOR}::Test ${QT_MAJOR}::Widgets ${QT_MAJOR}::Concurrent ${LIBSQLITE_NAME} ${QT5_COMPAT})
add_test(NAME test-row-loader COMMAND $<TARGET_FILE:test-row-loader>)
if(WIN32)
    set(_rl_extra_paths "")
    foreach(_p IN LISTS CMAKE_PREFIX_PATH)
        list(APPEND _rl_extra_paths "${_p}" "${_p}/bin")
        # OpenSSL 3 Universal installer layout: bin/x86, bin/x64
        if(CMAKE_SIZEOF_VOID_P EQUAL 8)
            list(APPEND _rl_extra_paths "${_p}/bin/x64")
        else()
            list(APPEND _rl_extra_paths "${_p}/bin/x86")
        endif()
    endforeach()
    # SQLite and SQLCipher are built as DLLs in the CMake prefix by the Windows CI jobs.
    string(REPLACE ";" "\\;" TESTROWLOADER_PATH "${_rl_extra_paths};$ENV{PATH}")
    set_tests_properties(test-row-loader PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen;PATH=${TESTROWLOADER_PATH}")
else()
    set_tests_properties(test-row-loader PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endif()

# test sort cycle

set(TESTSORTCYCLE_SRC
    TestSortCycle.cpp
    ../sql/Query.cpp
    ../sql/ObjectIdentifier.cpp
)

set(TESTSORTCYCLE_HDR
    TestSortCycle.h
    ../sql/Query.h
    ../sql/ObjectIdentifier.h
)

add_executable(test-sort-cycle ${TESTSORTCYCLE_HDR} ${TESTSORTCYCLE_SRC})
target_link_libraries(test-sort-cycle ${QT_MAJOR}::Test)
add_test(NAME test-sort-cycle COMMAND $<TARGET_FILE:test-sort-cycle>)
set_tests_properties(test-sort-cycle PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

# test action shortcuts

set(TESTACTIONSHORTCUTS_SRC
    TestActionShortcuts.cpp
)

set(TESTACTIONSHORTCUTS_HDR
    TestActionShortcuts.h
)

add_executable(test-action-shortcuts ${TESTACTIONSHORTCUTS_HDR} ${TESTACTIONSHORTCUTS_SRC})
target_compile_definitions(test-action-shortcuts PRIVATE SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/..")
target_link_libraries(test-action-shortcuts ${QT_MAJOR}::Test ${QT_MAJOR}::Widgets)
add_test(NAME test-action-shortcuts COMMAND $<TARGET_FILE:test-action-shortcuts>)
set_tests_properties(test-action-shortcuts PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

# test run sql

set(TESTRUNSQL_SRC
    TestRunSql.cpp
    ../RunSql.cpp
    ../sqlitedb.cpp
    ../CipherDialog.cpp
    ../CipherSettings.cpp
    ../CondFormat.cpp
    ../Data.cpp
    ../Settings.cpp
    ../sql/sqlitetypes.cpp
    ../sql/Query.cpp
    ../sql/ObjectIdentifier.cpp
    ../sql/parser/ParserDriver.cpp
    ../sql/parser/sqlite3_lexer.cpp
    ../sql/parser/sqlite3_parser.cpp
)

set(TESTRUNSQL_HDR
    TestRunSql.h
    ../RunSql.h
    ../sqlitedb.h
    ../CipherDialog.h
    ../CipherSettings.h
    ../CondFormat.h
    ../Data.h
    ../Settings.h
    ../sql/sqlitetypes.h
    ../sql/Query.h
    ../sql/ObjectIdentifier.h
    ../sql/parser/ParserDriver.h
    ../sql/parser/sqlite3_lexer.h
    ../sql/parser/sqlite3_location.h
    ../sql/parser/sqlite3_parser.hpp
)

add_executable(test-run-sql ${TESTRUNSQL_HDR} ${TESTRUNSQL_SRC} ../CipherDialog.ui)
target_include_directories(test-run-sql SYSTEM PRIVATE ${CMAKE_SOURCE_DIR}/libs/json)
if(QT_MAJOR STREQUAL "Qt6")
    set_target_properties(test-run-sql PROPERTIES AUTOUIC_OPTIONS "--connections=string")
endif()
target_link_libraries(test-run-sql ${QT_MAJOR}::Test ${QT_MAJOR}::Widgets ${QT_MAJOR}::Concurrent ${LIBSQLITE_NAME} ${QT5_COMPAT})
add_test(NAME test-run-sql COMMAND $<TARGET_FILE:test-run-sql>)
if(WIN32)
    set(_rs_extra_paths "")
    foreach(_p IN LISTS CMAKE_PREFIX_PATH)
        list(APPEND _rs_extra_paths "${_p}" "${_p}/bin")
        # OpenSSL 3 Universal installer layout: bin/x86, bin/x64
        if(CMAKE_SIZEOF_VOID_P EQUAL 8)
            list(APPEND _rs_extra_paths "${_p}/bin/x64")
        else()
            list(APPEND _rs_extra_paths "${_p}/bin/x86")
        endif()
    endforeach()
    # SQLite and SQLCipher are built as DLLs in the CMake prefix by the Windows CI jobs.
    string(REPLACE ";" "\;" TESTRUNSQL_PATH "${_rs_extra_paths};$ENV{PATH}")
    set_tests_properties(test-run-sql PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen;PATH=${TESTRUNSQL_PATH}")
else()
    set_tests_properties(test-run-sql PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endif()
