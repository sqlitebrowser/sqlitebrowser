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


# --- Added from PR #4262 ---

add_executable(test-browse-settings TestBrowseSettings.cpp ../BrowseDataTableSettings.cpp)
target_link_libraries(test-browse-settings ${QT_MAJOR}::Test ${QT_MAJOR}::Widgets)
add_test(NAME test-browse-settings COMMAND $<TARGET_FILE:test-browse-settings>)


# --- Added from PR #4225 ---

# test table model

set(TESTTABLEMODEL_SRC
    TestTableModel.cpp
    ../sqlitetablemodel.cpp
    ../RowLoader.cpp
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


# --- Added from PR #4233 ---

# test run sql

set(TESTRUNSQL_SRC
    TestRunSql.cpp
    ../RunSql.cpp
    ../sqlitedb.cpp
    ../sqlitetablemodel.cpp
    ../RowLoader.cpp
    ../CipherDialog.cpp
    ../CipherDialog.ui
    ../CipherSettings.cpp
    ../Settings.cpp
    ../Data.cpp
    ../CondFormat.cpp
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
)

add_executable(test-run-sql ${TESTRUNSQL_HDR} ${TESTRUNSQL_SRC})
target_link_libraries(test-run-sql ${QT_MAJOR}::Test ${QT_MAJOR}::Widgets ${QT_MAJOR}::Concurrent ${LIBSQLITE_NAME} ${QT5_COMPAT})
if(QT_MAJOR STREQUAL "Qt6")
    set_target_properties(test-run-sql PROPERTIES AUTOUIC_OPTIONS "--connections=string")
endif()
add_test(NAME test-run-sql COMMAND $<TARGET_FILE:test-run-sql>)
set_tests_properties(test-run-sql PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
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
    string(REPLACE ";" "\\;" TESTRUNSQL_PATH "${_rs_extra_paths};$ENV{PATH}")
    set_tests_properties(test-run-sql PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen;PATH=${TESTRUNSQL_PATH}")
endif()


# --- Added from PR #4234 ---

# test duplicate record

set(TESTDUPLICATERECORD_SRC
    TestDuplicateRecord.cpp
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

set(TESTDUPLICATERECORD_HDR
    TestDuplicateRecord.h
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

add_executable(test-duplicate-record ${TESTDUPLICATERECORD_HDR} ${TESTDUPLICATERECORD_SRC} ../CipherDialog.ui)
target_include_directories(test-duplicate-record SYSTEM PRIVATE ${CMAKE_SOURCE_DIR}/libs/json)
if(QT_MAJOR STREQUAL "Qt6")
    set_target_properties(test-duplicate-record PROPERTIES AUTOUIC_OPTIONS "--connections=string")
endif()
target_link_libraries(test-duplicate-record ${QT_MAJOR}::Test ${QT_MAJOR}::Widgets ${QT_MAJOR}::Concurrent ${LIBSQLITE_NAME} ${QT5_COMPAT})
add_test(NAME test-duplicate-record COMMAND $<TARGET_FILE:test-duplicate-record>)
if(WIN32)
    set(_dr_extra_paths "")
    foreach(_p IN LISTS CMAKE_PREFIX_PATH)
        list(APPEND _dr_extra_paths "${_p}" "${_p}/bin")
        # OpenSSL 3 Universal installer layout: bin/x86, bin/x64
        if(CMAKE_SIZEOF_VOID_P EQUAL 8)
            list(APPEND _dr_extra_paths "${_p}/bin/x64")
        else()
            list(APPEND _dr_extra_paths "${_p}/bin/x86")
        endif()
    endforeach()
    # SQLite and SQLCipher are built as DLLs in the CMake prefix by the Windows CI jobs.
    string(REPLACE ";" "\\;" TESTDUPLICATERECORD_PATH "${_dr_extra_paths};$ENV{PATH}")
    set_tests_properties(test-duplicate-record PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen;PATH=${TESTDUPLICATERECORD_PATH}")
else()
    set_tests_properties(test-duplicate-record PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endif()


# --- Added from PR #4243 ---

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


# --- Added from PR #4245 ---

# test paste

set(TESTPASTE_SRC
    TestPaste.cpp
    ../ExtendedTableWidget.cpp
    ../FilterTableHeader.cpp
    ../FilterLineEdit.cpp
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

set(TESTPASTE_HDR
    TestPaste.h
    ../ExtendedTableWidget.h
    ../FilterTableHeader.h
    ../FilterLineEdit.h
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

add_executable(test-paste ${TESTPASTE_HDR} ${TESTPASTE_SRC} ../CipherDialog.ui)
target_include_directories(test-paste SYSTEM PRIVATE ${CMAKE_SOURCE_DIR}/libs/json)
if(QT_MAJOR STREQUAL "Qt6")
    set_target_properties(test-paste PROPERTIES AUTOUIC_OPTIONS "--connections=string")
endif()
target_link_libraries(test-paste ${QT_MAJOR}::Test ${QT_MAJOR}::Widgets ${QT_MAJOR}::Concurrent ${QT_MAJOR}::PrintSupport ${LIBSQLITE_NAME} ${QT5_COMPAT})
add_test(NAME test-paste COMMAND $<TARGET_FILE:test-paste>)
if(WIN32)
    set(_paste_extra_paths "")
    foreach(_p IN LISTS CMAKE_PREFIX_PATH)
        list(APPEND _paste_extra_paths "${_p}" "${_p}/bin")
        # OpenSSL 3 Universal installer layout: bin/x86, bin/x64
        if(CMAKE_SIZEOF_VOID_P EQUAL 8)
            list(APPEND _paste_extra_paths "${_p}/bin/x64")
        else()
            list(APPEND _paste_extra_paths "${_p}/bin/x86")
        endif()
    endforeach()
    # SQLite and SQLCipher are built as DLLs in the CMake prefix by the Windows CI jobs.
    string(REPLACE ";" "\\;" TESTPASTE_PATH "${_paste_extra_paths};$ENV{PATH}")
    set_tests_properties(test-paste PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen;PATH=${TESTPASTE_PATH}")
else()
    set_tests_properties(test-paste PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endif()


# --- Added from PR #4248 ---

# test row loader

set(TESTROWCOUNT_SRC
    TestRowCount.cpp
    ../RowLoader.cpp
)

set(TESTROWCOUNT_HDR
    TestRowCount.h
    ../RowLoader.h
    ../RowCache.h
)

add_executable(test-row-count ${TESTROWCOUNT_HDR} ${TESTROWCOUNT_SRC})
target_link_libraries(test-row-count ${QT_MAJOR}::Test ${LIBSQLITE_NAME})
add_test(NAME test-row-count COMMAND $<TARGET_FILE:test-row-count>)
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
    string(REPLACE ";" "\;" TESTROWCOUNT_PATH "${_rl_extra_paths};$ENV{PATH}")
    set_tests_properties(test-row-count PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen;PATH=${TESTROWCOUNT_PATH}")
else()
    set_tests_properties(test-row-count PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endif()

# test settings

set(TESTSETTINGS_SRC
    TestSettings.cpp
    ../Settings.cpp
)

set(TESTSETTINGS_HDR
    TestSettings.h
    ../Settings.h
)

add_executable(test-settings ${TESTSETTINGS_HDR} ${TESTSETTINGS_SRC})
target_link_libraries(test-settings ${QT_MAJOR}::Test ${QT_MAJOR}::Widgets)
add_test(NAME test-settings COMMAND $<TARGET_FILE:test-settings>)
set_tests_properties(test-settings PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

# test plot dock

set(TESTPLOTDOCK_SRC
    TestPlotDock.cpp
    ../PlotDock.cpp
    ../Palette.cpp
    ../FileDialog.cpp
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

set(TESTPLOTDOCK_HDR
    TestPlotDock.h
    ../PlotDock.h
    ../Palette.h
    ../FileDialog.h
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

add_executable(test-plot-dock ${TESTPLOTDOCK_HDR} ${TESTPLOTDOCK_SRC} ../CipherDialog.ui ../PlotDock.ui)
target_include_directories(test-plot-dock SYSTEM PRIVATE ${CMAKE_SOURCE_DIR}/libs/json)
if(QT_MAJOR STREQUAL "Qt6")
    set_target_properties(test-plot-dock PROPERTIES AUTOUIC_OPTIONS "--connections=string")
endif()
target_link_libraries(test-plot-dock ${QT_MAJOR}::Test ${QT_MAJOR}::Widgets ${QT_MAJOR}::Concurrent ${QT_MAJOR}::PrintSupport QCustomPlot::QCustomPlot ${LIBSQLITE_NAME} ${QT5_COMPAT})
add_test(NAME test-plot-dock COMMAND $<TARGET_FILE:test-plot-dock>)
if(WIN32)
    set(_pd_extra_paths "")
    foreach(_p IN LISTS CMAKE_PREFIX_PATH)
        list(APPEND _pd_extra_paths "${_p}" "${_p}/bin")
        # OpenSSL 3 Universal installer layout: bin/x86, bin/x64
        if(CMAKE_SIZEOF_VOID_P EQUAL 8)
            list(APPEND _pd_extra_paths "${_p}/bin/x64")
        else()
            list(APPEND _pd_extra_paths "${_p}/bin/x86")
        endif()
    endforeach()
    # SQLite and SQLCipher are built as DLLs in the CMake prefix by the Windows CI jobs.
    string(REPLACE ";" "\;" TESTPLOTDOCK_PATH "${_pd_extra_paths};$ENV{PATH}")
    set_tests_properties(test-plot-dock PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen;PATH=${TESTPLOTDOCK_PATH}")
else()
    set_tests_properties(test-plot-dock PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endif()


# --- Added from PR #4244 (TestRunSqlLines) ---
set(TESTRUNSQLLINES_SRC
    TestRunSqlLines.cpp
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
set(TESTRUNSQLLINES_HDR
    TestRunSqlLines.h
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
    ../sql/parser/sqlite3_parser.hpp
)
add_executable(test-run-sql-lines ${TESTRUNSQLLINES_HDR} ${TESTRUNSQLLINES_SRC} ../CipherDialog.ui)
target_include_directories(test-run-sql-lines SYSTEM PRIVATE ${CMAKE_SOURCE_DIR}/libs/json)
if(QT_MAJOR STREQUAL "Qt6")
    set_target_properties(test-run-sql-lines PROPERTIES AUTOUIC_OPTIONS "--connections=string")
endif()
target_link_libraries(test-run-sql-lines ${QT_MAJOR}::Test ${QT_MAJOR}::Widgets ${QT_MAJOR}::Concurrent ${LIBSQLITE_NAME} ${QT5_COMPAT})
add_test(NAME test-run-sql-lines COMMAND $<TARGET_FILE:test-run-sql-lines>)
set_tests_properties(test-run-sql-lines PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

# --- Added from PR #4227 ---

# test JSONB detection

set(TESTJSONB_SRC
    TestJsonb.cpp
    ../JsonbUtil.cpp
)

set(TESTJSONB_HDR
    TestJsonb.h
    ../JsonbUtil.h
)

add_executable(test-jsonb ${TESTJSONB_HDR} ${TESTJSONB_SRC})
target_link_libraries(test-jsonb ${QT_MAJOR}::Test ${LIBSQLITE_NAME})
add_test(NAME test-jsonb COMMAND $<TARGET_FILE:test-jsonb>)
if(WIN32)
    # Like test-global-filter, this needs to find the SQLite DLL built by the CI jobs
    set_tests_properties(test-jsonb PROPERTIES ENVIRONMENT "PATH=${TESTGLOBALFILTER_PATH}")
endif()

# test edit dialog

set(TESTEDITDIALOG_SRC
    TestEditDialog.cpp
    ../EditDialog.cpp
    ../EditDialog.ui
    ../docktextedit.cpp
    ../sqltextedit.cpp
    ../ExtendedScintilla.cpp
    ../FindReplaceDialog.cpp
    ../FindReplaceDialog.ui
    ../ImageViewer.cpp
    ../ImageViewer.ui
    ../FileDialog.cpp
    ../SqlUiLexer.cpp
    ../JsonbUtil.cpp
    ../Data.cpp
    ../Settings.cpp
    ../sqlitedb.cpp
    ../sqlitetablemodel.cpp
    ../RowLoader.cpp
    ../CipherSettings.cpp
    ../CipherDialog.cpp
    ../CipherDialog.ui
    ../CondFormat.cpp
    ../sql/sqlitetypes.cpp
    ../sql/Query.cpp
    ../sql/ObjectIdentifier.cpp
    ../sql/parser/ParserDriver.cpp
    ../sql/parser/sqlite3_lexer.cpp
    ../sql/parser/sqlite3_parser.cpp
)

set(TESTEDITDIALOG_HDR
    TestEditDialog.h
)

add_executable(test-edit-dialog ${TESTEDITDIALOG_HDR} ${TESTEDITDIALOG_SRC})
target_include_directories(test-edit-dialog PRIVATE ${CMAKE_SOURCE_DIR}/libs/json)
target_link_libraries(test-edit-dialog ${QT_MAJOR}::Test ${QT_MAJOR}::Widgets ${QT_MAJOR}::Concurrent ${QT_MAJOR}::Xml ${QT_MAJOR}::PrintSupport
    QHexEdit::QHexEdit QScintilla::QScintilla ${LIBSQLITE_NAME} ${QT5_COMPAT})
if(QT_MAJOR STREQUAL "Qt6")
    # Same as for the main target: the .ui files connect to slots that only exist in Qt5 unless connections are by string
    set_target_properties(test-edit-dialog PROPERTIES AUTOUIC_OPTIONS "--connections=string")
endif()
add_test(NAME test-edit-dialog COMMAND $<TARGET_FILE:test-edit-dialog>)
if(WIN32)
    # Like test-global-filter, this needs to find the SQLite DLL built by the CI jobs
    set_tests_properties(test-edit-dialog PROPERTIES ENVIRONMENT "PATH=${TESTGLOBALFILTER_PATH}")
endif()

# --- Added from PR #4228 ---
find_package(${QT_MAJOR} REQUIRED COMPONENTS Concurrent PrintSupport Test Widgets)

# test edit table dialog

set(TESTEDITTABLE_SRC
    TestEditTableDialog.cpp
    ../EditTableDialog.cpp
    ../ForeignKeyEditorDelegate.cpp
    ../SelectItemsPopup.cpp
    ../sqlitedb.cpp
    ../sqlitetablemodel.cpp
    ../RowLoader.cpp
    ../Settings.cpp
    ../CondFormat.cpp
    ../Data.cpp
    ../CipherDialog.cpp
    ../CipherSettings.cpp
    ../sqltextedit.cpp
    ../SqlUiLexer.cpp
    ../ExtendedScintilla.cpp
    ../FindReplaceDialog.cpp
    ../sql/sqlitetypes.cpp
    ../sql/Query.cpp
    ../sql/ObjectIdentifier.cpp
    ../sql/parser/ParserDriver.cpp
    ../sql/parser/sqlite3_lexer.cpp
    ../sql/parser/sqlite3_parser.cpp
)

set(TESTEDITTABLE_HDR
    TestEditTableDialog.h
    ../EditTableDialog.h
    ../ForeignKeyEditorDelegate.h
    ../SelectItemsPopup.h
    ../sqlitedb.h
    ../sqlitetablemodel.h
    ../RowLoader.h
    ../Settings.h
    ../CondFormat.h
    ../Data.h
    ../CipherDialog.h
)

add_executable(test-edit-table ${TESTEDITTABLE_HDR} ${TESTEDITTABLE_SRC} ../CipherDialog.ui)
target_include_directories(test-edit-table PRIVATE "${PROJECT_BINARY_DIR}")
target_link_libraries(test-edit-table ${QT_MAJOR}::Test ${QT_MAJOR}::Widgets ${QT_MAJOR}::Concurrent ${QT_MAJOR}::PrintSupport QScintilla::QScintilla ${LIBSQLITE_NAME} ${QT5_COMPAT})
if(QT_MAJOR STREQUAL "Qt6")
    # Same as for the main target: the .ui files connect to slots that only exist in Qt5 unless connections are by string
    set_target_properties(test-edit-table PROPERTIES AUTOUIC_OPTIONS "--connections=string")
endif()
add_test(NAME test-edit-table COMMAND $<TARGET_FILE:test-edit-table>)
if(WIN32)
    # Like test-global-filter, this needs to find the SQLite DLL built by the CI jobs
    set_tests_properties(test-edit-table PROPERTIES ENVIRONMENT "PATH=${TESTGLOBALFILTER_PATH}")
endif()

# --- Added from PR #4237 ---

# test explain tree

set(TESTEXPLAINTREE_SRC
    TestExplainTree.cpp
    ../ExplainTree.cpp
)

set(TESTEXPLAINTREE_HDR
    TestExplainTree.h
    ../ExplainTree.h
)

add_executable(test-explain-tree ${TESTEXPLAINTREE_HDR} ${TESTEXPLAINTREE_SRC})
if(QT_MAJOR STREQUAL "Qt6")
    set_target_properties(test-explain-tree PROPERTIES AUTOUIC_OPTIONS "--connections=string")
endif()
target_link_libraries(test-explain-tree ${QT_MAJOR}::Test ${QT_MAJOR}::Widgets ${LIBSQLITE_NAME})
add_test(NAME test-explain-tree COMMAND $<TARGET_FILE:test-explain-tree>)
set(TESTEXPLAINTREE_ENV "QT_QPA_PLATFORM=offscreen")
if(WIN32)
    set(_et_extra_paths "")
    foreach(_p IN LISTS CMAKE_PREFIX_PATH)
        list(APPEND _et_extra_paths "${_p}" "${_p}/bin")
        # OpenSSL 3 Universal installer layout: bin/x86, bin/x64
        if(CMAKE_SIZEOF_VOID_P EQUAL 8)
            list(APPEND _et_extra_paths "${_p}/bin/x64")
        else()
            list(APPEND _et_extra_paths "${_p}/bin/x86")
        endif()
    endforeach()
    # SQLite and SQLCipher are built as DLLs in the CMake prefix by the Windows CI jobs.
    string(REPLACE ";" "\\;" TESTEXPLAINTREE_PATH "${_et_extra_paths};$ENV{PATH}")
    list(APPEND TESTEXPLAINTREE_ENV "PATH=${TESTEXPLAINTREE_PATH}")
endif()
set_tests_properties(test-explain-tree PROPERTIES ENVIRONMENT "${TESTEXPLAINTREE_ENV}")

# --- Added from PR #4239 ---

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

# --- Added from PR #4241 ---

# test result sort

set(TESTRESULTSORT_SRC
    TestResultSort.cpp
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

set(TESTRESULTSORT_HDR
    TestResultSort.h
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

add_executable(test-result-sort ${TESTRESULTSORT_HDR} ${TESTRESULTSORT_SRC} ../CipherDialog.ui)
target_include_directories(test-result-sort SYSTEM PRIVATE ${CMAKE_SOURCE_DIR}/libs/json)
if(QT_MAJOR STREQUAL "Qt6")
    set_target_properties(test-result-sort PROPERTIES AUTOUIC_OPTIONS "--connections=string")
endif()
target_link_libraries(test-result-sort ${QT_MAJOR}::Test ${QT_MAJOR}::Widgets ${QT_MAJOR}::Concurrent ${LIBSQLITE_NAME} ${QT5_COMPAT})
add_test(NAME test-result-sort COMMAND $<TARGET_FILE:test-result-sort>)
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
    string(REPLACE ";" "\\;" TESTRESULTSORT_PATH "${_rs_extra_paths};$ENV{PATH}")
    set_tests_properties(test-result-sort PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen;PATH=${TESTRESULTSORT_PATH}")
else()
    set_tests_properties(test-result-sort PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endif()

# test blob display

set(TESTBLOBDISPLAY_SRC
    TestBlobDisplay.cpp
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

set(TESTBLOBDISPLAY_HDR
    TestBlobDisplay.h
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

add_executable(test-blob-display ${TESTBLOBDISPLAY_HDR} ${TESTBLOBDISPLAY_SRC} ../CipherDialog.ui)
target_include_directories(test-blob-display SYSTEM PRIVATE ${CMAKE_SOURCE_DIR}/libs/json)
if(QT_MAJOR STREQUAL "Qt6")
    set_target_properties(test-blob-display PROPERTIES AUTOUIC_OPTIONS "--connections=string")
endif()
target_link_libraries(test-blob-display ${QT_MAJOR}::Test ${QT_MAJOR}::Widgets ${QT_MAJOR}::Concurrent ${LIBSQLITE_NAME} ${QT5_COMPAT})
add_test(NAME test-blob-display COMMAND $<TARGET_FILE:test-blob-display>)
if(WIN32)
    set(_bd_extra_paths "")
    foreach(_p IN LISTS CMAKE_PREFIX_PATH)
        list(APPEND _bd_extra_paths "${_p}" "${_p}/bin")
        # OpenSSL 3 Universal installer layout: bin/x86, bin/x64
        if(CMAKE_SIZEOF_VOID_P EQUAL 8)
            list(APPEND _bd_extra_paths "${_p}/bin/x64")
        else()
            list(APPEND _bd_extra_paths "${_p}/bin/x86")
        endif()
    endforeach()
    # SQLite and SQLCipher are built as DLLs in the CMake prefix by the Windows CI jobs.
    string(REPLACE ";" "\\;" TESTBLOBDISPLAY_PATH "${_bd_extra_paths};$ENV{PATH}")
    set_tests_properties(test-blob-display PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen;PATH=${TESTBLOBDISPLAY_PATH}")
else()
    set_tests_properties(test-blob-display PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endif()

# --- Added from PR #4246 ---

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

# --- Added from PR #4249 ---

# test sql editor

set(TESTSQLEDITOR_SRC
    TestSqlEditor.cpp
    SqlEditorTestSupport.cpp
    ../sqltextedit.cpp
    ../docktextedit.cpp
    ../ExtendedScintilla.cpp
    ../FindReplaceDialog.cpp
    ../SqlUiLexer.cpp
    ../Settings.cpp
    ../sql/sqlitetypes.cpp
    ../sql/ObjectIdentifier.cpp
    ../sql/Query.cpp
    ../sql/parser/ParserDriver.cpp
    ../sql/parser/sqlite3_lexer.cpp
    ../sql/parser/sqlite3_parser.cpp
)

set(TESTSQLEDITOR_HDR
    TestSqlEditor.h
    ../sqltextedit.h
    ../docktextedit.h
    ../ExtendedScintilla.h
    ../FindReplaceDialog.h
    ../SqlUiLexer.h
    ../Settings.h
    ../sql/sqlitetypes.h
    ../sql/Query.h
    ../sql/ObjectIdentifier.h
    ../sql/parser/ParserDriver.h
    ../sql/parser/sqlite3_lexer.h
    ../sql/parser/sqlite3_location.h
    ../sql/parser/sqlite3_parser.hpp
)

add_executable(test-sql-editor ${TESTSQLEDITOR_HDR} ${TESTSQLEDITOR_SRC} ../FindReplaceDialog.ui)
if(QT_MAJOR STREQUAL "Qt6")
    set_target_properties(test-sql-editor PROPERTIES AUTOUIC_OPTIONS "--connections=string")
endif()
target_link_libraries(test-sql-editor ${QT_MAJOR}::Test ${QT_MAJOR}::Widgets ${QT_MAJOR}::PrintSupport QScintilla::QScintilla ${LIBSQLITE_NAME} ${QT5_COMPAT})
add_test(NAME test-sql-editor COMMAND $<TARGET_FILE:test-sql-editor>)
if(WIN32)
    set(_se_extra_paths "")
    foreach(_p IN LISTS CMAKE_PREFIX_PATH)
        list(APPEND _se_extra_paths "${_p}" "${_p}/bin")
        # OpenSSL 3 Universal installer layout: bin/x86, bin/x64
        if(CMAKE_SIZEOF_VOID_P EQUAL 8)
            list(APPEND _se_extra_paths "${_p}/bin/x64")
        else()
            list(APPEND _se_extra_paths "${_p}/bin/x86")
        endif()
    endforeach()
    # SQLite and SQLCipher are built as DLLs in the CMake prefix by the Windows CI jobs.
    string(REPLACE ";" "\\;" TESTSQLEDITOR_PATH "${_se_extra_paths};$ENV{PATH}")
    set_tests_properties(test-sql-editor PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen;PATH=${TESTSQLEDITOR_PATH}")
else()
    set_tests_properties(test-sql-editor PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endif()

# --- Added from PR #4250 ---

# test extended table widget

set(TESTEXTENDEDTABLEWIDGET_SRC
    TestExtendedTableWidget.cpp
    ../ExtendedTableWidget.cpp
    ../FilterTableHeader.cpp
    ../FilterLineEdit.cpp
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

set(TESTEXTENDEDTABLEWIDGET_HDR
    TestExtendedTableWidget.h
    ../ExtendedTableWidget.h
    ../FilterTableHeader.h
    ../FilterLineEdit.h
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

add_executable(test-extended-table-widget ${TESTEXTENDEDTABLEWIDGET_HDR} ${TESTEXTENDEDTABLEWIDGET_SRC} ../CipherDialog.ui)
target_include_directories(test-extended-table-widget SYSTEM PRIVATE ${CMAKE_SOURCE_DIR}/libs/json)
if(QT_MAJOR STREQUAL "Qt6")
    set_target_properties(test-extended-table-widget PROPERTIES AUTOUIC_OPTIONS "--connections=string")
endif()
target_link_libraries(test-extended-table-widget ${QT_MAJOR}::Test ${QT_MAJOR}::Widgets ${QT_MAJOR}::PrintSupport ${QT_MAJOR}::Concurrent ${LIBSQLITE_NAME} ${QT5_COMPAT})
add_test(NAME test-extended-table-widget COMMAND $<TARGET_FILE:test-extended-table-widget>)
if(WIN32)
    set(_etw_extra_paths "")
    foreach(_p IN LISTS CMAKE_PREFIX_PATH)
        list(APPEND _etw_extra_paths "${_p}" "${_p}/bin")
        # OpenSSL 3 Universal installer layout: bin/x86, bin/x64
        if(CMAKE_SIZEOF_VOID_P EQUAL 8)
            list(APPEND _etw_extra_paths "${_p}/bin/x64")
        else()
            list(APPEND _etw_extra_paths "${_p}/bin/x86")
        endif()
    endforeach()
    # SQLite and SQLCipher are built as DLLs in the CMake prefix by the Windows CI jobs.
    string(REPLACE ";" "\;" TESTEXTENDEDTABLEWIDGET_PATH "${_etw_extra_paths};$ENV{PATH}")
    set_tests_properties(test-extended-table-widget PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen;PATH=${TESTEXTENDEDTABLEWIDGET_PATH}")
else()
    set_tests_properties(test-extended-table-widget PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endif()

# --- Added from PR #4251 ---

# test import csv dialog options

set(TESTIMPORTCSVOPTIONS_SRC
    TestImportCsvOptions.cpp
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

set(TESTIMPORTCSVOPTIONS_HDR
    TestImportCsvOptions.h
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

add_executable(test-import-csv-options ${TESTIMPORTCSVOPTIONS_HDR} ${TESTIMPORTCSVOPTIONS_SRC} ../ImportCsvDialog.ui ../CipherDialog.ui)
target_include_directories(test-import-csv-options SYSTEM PRIVATE ${CMAKE_SOURCE_DIR}/libs/json)
if(QT_MAJOR STREQUAL "Qt6")
    set_target_properties(test-import-csv-options PROPERTIES AUTOUIC_OPTIONS "--connections=string")
endif()
target_link_libraries(test-import-csv-options ${QT_MAJOR}::Test ${QT_MAJOR}::Widgets ${QT_MAJOR}::Concurrent ${LIBSQLITE_NAME} ${QT5_COMPAT})
add_test(NAME test-import-csv-options COMMAND $<TARGET_FILE:test-import-csv-options>)
if(WIN32)
    set(_ico_extra_paths "")
    foreach(_p IN LISTS CMAKE_PREFIX_PATH)
        list(APPEND _ico_extra_paths "${_p}" "${_p}/bin")
        # OpenSSL 3 Universal installer layout: bin/x86, bin/x64
        if(CMAKE_SIZEOF_VOID_P EQUAL 8)
            list(APPEND _ico_extra_paths "${_p}/bin/x64")
        else()
            list(APPEND _ico_extra_paths "${_p}/bin/x86")
        endif()
    endforeach()
    # SQLite and SQLCipher are built as DLLs in the CMake prefix by the Windows CI jobs.
    string(REPLACE ";" "\\;" TESTIMPORTCSVOPTIONS_PATH "${_ico_extra_paths};$ENV{PATH}")
    set_tests_properties(test-import-csv-options PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen;PATH=${TESTIMPORTCSVOPTIONS_PATH}")
else()
    set_tests_properties(test-import-csv-options PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endif()

# test locale numbers

set(TESTLOCALENUMBERS_SRC
    TestLocaleNumbers.cpp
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

set(TESTLOCALENUMBERS_HDR
    TestLocaleNumbers.h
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

add_executable(test-locale-numbers ${TESTLOCALENUMBERS_HDR} ${TESTLOCALENUMBERS_SRC} ../CipherDialog.ui)
target_include_directories(test-locale-numbers SYSTEM PRIVATE ${CMAKE_SOURCE_DIR}/libs/json)
if(QT_MAJOR STREQUAL "Qt6")
    set_target_properties(test-locale-numbers PROPERTIES AUTOUIC_OPTIONS "--connections=string")
endif()
target_link_libraries(test-locale-numbers ${QT_MAJOR}::Test ${QT_MAJOR}::Widgets ${QT_MAJOR}::Concurrent ${LIBSQLITE_NAME} ${QT5_COMPAT})
add_test(NAME test-locale-numbers COMMAND $<TARGET_FILE:test-locale-numbers>)
if(WIN32)
    set(_ln_extra_paths "")
    foreach(_p IN LISTS CMAKE_PREFIX_PATH)
        list(APPEND _ln_extra_paths "${_p}" "${_p}/bin")
        # OpenSSL 3 Universal installer layout: bin/x86, bin/x64
        if(CMAKE_SIZEOF_VOID_P EQUAL 8)
            list(APPEND _ln_extra_paths "${_p}/bin/x64")
        else()
            list(APPEND _ln_extra_paths "${_p}/bin/x86")
        endif()
    endforeach()
    # SQLite and SQLCipher are built as DLLs in the CMake prefix by the Windows CI jobs.
    string(REPLACE ";" "\\;" TESTLOCALENUMBERS_PATH "${_ln_extra_paths};$ENV{PATH}")
    set_tests_properties(test-locale-numbers PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen;PATH=${TESTLOCALENUMBERS_PATH}")
else()
    set_tests_properties(test-locale-numbers PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endif()
