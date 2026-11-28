# Shared core static library compiled once and linked by test executables
add_library(db4s_core STATIC
    ../sqlitedb.cpp
    ../sqlitedb.h
    ../sqlitetablemodel.cpp
    ../sqlitetablemodel.h
    ../RowLoader.cpp
    ../RowLoader.h
    ../RowCache.h
    ../CipherDialog.cpp
    ../CipherDialog.h
    ../CipherDialog.ui
    ../CipherSettings.cpp
    ../CipherSettings.h
    ../CondFormat.cpp
    ../CondFormat.h
    ../Data.cpp
    ../Data.h
    ../Settings.cpp
    ../Settings.h
    ../sql/sqlitetypes.cpp
    ../sql/sqlitetypes.h
    ../sql/Query.cpp
    ../sql/Query.h
    ../sql/ObjectIdentifier.cpp
    ../sql/ObjectIdentifier.h
    ../sql/parser/ParserDriver.cpp
    ../sql/parser/ParserDriver.h
    ../sql/parser/sqlite3_lexer.cpp
    ../sql/parser/sqlite3_lexer.h
    ../sql/parser/sqlite3_parser.cpp
    ../sql/parser/sqlite3_parser.hpp
)
target_include_directories(db4s_core PUBLIC ${CMAKE_SOURCE_DIR}/src)
target_include_directories(db4s_core SYSTEM PUBLIC ${CMAKE_SOURCE_DIR}/libs/json)
target_link_libraries(db4s_core PUBLIC
    Qt6::Widgets
    Qt6::PrintSupport
    Qt6::Concurrent
    ${LIBSQLITE_NAME}
)

# Compute shared Windows DLL PATH for test execution
if(WIN32)
    set(_db4s_test_extra_paths "")
    foreach(_p IN LISTS CMAKE_PREFIX_PATH)
        list(APPEND _db4s_test_extra_paths "${_p}" "${_p}/bin")
        if(CMAKE_SIZEOF_VOID_P EQUAL 8)
            list(APPEND _db4s_test_extra_paths "${_p}/bin/x64")
        else()
            list(APPEND _db4s_test_extra_paths "${_p}/bin/x86")
        endif()
    endforeach()
    string(REPLACE ";" "\\;" DB4S_TEST_WIN_PATH "${_db4s_test_extra_paths};$ENV{PATH}")
endif()

# Helper function to register a DB4S unit test target
function(add_db4s_test TARGET_NAME)
    cmake_parse_arguments(ARG "NO_CORE;OFFSCREEN" "" "SOURCES;LIBS;INCLUDES;RESOURCES" ${ARGN})

    add_executable(${TARGET_NAME} ${ARG_SOURCES} ${ARG_RESOURCES})

    target_include_directories(${TARGET_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/src ${ARG_INCLUDES})

    target_link_libraries(${TARGET_NAME} PRIVATE Qt6::Test ${ARG_LIBS})
    if(NOT ARG_NO_CORE)
        target_link_libraries(${TARGET_NAME} PRIVATE db4s_core)
    endif()

    add_test(NAME ${TARGET_NAME} COMMAND $<TARGET_FILE:${TARGET_NAME}>)

    if(WIN32)
        if(ARG_OFFSCREEN)
            set_tests_properties(${TARGET_NAME} PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen;PATH=${DB4S_TEST_WIN_PATH}")
        else()
            set_tests_properties(${TARGET_NAME} PROPERTIES ENVIRONMENT "PATH=${DB4S_TEST_WIN_PATH}")
        endif()
    elseif(ARG_OFFSCREEN)
        set_tests_properties(${TARGET_NAME} PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
    endif()
endfunction()

# --- Pure / lightweight unit tests ---

add_db4s_test(test-sqlobjects
    SOURCES testsqlobjects.cpp testsqlobjects.h
)

add_db4s_test(test-import NO_CORE
    SOURCES TestImport.cpp TestImport.h ../csvparser.cpp ../csvparser.h
)

add_db4s_test(test-regex
    SOURCES TestRegex.cpp TestRegex.h
)

add_db4s_test(test-global-filter
    SOURCES TestGlobalFilter.cpp TestGlobalFilter.h GlobalFilterTestSupport.cpp ../GlobalFilter.cpp ../GlobalFilter.h
)

add_db4s_test(test-drop-order NO_CORE
    SOURCES TestDropOrder.cpp TestDropOrder.h ../sql/DropOrder.cpp ../sql/DropOrder.h ../sql/ObjectIdentifier.cpp ../sql/ObjectIdentifier.h
    LIBS ${LIBSQLITE_NAME}
)

add_db4s_test(test-cache NO_CORE
    SOURCES TestRowCache.cpp TestRowCache.h
)

add_db4s_test(test-browse-settings NO_CORE
    SOURCES TestBrowseSettings.cpp ../BrowseDataTableSettings.cpp
    LIBS Qt6::Widgets
)

add_db4s_test(test-row-count
    SOURCES TestRowCount.cpp TestRowCount.h
)

add_db4s_test(test-settings
    SOURCES TestSettings.cpp TestSettings.h
)

add_db4s_test(test-jsonb NO_CORE
    SOURCES TestJsonb.cpp TestJsonb.h ../JsonbUtil.cpp ../JsonbUtil.h
    LIBS ${LIBSQLITE_NAME}
)

add_db4s_test(test-explain-tree NO_CORE OFFSCREEN
    SOURCES TestExplainTree.cpp TestExplainTree.h ../ExplainTree.cpp ../ExplainTree.h
    LIBS Qt6::Widgets ${LIBSQLITE_NAME}
)

add_db4s_test(test-sort-cycle NO_CORE
    SOURCES TestSortCycle.cpp TestSortCycle.h ../sql/Query.cpp ../sql/Query.h ../sql/ObjectIdentifier.cpp ../sql/ObjectIdentifier.h
)

add_db4s_test(test-action-shortcuts NO_CORE OFFSCREEN
    SOURCES TestActionShortcuts.cpp TestActionShortcuts.h
    LIBS Qt6::Widgets
)
target_compile_definitions(test-action-shortcuts PRIVATE SOURCE_DIR="${CMAKE_SOURCE_DIR}/src")

# --- Core database, model & worker tests ---

add_db4s_test(test-table-model OFFSCREEN
    SOURCES TestTableModel.cpp TestTableModel.h
)

add_db4s_test(test-run-sql OFFSCREEN
    SOURCES TestRunSql.cpp TestRunSql.h ../RunSql.cpp ../RunSql.h
)

add_db4s_test(test-run-sql-lines OFFSCREEN
    SOURCES TestRunSqlLines.cpp TestRunSqlLines.h ../RunSql.cpp ../RunSql.h
)

add_db4s_test(test-duplicate-record OFFSCREEN
    SOURCES TestDuplicateRecord.cpp TestDuplicateRecord.h
)

add_db4s_test(test-row-loader OFFSCREEN
    SOURCES TestRowLoader.cpp TestRowLoader.h
)

add_db4s_test(test-result-sort OFFSCREEN
    SOURCES TestResultSort.cpp TestResultSort.h
)

add_db4s_test(test-blob-display OFFSCREEN
    SOURCES TestBlobDisplay.cpp TestBlobDisplay.h
)

add_db4s_test(test-locale-numbers OFFSCREEN
    SOURCES TestLocaleNumbers.cpp TestLocaleNumbers.h
)

# --- Widget & dialog tests ---

add_db4s_test(test-paste OFFSCREEN
    SOURCES
        TestPaste.cpp TestPaste.h
        ../ExtendedTableWidget.cpp ../ExtendedTableWidget.h
        ../FilterTableHeader.cpp ../FilterTableHeader.h
        ../FilterLineEdit.cpp ../FilterLineEdit.h
        ../BrowseDataTableSettings.cpp
)

add_db4s_test(test-extended-table-widget OFFSCREEN
    SOURCES
        TestExtendedTableWidget.cpp TestExtendedTableWidget.h
        ../ExtendedTableWidget.cpp ../ExtendedTableWidget.h
        ../FilterTableHeader.cpp ../FilterTableHeader.h
        ../FilterLineEdit.cpp ../FilterLineEdit.h
        ../BrowseDataTableSettings.cpp
)

add_db4s_test(test-plot-dock OFFSCREEN
    SOURCES
        TestPlotDock.cpp TestPlotDock.h
        ../PlotDock.cpp ../PlotDock.h ../PlotDock.ui
        ../Palette.cpp ../Palette.h
        ../FileDialog.cpp ../FileDialog.h
        ../BrowseDataTableSettings.cpp
    LIBS qcustomplot
)

add_db4s_test(test-edit-dialog OFFSCREEN
    SOURCES
        TestEditDialog.cpp TestEditDialog.h
        ../EditDialog.cpp ../EditDialog.h ../EditDialog.ui
        ../docktextedit.cpp ../docktextedit.h
        ../sqltextedit.cpp ../sqltextedit.h
        ../ExtendedScintilla.cpp ../ExtendedScintilla.h
        ../SqlUiLexer.cpp ../SqlUiLexer.h
        ../FindReplaceDialog.cpp ../FindReplaceDialog.h ../FindReplaceDialog.ui
        ../ImageViewer.cpp ../ImageViewer.h
        ../FileDialog.cpp ../FileDialog.h
        ../JsonbUtil.cpp ../JsonbUtil.h
        ../Palette.cpp ../Palette.h
    LIBS Qt6::Xml QScintilla::QScintilla qhexedit
    RESOURCES ../icons/icons.qrc
)

add_db4s_test(test-edit-table OFFSCREEN
    SOURCES
        TestEditTableDialog.cpp TestEditTableDialog.h
        ../EditTableDialog.cpp ../EditTableDialog.h ../EditTableDialog.ui
        ../ForeignKeyEditorDelegate.cpp ../ForeignKeyEditorDelegate.h
        ../SelectItemsPopup.cpp ../SelectItemsPopup.h ../SelectItemsPopup.ui
        ../sqltextedit.cpp ../sqltextedit.h
        ../ExtendedScintilla.cpp ../ExtendedScintilla.h
        ../SqlUiLexer.cpp ../SqlUiLexer.h
        ../FindReplaceDialog.cpp ../FindReplaceDialog.h ../FindReplaceDialog.ui
    LIBS QScintilla::QScintilla
    RESOURCES ../icons/icons.qrc
)

add_db4s_test(test-import-csv-dialog OFFSCREEN
    SOURCES
        TestImportCsvDialog.cpp TestImportCsvDialog.h
        ../ImportCsvDialog.cpp ../ImportCsvDialog.h ../ImportCsvDialog.ui
        ../csvparser.cpp ../csvparser.h
)

add_db4s_test(test-import-csv-options OFFSCREEN
    SOURCES
        TestImportCsvOptions.cpp TestImportCsvOptions.h
        ../ImportCsvDialog.cpp ../ImportCsvDialog.h ../ImportCsvDialog.ui
        ../csvparser.cpp ../csvparser.h
)

add_db4s_test(test-sql-editor OFFSCREEN
    SOURCES
        TestSqlEditor.cpp TestSqlEditor.h
        SqlEditorTestSupport.cpp
        ../sqltextedit.cpp ../sqltextedit.h
        ../docktextedit.cpp ../docktextedit.h
        ../ExtendedScintilla.cpp ../ExtendedScintilla.h
        ../SqlUiLexer.cpp ../SqlUiLexer.h
        ../FindReplaceDialog.cpp ../FindReplaceDialog.h ../FindReplaceDialog.ui
    LIBS QScintilla::QScintilla
    RESOURCES ../icons/icons.qrc
)

add_db4s_test(test-project-file OFFSCREEN
    SOURCES
        TestProjectFile.cpp TestProjectFile.h
        ../ProjectFile.cpp ../ProjectFile.h
        ../GlobalFilter.cpp ../GlobalFilter.h
        ../BrowseDataTableSettings.cpp
)

add_db4s_test(test-sql-execution-controller OFFSCREEN
    SOURCES
        TestSqlExecutionController.cpp TestSqlExecutionController.h
        ../SqlExecutionController.cpp ../SqlExecutionController.h
        ../RunSql.cpp ../RunSql.h
)
