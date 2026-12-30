// A Bison parser, made by GNU Bison 3.8.2.

// Skeleton implementation for Bison LALR(1) parsers in C++

// Copyright (C) 2002-2015, 2018-2021 Free Software Foundation, Inc.

// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.

// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.

// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

// As a special exception, you may create a larger work that contains
// part or all of the Bison parser skeleton and distribute that work
// under terms of your choice, so long as that work isn't itself a
// parser generator using the skeleton or a modified version thereof
// as a parser skeleton.  Alternatively, if you modify or redistribute
// the parser skeleton itself, you may (at your option) remove this
// special exception, which will cause the skeleton and the resulting
// Bison output files to be licensed under the GNU General Public
// License without this special exception.

// This special exception was added by the Free Software Foundation in
// version 2.2 of Bison.

// DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
// especially those whose name start with YY_ or yy_.  They are
// private implementation details that can be changed or removed.





#include "sqlite3_parser.hpp"


// Unqualified %code blocks.
#line 47 "sqlite3_parser.yy"

	#include "ParserDriver.h"

	#include <algorithm>
	#include <cctype>
	
	static std::string unquote_text(std::string str, char quote_char)
	{
		if(quote_char != '[')
		{
			if(str.front() != quote_char || str.back() != quote_char)
				return str;

			str = str.substr(1, str.size()-2);

			std::string quote(2, quote_char);

			size_t pos = 0;
			while((pos = str.find(quote, pos)) != std::string::npos)
			{
				str.erase(pos, 1);
				pos += 1;               // Don't remove the other quote char too
			}
			return str;
		} else {
			if(str.front() != '[' || str.back() != ']')
				return str;

			return str.substr(1, str.size()-2);
		}
	}

#line 79 "sqlite3_parser.cpp"


#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> // FIXME: INFRINGES ON USER NAME SPACE.
#   define YY_(msgid) dgettext ("bison-runtime", msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(msgid) msgid
# endif
#endif


// Whether we are compiled with exception support.
#ifndef YY_EXCEPTIONS
# if defined __GNUC__ && !defined __EXCEPTIONS
#  define YY_EXCEPTIONS 0
# else
#  define YY_EXCEPTIONS 1
# endif
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K].location)
/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

# ifndef YYLLOC_DEFAULT
#  define YYLLOC_DEFAULT(Current, Rhs, N)                               \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).begin  = YYRHSLOC (Rhs, 1).begin;                   \
          (Current).end    = YYRHSLOC (Rhs, N).end;                     \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).begin = (Current).end = YYRHSLOC (Rhs, 0).end;      \
        }                                                               \
    while (false)
# endif


// Enable debugging if requested.
#if YYDEBUG

// A pseudo ostream that takes yydebug_ into account.
# define YYCDEBUG if (yydebug_) (*yycdebug_)

# define YY_SYMBOL_PRINT(Title, Symbol)         \
  do {                                          \
    if (yydebug_)                               \
    {                                           \
      *yycdebug_ << Title << ' ';               \
      yy_print_ (*yycdebug_, Symbol);           \
      *yycdebug_ << '\n';                       \
    }                                           \
  } while (false)

# define YY_REDUCE_PRINT(Rule)          \
  do {                                  \
    if (yydebug_)                       \
      yy_reduce_print_ (Rule);          \
  } while (false)

# define YY_STACK_PRINT()               \
  do {                                  \
    if (yydebug_)                       \
      yy_stack_print_ ();                \
  } while (false)

#else // !YYDEBUG

# define YYCDEBUG if (false) std::cerr
# define YY_SYMBOL_PRINT(Title, Symbol)  YY_USE (Symbol)
# define YY_REDUCE_PRINT(Rule)           static_cast<void> (0)
# define YY_STACK_PRINT()                static_cast<void> (0)

#endif // !YYDEBUG

#define yyerrok         (yyerrstatus_ = 0)
#define yyclearin       (yyla.clear ())

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYRECOVERING()  (!!yyerrstatus_)

#line 10 "sqlite3_parser.yy"
namespace  sqlb { namespace parser  {
#line 172 "sqlite3_parser.cpp"

  /// Build a parser object.
  parser::parser (yyscan_t yyscanner_yyarg, ParserDriver& drv_yyarg)
#if YYDEBUG
    : yydebug_ (false),
      yycdebug_ (&std::cerr),
#else
    :
#endif
      yyscanner (yyscanner_yyarg),
      drv (drv_yyarg)
  {}

  parser::~parser ()
  {}

  parser::syntax_error::~syntax_error () YY_NOEXCEPT YY_NOTHROW
  {}

  /*---------.
  | symbol.  |
  `---------*/



  // by_state.
  parser::by_state::by_state () YY_NOEXCEPT
    : state (empty_state)
  {}

  parser::by_state::by_state (const by_state& that) YY_NOEXCEPT
    : state (that.state)
  {}

  void
  parser::by_state::clear () YY_NOEXCEPT
  {
    state = empty_state;
  }

  void
  parser::by_state::move (by_state& that)
  {
    state = that.state;
    that.clear ();
  }

  parser::by_state::by_state (state_type s) YY_NOEXCEPT
    : state (s)
  {}

  parser::symbol_kind_type
  parser::by_state::kind () const YY_NOEXCEPT
  {
    if (state == empty_state)
      return symbol_kind::S_YYEMPTY;
    else
      return YY_CAST (symbol_kind_type, yystos_[+state]);
  }

  parser::stack_symbol_type::stack_symbol_type ()
  {}

  parser::stack_symbol_type::stack_symbol_type (YY_RVREF (stack_symbol_type) that)
    : super_type (YY_MOVE (that.state), YY_MOVE (that.location))
  {
    switch (that.kind ())
    {
      case symbol_kind::S_columnconstraint: // columnconstraint
        value.YY_MOVE_OR_COPY< ColumnConstraint > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_columndef_list: // columndef_list
        value.YY_MOVE_OR_COPY< ColumnList > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_columnconstraint_list: // columnconstraint_list
      case symbol_kind::S_tableconstraint: // tableconstraint
      case symbol_kind::S_tableconstraint_list: // tableconstraint_list
      case symbol_kind::S_optional_tableconstraint_list: // optional_tableconstraint_list
        value.YY_MOVE_OR_COPY< TableConstraints > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_optional_if_not_exists: // optional_if_not_exists
      case symbol_kind::S_optional_unique: // optional_unique
      case symbol_kind::S_optional_temporary: // optional_temporary
      case symbol_kind::S_optional_always_generated: // optional_always_generated
        value.YY_MOVE_OR_COPY< bool > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_createindex_stmt: // createindex_stmt
        value.YY_MOVE_OR_COPY< sqlb::IndexPtr > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_indexed_column: // indexed_column
        value.YY_MOVE_OR_COPY< sqlb::IndexedColumn > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_indexed_column_list: // indexed_column_list
        value.YY_MOVE_OR_COPY< sqlb::IndexedColumnVector > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_columnid_list: // columnid_list
      case symbol_kind::S_optional_columnid_with_paren_list: // optional_columnid_with_paren_list
        value.YY_MOVE_OR_COPY< sqlb::StringVector > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_createvirtualtable_stmt: // createvirtualtable_stmt
      case symbol_kind::S_createtable_stmt: // createtable_stmt
        value.YY_MOVE_OR_COPY< sqlb::TablePtr > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_tableoption: // tableoption
      case symbol_kind::S_tableoptions_list: // tableoptions_list
      case symbol_kind::S_optional_tableoptions_list: // optional_tableoptions_list
        value.YY_MOVE_OR_COPY< std::bitset<sqlb::Table::NumOptions> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_columndef: // columndef
        value.YY_MOVE_OR_COPY< std::shared_ptr<sqlb::Field> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_ABORT: // "ABORT"
      case symbol_kind::S_ACTION: // "ACTION"
      case symbol_kind::S_ALWAYS: // "ALWAYS"
      case symbol_kind::S_AND: // "AND"
      case symbol_kind::S_AND_BETWEEN: // "AND BETWEEN"
      case symbol_kind::S_AS: // "AS"
      case symbol_kind::S_ASC: // "ASC"
      case symbol_kind::S_AUTOINCREMENT: // "AUTOINCREMENT"
      case symbol_kind::S_BETWEEN: // "BETWEEN"
      case symbol_kind::S_CASCADE: // "CASCADE"
      case symbol_kind::S_CASE: // "CASE"
      case symbol_kind::S_CAST: // "CAST"
      case symbol_kind::S_CHECK: // "CHECK"
      case symbol_kind::S_COLLATE: // "COLLATE"
      case symbol_kind::S_CONFLICT: // "CONFLICT"
      case symbol_kind::S_CONSTRAINT: // "CONSTRAINT"
      case symbol_kind::S_CREATE: // "CREATE"
      case symbol_kind::S_CURRENT_DATE: // "CURRENT_DATE"
      case symbol_kind::S_CURRENT_TIME: // "CURRENT_TIME"
      case symbol_kind::S_CURRENT_TIMESTAMP: // "CURRENT_TIMESTAMP"
      case symbol_kind::S_DEFAULT: // "DEFAULT"
      case symbol_kind::S_DEFERRABLE: // "DEFERRABLE"
      case symbol_kind::S_DEFERRED: // "DEFERRED"
      case symbol_kind::S_DELETE: // "DELETE"
      case symbol_kind::S_DESC: // "DESC"
      case symbol_kind::S_DISTINCT: // "DISTINCT"
      case symbol_kind::S_ELSE: // "ELSE"
      case symbol_kind::S_END: // "END"
      case symbol_kind::S_ESCAPE: // "ESCAPE"
      case symbol_kind::S_EXISTS: // "EXISTS"
      case symbol_kind::S_FAIL: // "FAIL"
      case symbol_kind::S_FALSE: // "FALSE"
      case symbol_kind::S_FILTER: // "FILTER"
      case symbol_kind::S_FOLLOWING: // "FOLLOWING"
      case symbol_kind::S_FOREIGN: // "FOREIGN"
      case symbol_kind::S_FROM: // "FROM"
      case symbol_kind::S_GENERATED: // "GENERATED"
      case symbol_kind::S_GLOB: // "GLOB"
      case symbol_kind::S_IF: // "IF"
      case symbol_kind::S_IGNORE: // "IGNORE"
      case symbol_kind::S_IMMEDIATE: // "IMMEDIATE"
      case symbol_kind::S_IN: // "IN"
      case symbol_kind::S_INDEX: // "INDEX"
      case symbol_kind::S_INITIALLY: // "INITIALLY"
      case symbol_kind::S_INSERT: // "INSERT"
      case symbol_kind::S_IS: // "IS"
      case symbol_kind::S_ISNULL: // "ISNULL"
      case symbol_kind::S_KEY: // "KEY"
      case symbol_kind::S_LIKE: // "LIKE"
      case symbol_kind::S_MATCH: // "MATCH"
      case symbol_kind::S_NO: // "NO"
      case symbol_kind::S_NOT: // "NOT"
      case symbol_kind::S_NOTNULL: // "NOTNULL"
      case symbol_kind::S_NULL: // "NULL"
      case symbol_kind::S_ON: // "ON"
      case symbol_kind::S_OR: // "OR"
      case symbol_kind::S_OVER: // "OVER"
      case symbol_kind::S_PARTITION: // "PARTITION"
      case symbol_kind::S_PRECEDING: // "PRECEDING"
      case symbol_kind::S_PRIMARY: // "PRIMARY"
      case symbol_kind::S_RAISE: // "RAISE"
      case symbol_kind::S_RANGE: // "RANGE"
      case symbol_kind::S_REFERENCES: // "REFERENCES"
      case symbol_kind::S_REGEXP: // "REGEXP"
      case symbol_kind::S_REPLACE: // "REPLACE"
      case symbol_kind::S_RESTRICT: // "RESTRICT"
      case symbol_kind::S_RETURNING: // "RETURNING"
      case symbol_kind::S_ROLLBACK: // "ROLLBACK"
      case symbol_kind::S_ROWID: // "ROWID"
      case symbol_kind::S_ROWS: // "ROWS"
      case symbol_kind::S_SELECT: // "SELECT"
      case symbol_kind::S_SET: // "SET"
      case symbol_kind::S_STORED: // "STORED"
      case symbol_kind::S_STRICT: // "STRICT"
      case symbol_kind::S_TABLE: // "TABLE"
      case symbol_kind::S_TEMP: // "TEMP"
      case symbol_kind::S_TEMPORARY: // "TEMPORARY"
      case symbol_kind::S_THEN: // "THEN"
      case symbol_kind::S_TRUE: // "TRUE"
      case symbol_kind::S_UNBOUNDED: // "UNBOUNDED"
      case symbol_kind::S_UNIQUE: // "UNIQUE"
      case symbol_kind::S_UPDATE: // "UPDATE"
      case symbol_kind::S_USING: // "USING"
      case symbol_kind::S_VIRTUAL: // "VIRTUAL"
      case symbol_kind::S_WHEN: // "WHEN"
      case symbol_kind::S_WHERE: // "WHERE"
      case symbol_kind::S_WITHOUT: // "WITHOUT"
      case symbol_kind::S_IDENTIFIER: // "identifier"
      case symbol_kind::S_NUMERIC: // "numeric"
      case symbol_kind::S_STRINGLITERAL: // "string literal"
      case symbol_kind::S_QUOTEDLITERAL: // "quoted literal"
      case symbol_kind::S_BLOBLITERAL: // "blob literal"
      case symbol_kind::S_BINDPARAMETER: // "bind parameter"
      case symbol_kind::S_literalvalue: // literalvalue
      case symbol_kind::S_id: // id
      case symbol_kind::S_allowed_keywords_as_identifier: // allowed_keywords_as_identifier
      case symbol_kind::S_tableid: // tableid
      case symbol_kind::S_columnid: // columnid
      case symbol_kind::S_signednumber: // signednumber
      case symbol_kind::S_signednumber_or_numeric: // signednumber_or_numeric
      case symbol_kind::S_typename_namelist: // typename_namelist
      case symbol_kind::S_type_name: // type_name
      case symbol_kind::S_unary_expr: // unary_expr
      case symbol_kind::S_binary_expr: // binary_expr
      case symbol_kind::S_like_expr: // like_expr
      case symbol_kind::S_exprlist_expr: // exprlist_expr
      case symbol_kind::S_function_name: // function_name
      case symbol_kind::S_function_expr: // function_expr
      case symbol_kind::S_isnull_expr: // isnull_expr
      case symbol_kind::S_between_expr: // between_expr
      case symbol_kind::S_in_expr: // in_expr
      case symbol_kind::S_whenthenlist_expr: // whenthenlist_expr
      case symbol_kind::S_case_expr: // case_expr
      case symbol_kind::S_raise_expr: // raise_expr
      case symbol_kind::S_expr: // expr
      case symbol_kind::S_select_stmt: // select_stmt
      case symbol_kind::S_optional_sort_order: // optional_sort_order
      case symbol_kind::S_optional_where: // optional_where
      case symbol_kind::S_tableid_with_uninteresting_schema: // tableid_with_uninteresting_schema
      case symbol_kind::S_optional_exprlist_with_paren: // optional_exprlist_with_paren
      case symbol_kind::S_optional_conflictclause: // optional_conflictclause
      case symbol_kind::S_optional_typename: // optional_typename
      case symbol_kind::S_optional_storage_identifier: // optional_storage_identifier
      case symbol_kind::S_optional_constraintname: // optional_constraintname
      case symbol_kind::S_fk_clause_part: // fk_clause_part
      case symbol_kind::S_fk_clause_part_list: // fk_clause_part_list
      case symbol_kind::S_optional_fk_clause: // optional_fk_clause
        value.YY_MOVE_OR_COPY< std::string > (YY_MOVE (that.value));
        break;

      default:
        break;
    }

#if 201103L <= YY_CPLUSPLUS
    // that is emptied.
    that.state = empty_state;
#endif
  }

  parser::stack_symbol_type::stack_symbol_type (state_type s, YY_MOVE_REF (symbol_type) that)
    : super_type (s, YY_MOVE (that.location))
  {
    switch (that.kind ())
    {
      case symbol_kind::S_columnconstraint: // columnconstraint
        value.move< ColumnConstraint > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_columndef_list: // columndef_list
        value.move< ColumnList > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_columnconstraint_list: // columnconstraint_list
      case symbol_kind::S_tableconstraint: // tableconstraint
      case symbol_kind::S_tableconstraint_list: // tableconstraint_list
      case symbol_kind::S_optional_tableconstraint_list: // optional_tableconstraint_list
        value.move< TableConstraints > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_optional_if_not_exists: // optional_if_not_exists
      case symbol_kind::S_optional_unique: // optional_unique
      case symbol_kind::S_optional_temporary: // optional_temporary
      case symbol_kind::S_optional_always_generated: // optional_always_generated
        value.move< bool > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_createindex_stmt: // createindex_stmt
        value.move< sqlb::IndexPtr > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_indexed_column: // indexed_column
        value.move< sqlb::IndexedColumn > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_indexed_column_list: // indexed_column_list
        value.move< sqlb::IndexedColumnVector > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_columnid_list: // columnid_list
      case symbol_kind::S_optional_columnid_with_paren_list: // optional_columnid_with_paren_list
        value.move< sqlb::StringVector > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_createvirtualtable_stmt: // createvirtualtable_stmt
      case symbol_kind::S_createtable_stmt: // createtable_stmt
        value.move< sqlb::TablePtr > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_tableoption: // tableoption
      case symbol_kind::S_tableoptions_list: // tableoptions_list
      case symbol_kind::S_optional_tableoptions_list: // optional_tableoptions_list
        value.move< std::bitset<sqlb::Table::NumOptions> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_columndef: // columndef
        value.move< std::shared_ptr<sqlb::Field> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_ABORT: // "ABORT"
      case symbol_kind::S_ACTION: // "ACTION"
      case symbol_kind::S_ALWAYS: // "ALWAYS"
      case symbol_kind::S_AND: // "AND"
      case symbol_kind::S_AND_BETWEEN: // "AND BETWEEN"
      case symbol_kind::S_AS: // "AS"
      case symbol_kind::S_ASC: // "ASC"
      case symbol_kind::S_AUTOINCREMENT: // "AUTOINCREMENT"
      case symbol_kind::S_BETWEEN: // "BETWEEN"
      case symbol_kind::S_CASCADE: // "CASCADE"
      case symbol_kind::S_CASE: // "CASE"
      case symbol_kind::S_CAST: // "CAST"
      case symbol_kind::S_CHECK: // "CHECK"
      case symbol_kind::S_COLLATE: // "COLLATE"
      case symbol_kind::S_CONFLICT: // "CONFLICT"
      case symbol_kind::S_CONSTRAINT: // "CONSTRAINT"
      case symbol_kind::S_CREATE: // "CREATE"
      case symbol_kind::S_CURRENT_DATE: // "CURRENT_DATE"
      case symbol_kind::S_CURRENT_TIME: // "CURRENT_TIME"
      case symbol_kind::S_CURRENT_TIMESTAMP: // "CURRENT_TIMESTAMP"
      case symbol_kind::S_DEFAULT: // "DEFAULT"
      case symbol_kind::S_DEFERRABLE: // "DEFERRABLE"
      case symbol_kind::S_DEFERRED: // "DEFERRED"
      case symbol_kind::S_DELETE: // "DELETE"
      case symbol_kind::S_DESC: // "DESC"
      case symbol_kind::S_DISTINCT: // "DISTINCT"
      case symbol_kind::S_ELSE: // "ELSE"
      case symbol_kind::S_END: // "END"
      case symbol_kind::S_ESCAPE: // "ESCAPE"
      case symbol_kind::S_EXISTS: // "EXISTS"
      case symbol_kind::S_FAIL: // "FAIL"
      case symbol_kind::S_FALSE: // "FALSE"
      case symbol_kind::S_FILTER: // "FILTER"
      case symbol_kind::S_FOLLOWING: // "FOLLOWING"
      case symbol_kind::S_FOREIGN: // "FOREIGN"
      case symbol_kind::S_FROM: // "FROM"
      case symbol_kind::S_GENERATED: // "GENERATED"
      case symbol_kind::S_GLOB: // "GLOB"
      case symbol_kind::S_IF: // "IF"
      case symbol_kind::S_IGNORE: // "IGNORE"
      case symbol_kind::S_IMMEDIATE: // "IMMEDIATE"
      case symbol_kind::S_IN: // "IN"
      case symbol_kind::S_INDEX: // "INDEX"
      case symbol_kind::S_INITIALLY: // "INITIALLY"
      case symbol_kind::S_INSERT: // "INSERT"
      case symbol_kind::S_IS: // "IS"
      case symbol_kind::S_ISNULL: // "ISNULL"
      case symbol_kind::S_KEY: // "KEY"
      case symbol_kind::S_LIKE: // "LIKE"
      case symbol_kind::S_MATCH: // "MATCH"
      case symbol_kind::S_NO: // "NO"
      case symbol_kind::S_NOT: // "NOT"
      case symbol_kind::S_NOTNULL: // "NOTNULL"
      case symbol_kind::S_NULL: // "NULL"
      case symbol_kind::S_ON: // "ON"
      case symbol_kind::S_OR: // "OR"
      case symbol_kind::S_OVER: // "OVER"
      case symbol_kind::S_PARTITION: // "PARTITION"
      case symbol_kind::S_PRECEDING: // "PRECEDING"
      case symbol_kind::S_PRIMARY: // "PRIMARY"
      case symbol_kind::S_RAISE: // "RAISE"
      case symbol_kind::S_RANGE: // "RANGE"
      case symbol_kind::S_REFERENCES: // "REFERENCES"
      case symbol_kind::S_REGEXP: // "REGEXP"
      case symbol_kind::S_REPLACE: // "REPLACE"
      case symbol_kind::S_RESTRICT: // "RESTRICT"
      case symbol_kind::S_RETURNING: // "RETURNING"
      case symbol_kind::S_ROLLBACK: // "ROLLBACK"
      case symbol_kind::S_ROWID: // "ROWID"
      case symbol_kind::S_ROWS: // "ROWS"
      case symbol_kind::S_SELECT: // "SELECT"
      case symbol_kind::S_SET: // "SET"
      case symbol_kind::S_STORED: // "STORED"
      case symbol_kind::S_STRICT: // "STRICT"
      case symbol_kind::S_TABLE: // "TABLE"
      case symbol_kind::S_TEMP: // "TEMP"
      case symbol_kind::S_TEMPORARY: // "TEMPORARY"
      case symbol_kind::S_THEN: // "THEN"
      case symbol_kind::S_TRUE: // "TRUE"
      case symbol_kind::S_UNBOUNDED: // "UNBOUNDED"
      case symbol_kind::S_UNIQUE: // "UNIQUE"
      case symbol_kind::S_UPDATE: // "UPDATE"
      case symbol_kind::S_USING: // "USING"
      case symbol_kind::S_VIRTUAL: // "VIRTUAL"
      case symbol_kind::S_WHEN: // "WHEN"
      case symbol_kind::S_WHERE: // "WHERE"
      case symbol_kind::S_WITHOUT: // "WITHOUT"
      case symbol_kind::S_IDENTIFIER: // "identifier"
      case symbol_kind::S_NUMERIC: // "numeric"
      case symbol_kind::S_STRINGLITERAL: // "string literal"
      case symbol_kind::S_QUOTEDLITERAL: // "quoted literal"
      case symbol_kind::S_BLOBLITERAL: // "blob literal"
      case symbol_kind::S_BINDPARAMETER: // "bind parameter"
      case symbol_kind::S_literalvalue: // literalvalue
      case symbol_kind::S_id: // id
      case symbol_kind::S_allowed_keywords_as_identifier: // allowed_keywords_as_identifier
      case symbol_kind::S_tableid: // tableid
      case symbol_kind::S_columnid: // columnid
      case symbol_kind::S_signednumber: // signednumber
      case symbol_kind::S_signednumber_or_numeric: // signednumber_or_numeric
      case symbol_kind::S_typename_namelist: // typename_namelist
      case symbol_kind::S_type_name: // type_name
      case symbol_kind::S_unary_expr: // unary_expr
      case symbol_kind::S_binary_expr: // binary_expr
      case symbol_kind::S_like_expr: // like_expr
      case symbol_kind::S_exprlist_expr: // exprlist_expr
      case symbol_kind::S_function_name: // function_name
      case symbol_kind::S_function_expr: // function_expr
      case symbol_kind::S_isnull_expr: // isnull_expr
      case symbol_kind::S_between_expr: // between_expr
      case symbol_kind::S_in_expr: // in_expr
      case symbol_kind::S_whenthenlist_expr: // whenthenlist_expr
      case symbol_kind::S_case_expr: // case_expr
      case symbol_kind::S_raise_expr: // raise_expr
      case symbol_kind::S_expr: // expr
      case symbol_kind::S_select_stmt: // select_stmt
      case symbol_kind::S_optional_sort_order: // optional_sort_order
      case symbol_kind::S_optional_where: // optional_where
      case symbol_kind::S_tableid_with_uninteresting_schema: // tableid_with_uninteresting_schema
      case symbol_kind::S_optional_exprlist_with_paren: // optional_exprlist_with_paren
      case symbol_kind::S_optional_conflictclause: // optional_conflictclause
      case symbol_kind::S_optional_typename: // optional_typename
      case symbol_kind::S_optional_storage_identifier: // optional_storage_identifier
      case symbol_kind::S_optional_constraintname: // optional_constraintname
      case symbol_kind::S_fk_clause_part: // fk_clause_part
      case symbol_kind::S_fk_clause_part_list: // fk_clause_part_list
      case symbol_kind::S_optional_fk_clause: // optional_fk_clause
        value.move< std::string > (YY_MOVE (that.value));
        break;

      default:
        break;
    }

    // that is emptied.
    that.kind_ = symbol_kind::S_YYEMPTY;
  }

#if YY_CPLUSPLUS < 201103L
  parser::stack_symbol_type&
  parser::stack_symbol_type::operator= (const stack_symbol_type& that)
  {
    state = that.state;
    switch (that.kind ())
    {
      case symbol_kind::S_columnconstraint: // columnconstraint
        value.copy< ColumnConstraint > (that.value);
        break;

      case symbol_kind::S_columndef_list: // columndef_list
        value.copy< ColumnList > (that.value);
        break;

      case symbol_kind::S_columnconstraint_list: // columnconstraint_list
      case symbol_kind::S_tableconstraint: // tableconstraint
      case symbol_kind::S_tableconstraint_list: // tableconstraint_list
      case symbol_kind::S_optional_tableconstraint_list: // optional_tableconstraint_list
        value.copy< TableConstraints > (that.value);
        break;

      case symbol_kind::S_optional_if_not_exists: // optional_if_not_exists
      case symbol_kind::S_optional_unique: // optional_unique
      case symbol_kind::S_optional_temporary: // optional_temporary
      case symbol_kind::S_optional_always_generated: // optional_always_generated
        value.copy< bool > (that.value);
        break;

      case symbol_kind::S_createindex_stmt: // createindex_stmt
        value.copy< sqlb::IndexPtr > (that.value);
        break;

      case symbol_kind::S_indexed_column: // indexed_column
        value.copy< sqlb::IndexedColumn > (that.value);
        break;

      case symbol_kind::S_indexed_column_list: // indexed_column_list
        value.copy< sqlb::IndexedColumnVector > (that.value);
        break;

      case symbol_kind::S_columnid_list: // columnid_list
      case symbol_kind::S_optional_columnid_with_paren_list: // optional_columnid_with_paren_list
        value.copy< sqlb::StringVector > (that.value);
        break;

      case symbol_kind::S_createvirtualtable_stmt: // createvirtualtable_stmt
      case symbol_kind::S_createtable_stmt: // createtable_stmt
        value.copy< sqlb::TablePtr > (that.value);
        break;

      case symbol_kind::S_tableoption: // tableoption
      case symbol_kind::S_tableoptions_list: // tableoptions_list
      case symbol_kind::S_optional_tableoptions_list: // optional_tableoptions_list
        value.copy< std::bitset<sqlb::Table::NumOptions> > (that.value);
        break;

      case symbol_kind::S_columndef: // columndef
        value.copy< std::shared_ptr<sqlb::Field> > (that.value);
        break;

      case symbol_kind::S_ABORT: // "ABORT"
      case symbol_kind::S_ACTION: // "ACTION"
      case symbol_kind::S_ALWAYS: // "ALWAYS"
      case symbol_kind::S_AND: // "AND"
      case symbol_kind::S_AND_BETWEEN: // "AND BETWEEN"
      case symbol_kind::S_AS: // "AS"
      case symbol_kind::S_ASC: // "ASC"
      case symbol_kind::S_AUTOINCREMENT: // "AUTOINCREMENT"
      case symbol_kind::S_BETWEEN: // "BETWEEN"
      case symbol_kind::S_CASCADE: // "CASCADE"
      case symbol_kind::S_CASE: // "CASE"
      case symbol_kind::S_CAST: // "CAST"
      case symbol_kind::S_CHECK: // "CHECK"
      case symbol_kind::S_COLLATE: // "COLLATE"
      case symbol_kind::S_CONFLICT: // "CONFLICT"
      case symbol_kind::S_CONSTRAINT: // "CONSTRAINT"
      case symbol_kind::S_CREATE: // "CREATE"
      case symbol_kind::S_CURRENT_DATE: // "CURRENT_DATE"
      case symbol_kind::S_CURRENT_TIME: // "CURRENT_TIME"
      case symbol_kind::S_CURRENT_TIMESTAMP: // "CURRENT_TIMESTAMP"
      case symbol_kind::S_DEFAULT: // "DEFAULT"
      case symbol_kind::S_DEFERRABLE: // "DEFERRABLE"
      case symbol_kind::S_DEFERRED: // "DEFERRED"
      case symbol_kind::S_DELETE: // "DELETE"
      case symbol_kind::S_DESC: // "DESC"
      case symbol_kind::S_DISTINCT: // "DISTINCT"
      case symbol_kind::S_ELSE: // "ELSE"
      case symbol_kind::S_END: // "END"
      case symbol_kind::S_ESCAPE: // "ESCAPE"
      case symbol_kind::S_EXISTS: // "EXISTS"
      case symbol_kind::S_FAIL: // "FAIL"
      case symbol_kind::S_FALSE: // "FALSE"
      case symbol_kind::S_FILTER: // "FILTER"
      case symbol_kind::S_FOLLOWING: // "FOLLOWING"
      case symbol_kind::S_FOREIGN: // "FOREIGN"
      case symbol_kind::S_FROM: // "FROM"
      case symbol_kind::S_GENERATED: // "GENERATED"
      case symbol_kind::S_GLOB: // "GLOB"
      case symbol_kind::S_IF: // "IF"
      case symbol_kind::S_IGNORE: // "IGNORE"
      case symbol_kind::S_IMMEDIATE: // "IMMEDIATE"
      case symbol_kind::S_IN: // "IN"
      case symbol_kind::S_INDEX: // "INDEX"
      case symbol_kind::S_INITIALLY: // "INITIALLY"
      case symbol_kind::S_INSERT: // "INSERT"
      case symbol_kind::S_IS: // "IS"
      case symbol_kind::S_ISNULL: // "ISNULL"
      case symbol_kind::S_KEY: // "KEY"
      case symbol_kind::S_LIKE: // "LIKE"
      case symbol_kind::S_MATCH: // "MATCH"
      case symbol_kind::S_NO: // "NO"
      case symbol_kind::S_NOT: // "NOT"
      case symbol_kind::S_NOTNULL: // "NOTNULL"
      case symbol_kind::S_NULL: // "NULL"
      case symbol_kind::S_ON: // "ON"
      case symbol_kind::S_OR: // "OR"
      case symbol_kind::S_OVER: // "OVER"
      case symbol_kind::S_PARTITION: // "PARTITION"
      case symbol_kind::S_PRECEDING: // "PRECEDING"
      case symbol_kind::S_PRIMARY: // "PRIMARY"
      case symbol_kind::S_RAISE: // "RAISE"
      case symbol_kind::S_RANGE: // "RANGE"
      case symbol_kind::S_REFERENCES: // "REFERENCES"
      case symbol_kind::S_REGEXP: // "REGEXP"
      case symbol_kind::S_REPLACE: // "REPLACE"
      case symbol_kind::S_RESTRICT: // "RESTRICT"
      case symbol_kind::S_RETURNING: // "RETURNING"
      case symbol_kind::S_ROLLBACK: // "ROLLBACK"
      case symbol_kind::S_ROWID: // "ROWID"
      case symbol_kind::S_ROWS: // "ROWS"
      case symbol_kind::S_SELECT: // "SELECT"
      case symbol_kind::S_SET: // "SET"
      case symbol_kind::S_STORED: // "STORED"
      case symbol_kind::S_STRICT: // "STRICT"
      case symbol_kind::S_TABLE: // "TABLE"
      case symbol_kind::S_TEMP: // "TEMP"
      case symbol_kind::S_TEMPORARY: // "TEMPORARY"
      case symbol_kind::S_THEN: // "THEN"
      case symbol_kind::S_TRUE: // "TRUE"
      case symbol_kind::S_UNBOUNDED: // "UNBOUNDED"
      case symbol_kind::S_UNIQUE: // "UNIQUE"
      case symbol_kind::S_UPDATE: // "UPDATE"
      case symbol_kind::S_USING: // "USING"
      case symbol_kind::S_VIRTUAL: // "VIRTUAL"
      case symbol_kind::S_WHEN: // "WHEN"
      case symbol_kind::S_WHERE: // "WHERE"
      case symbol_kind::S_WITHOUT: // "WITHOUT"
      case symbol_kind::S_IDENTIFIER: // "identifier"
      case symbol_kind::S_NUMERIC: // "numeric"
      case symbol_kind::S_STRINGLITERAL: // "string literal"
      case symbol_kind::S_QUOTEDLITERAL: // "quoted literal"
      case symbol_kind::S_BLOBLITERAL: // "blob literal"
      case symbol_kind::S_BINDPARAMETER: // "bind parameter"
      case symbol_kind::S_literalvalue: // literalvalue
      case symbol_kind::S_id: // id
      case symbol_kind::S_allowed_keywords_as_identifier: // allowed_keywords_as_identifier
      case symbol_kind::S_tableid: // tableid
      case symbol_kind::S_columnid: // columnid
      case symbol_kind::S_signednumber: // signednumber
      case symbol_kind::S_signednumber_or_numeric: // signednumber_or_numeric
      case symbol_kind::S_typename_namelist: // typename_namelist
      case symbol_kind::S_type_name: // type_name
      case symbol_kind::S_unary_expr: // unary_expr
      case symbol_kind::S_binary_expr: // binary_expr
      case symbol_kind::S_like_expr: // like_expr
      case symbol_kind::S_exprlist_expr: // exprlist_expr
      case symbol_kind::S_function_name: // function_name
      case symbol_kind::S_function_expr: // function_expr
      case symbol_kind::S_isnull_expr: // isnull_expr
      case symbol_kind::S_between_expr: // between_expr
      case symbol_kind::S_in_expr: // in_expr
      case symbol_kind::S_whenthenlist_expr: // whenthenlist_expr
      case symbol_kind::S_case_expr: // case_expr
      case symbol_kind::S_raise_expr: // raise_expr
      case symbol_kind::S_expr: // expr
      case symbol_kind::S_select_stmt: // select_stmt
      case symbol_kind::S_optional_sort_order: // optional_sort_order
      case symbol_kind::S_optional_where: // optional_where
      case symbol_kind::S_tableid_with_uninteresting_schema: // tableid_with_uninteresting_schema
      case symbol_kind::S_optional_exprlist_with_paren: // optional_exprlist_with_paren
      case symbol_kind::S_optional_conflictclause: // optional_conflictclause
      case symbol_kind::S_optional_typename: // optional_typename
      case symbol_kind::S_optional_storage_identifier: // optional_storage_identifier
      case symbol_kind::S_optional_constraintname: // optional_constraintname
      case symbol_kind::S_fk_clause_part: // fk_clause_part
      case symbol_kind::S_fk_clause_part_list: // fk_clause_part_list
      case symbol_kind::S_optional_fk_clause: // optional_fk_clause
        value.copy< std::string > (that.value);
        break;

      default:
        break;
    }

    location = that.location;
    return *this;
  }

  parser::stack_symbol_type&
  parser::stack_symbol_type::operator= (stack_symbol_type& that)
  {
    state = that.state;
    switch (that.kind ())
    {
      case symbol_kind::S_columnconstraint: // columnconstraint
        value.move< ColumnConstraint > (that.value);
        break;

      case symbol_kind::S_columndef_list: // columndef_list
        value.move< ColumnList > (that.value);
        break;

      case symbol_kind::S_columnconstraint_list: // columnconstraint_list
      case symbol_kind::S_tableconstraint: // tableconstraint
      case symbol_kind::S_tableconstraint_list: // tableconstraint_list
      case symbol_kind::S_optional_tableconstraint_list: // optional_tableconstraint_list
        value.move< TableConstraints > (that.value);
        break;

      case symbol_kind::S_optional_if_not_exists: // optional_if_not_exists
      case symbol_kind::S_optional_unique: // optional_unique
      case symbol_kind::S_optional_temporary: // optional_temporary
      case symbol_kind::S_optional_always_generated: // optional_always_generated
        value.move< bool > (that.value);
        break;

      case symbol_kind::S_createindex_stmt: // createindex_stmt
        value.move< sqlb::IndexPtr > (that.value);
        break;

      case symbol_kind::S_indexed_column: // indexed_column
        value.move< sqlb::IndexedColumn > (that.value);
        break;

      case symbol_kind::S_indexed_column_list: // indexed_column_list
        value.move< sqlb::IndexedColumnVector > (that.value);
        break;

      case symbol_kind::S_columnid_list: // columnid_list
      case symbol_kind::S_optional_columnid_with_paren_list: // optional_columnid_with_paren_list
        value.move< sqlb::StringVector > (that.value);
        break;

      case symbol_kind::S_createvirtualtable_stmt: // createvirtualtable_stmt
      case symbol_kind::S_createtable_stmt: // createtable_stmt
        value.move< sqlb::TablePtr > (that.value);
        break;

      case symbol_kind::S_tableoption: // tableoption
      case symbol_kind::S_tableoptions_list: // tableoptions_list
      case symbol_kind::S_optional_tableoptions_list: // optional_tableoptions_list
        value.move< std::bitset<sqlb::Table::NumOptions> > (that.value);
        break;

      case symbol_kind::S_columndef: // columndef
        value.move< std::shared_ptr<sqlb::Field> > (that.value);
        break;

      case symbol_kind::S_ABORT: // "ABORT"
      case symbol_kind::S_ACTION: // "ACTION"
      case symbol_kind::S_ALWAYS: // "ALWAYS"
      case symbol_kind::S_AND: // "AND"
      case symbol_kind::S_AND_BETWEEN: // "AND BETWEEN"
      case symbol_kind::S_AS: // "AS"
      case symbol_kind::S_ASC: // "ASC"
      case symbol_kind::S_AUTOINCREMENT: // "AUTOINCREMENT"
      case symbol_kind::S_BETWEEN: // "BETWEEN"
      case symbol_kind::S_CASCADE: // "CASCADE"
      case symbol_kind::S_CASE: // "CASE"
      case symbol_kind::S_CAST: // "CAST"
      case symbol_kind::S_CHECK: // "CHECK"
      case symbol_kind::S_COLLATE: // "COLLATE"
      case symbol_kind::S_CONFLICT: // "CONFLICT"
      case symbol_kind::S_CONSTRAINT: // "CONSTRAINT"
      case symbol_kind::S_CREATE: // "CREATE"
      case symbol_kind::S_CURRENT_DATE: // "CURRENT_DATE"
      case symbol_kind::S_CURRENT_TIME: // "CURRENT_TIME"
      case symbol_kind::S_CURRENT_TIMESTAMP: // "CURRENT_TIMESTAMP"
      case symbol_kind::S_DEFAULT: // "DEFAULT"
      case symbol_kind::S_DEFERRABLE: // "DEFERRABLE"
      case symbol_kind::S_DEFERRED: // "DEFERRED"
      case symbol_kind::S_DELETE: // "DELETE"
      case symbol_kind::S_DESC: // "DESC"
      case symbol_kind::S_DISTINCT: // "DISTINCT"
      case symbol_kind::S_ELSE: // "ELSE"
      case symbol_kind::S_END: // "END"
      case symbol_kind::S_ESCAPE: // "ESCAPE"
      case symbol_kind::S_EXISTS: // "EXISTS"
      case symbol_kind::S_FAIL: // "FAIL"
      case symbol_kind::S_FALSE: // "FALSE"
      case symbol_kind::S_FILTER: // "FILTER"
      case symbol_kind::S_FOLLOWING: // "FOLLOWING"
      case symbol_kind::S_FOREIGN: // "FOREIGN"
      case symbol_kind::S_FROM: // "FROM"
      case symbol_kind::S_GENERATED: // "GENERATED"
      case symbol_kind::S_GLOB: // "GLOB"
      case symbol_kind::S_IF: // "IF"
      case symbol_kind::S_IGNORE: // "IGNORE"
      case symbol_kind::S_IMMEDIATE: // "IMMEDIATE"
      case symbol_kind::S_IN: // "IN"
      case symbol_kind::S_INDEX: // "INDEX"
      case symbol_kind::S_INITIALLY: // "INITIALLY"
      case symbol_kind::S_INSERT: // "INSERT"
      case symbol_kind::S_IS: // "IS"
      case symbol_kind::S_ISNULL: // "ISNULL"
      case symbol_kind::S_KEY: // "KEY"
      case symbol_kind::S_LIKE: // "LIKE"
      case symbol_kind::S_MATCH: // "MATCH"
      case symbol_kind::S_NO: // "NO"
      case symbol_kind::S_NOT: // "NOT"
      case symbol_kind::S_NOTNULL: // "NOTNULL"
      case symbol_kind::S_NULL: // "NULL"
      case symbol_kind::S_ON: // "ON"
      case symbol_kind::S_OR: // "OR"
      case symbol_kind::S_OVER: // "OVER"
      case symbol_kind::S_PARTITION: // "PARTITION"
      case symbol_kind::S_PRECEDING: // "PRECEDING"
      case symbol_kind::S_PRIMARY: // "PRIMARY"
      case symbol_kind::S_RAISE: // "RAISE"
      case symbol_kind::S_RANGE: // "RANGE"
      case symbol_kind::S_REFERENCES: // "REFERENCES"
      case symbol_kind::S_REGEXP: // "REGEXP"
      case symbol_kind::S_REPLACE: // "REPLACE"
      case symbol_kind::S_RESTRICT: // "RESTRICT"
      case symbol_kind::S_RETURNING: // "RETURNING"
      case symbol_kind::S_ROLLBACK: // "ROLLBACK"
      case symbol_kind::S_ROWID: // "ROWID"
      case symbol_kind::S_ROWS: // "ROWS"
      case symbol_kind::S_SELECT: // "SELECT"
      case symbol_kind::S_SET: // "SET"
      case symbol_kind::S_STORED: // "STORED"
      case symbol_kind::S_STRICT: // "STRICT"
      case symbol_kind::S_TABLE: // "TABLE"
      case symbol_kind::S_TEMP: // "TEMP"
      case symbol_kind::S_TEMPORARY: // "TEMPORARY"
      case symbol_kind::S_THEN: // "THEN"
      case symbol_kind::S_TRUE: // "TRUE"
      case symbol_kind::S_UNBOUNDED: // "UNBOUNDED"
      case symbol_kind::S_UNIQUE: // "UNIQUE"
      case symbol_kind::S_UPDATE: // "UPDATE"
      case symbol_kind::S_USING: // "USING"
      case symbol_kind::S_VIRTUAL: // "VIRTUAL"
      case symbol_kind::S_WHEN: // "WHEN"
      case symbol_kind::S_WHERE: // "WHERE"
      case symbol_kind::S_WITHOUT: // "WITHOUT"
      case symbol_kind::S_IDENTIFIER: // "identifier"
      case symbol_kind::S_NUMERIC: // "numeric"
      case symbol_kind::S_STRINGLITERAL: // "string literal"
      case symbol_kind::S_QUOTEDLITERAL: // "quoted literal"
      case symbol_kind::S_BLOBLITERAL: // "blob literal"
      case symbol_kind::S_BINDPARAMETER: // "bind parameter"
      case symbol_kind::S_literalvalue: // literalvalue
      case symbol_kind::S_id: // id
      case symbol_kind::S_allowed_keywords_as_identifier: // allowed_keywords_as_identifier
      case symbol_kind::S_tableid: // tableid
      case symbol_kind::S_columnid: // columnid
      case symbol_kind::S_signednumber: // signednumber
      case symbol_kind::S_signednumber_or_numeric: // signednumber_or_numeric
      case symbol_kind::S_typename_namelist: // typename_namelist
      case symbol_kind::S_type_name: // type_name
      case symbol_kind::S_unary_expr: // unary_expr
      case symbol_kind::S_binary_expr: // binary_expr
      case symbol_kind::S_like_expr: // like_expr
      case symbol_kind::S_exprlist_expr: // exprlist_expr
      case symbol_kind::S_function_name: // function_name
      case symbol_kind::S_function_expr: // function_expr
      case symbol_kind::S_isnull_expr: // isnull_expr
      case symbol_kind::S_between_expr: // between_expr
      case symbol_kind::S_in_expr: // in_expr
      case symbol_kind::S_whenthenlist_expr: // whenthenlist_expr
      case symbol_kind::S_case_expr: // case_expr
      case symbol_kind::S_raise_expr: // raise_expr
      case symbol_kind::S_expr: // expr
      case symbol_kind::S_select_stmt: // select_stmt
      case symbol_kind::S_optional_sort_order: // optional_sort_order
      case symbol_kind::S_optional_where: // optional_where
      case symbol_kind::S_tableid_with_uninteresting_schema: // tableid_with_uninteresting_schema
      case symbol_kind::S_optional_exprlist_with_paren: // optional_exprlist_with_paren
      case symbol_kind::S_optional_conflictclause: // optional_conflictclause
      case symbol_kind::S_optional_typename: // optional_typename
      case symbol_kind::S_optional_storage_identifier: // optional_storage_identifier
      case symbol_kind::S_optional_constraintname: // optional_constraintname
      case symbol_kind::S_fk_clause_part: // fk_clause_part
      case symbol_kind::S_fk_clause_part_list: // fk_clause_part_list
      case symbol_kind::S_optional_fk_clause: // optional_fk_clause
        value.move< std::string > (that.value);
        break;

      default:
        break;
    }

    location = that.location;
    // that is emptied.
    that.state = empty_state;
    return *this;
  }
#endif

  template <typename Base>
  void
  parser::yy_destroy_ (const char* yymsg, basic_symbol<Base>& yysym) const
  {
    if (yymsg)
      YY_SYMBOL_PRINT (yymsg, yysym);
  }

#if YYDEBUG
  template <typename Base>
  void
  parser::yy_print_ (std::ostream& yyo, const basic_symbol<Base>& yysym) const
  {
    std::ostream& yyoutput = yyo;
    YY_USE (yyoutput);
    if (yysym.empty ())
      yyo << "empty symbol";
    else
      {
        symbol_kind_type yykind = yysym.kind ();
        yyo << (yykind < YYNTOKENS ? "token" : "nterm")
            << ' ' << yysym.name () << " ("
            << yysym.location << ": ";
        YY_USE (yykind);
        yyo << ')';
      }
  }
#endif

  void
  parser::yypush_ (const char* m, YY_MOVE_REF (stack_symbol_type) sym)
  {
    if (m)
      YY_SYMBOL_PRINT (m, sym);
    yystack_.push (YY_MOVE (sym));
  }

  void
  parser::yypush_ (const char* m, state_type s, YY_MOVE_REF (symbol_type) sym)
  {
#if 201103L <= YY_CPLUSPLUS
    yypush_ (m, stack_symbol_type (s, std::move (sym)));
#else
    stack_symbol_type ss (s, sym);
    yypush_ (m, ss);
#endif
  }

  void
  parser::yypop_ (int n) YY_NOEXCEPT
  {
    yystack_.pop (n);
  }

#if YYDEBUG
  std::ostream&
  parser::debug_stream () const
  {
    return *yycdebug_;
  }

  void
  parser::set_debug_stream (std::ostream& o)
  {
    yycdebug_ = &o;
  }


  parser::debug_level_type
  parser::debug_level () const
  {
    return yydebug_;
  }

  void
  parser::set_debug_level (debug_level_type l)
  {
    yydebug_ = l;
  }
#endif // YYDEBUG

  parser::state_type
  parser::yy_lr_goto_state_ (state_type yystate, int yysym)
  {
    int yyr = yypgoto_[yysym - YYNTOKENS] + yystate;
    if (0 <= yyr && yyr <= yylast_ && yycheck_[yyr] == yystate)
      return yytable_[yyr];
    else
      return yydefgoto_[yysym - YYNTOKENS];
  }

  bool
  parser::yy_pact_value_is_default_ (int yyvalue) YY_NOEXCEPT
  {
    return yyvalue == yypact_ninf_;
  }

  bool
  parser::yy_table_value_is_error_ (int yyvalue) YY_NOEXCEPT
  {
    return yyvalue == yytable_ninf_;
  }

  int
  parser::operator() ()
  {
    return parse ();
  }

  int
  parser::parse ()
  {
    int yyn;
    /// Length of the RHS of the rule being reduced.
    int yylen = 0;

    // Error handling.
    int yynerrs_ = 0;
    int yyerrstatus_ = 0;

    /// The lookahead symbol.
    symbol_type yyla;

    /// The locations where the error started and ended.
    stack_symbol_type yyerror_range[3];

    /// The return value of parse ().
    int yyresult;

#if YY_EXCEPTIONS
    try
#endif // YY_EXCEPTIONS
      {
    YYCDEBUG << "Starting parse\n";


    /* Initialize the stack.  The initial state will be set in
       yynewstate, since the latter expects the semantical and the
       location values to have been already stored, initialize these
       stacks with a primary value.  */
    yystack_.clear ();
    yypush_ (YY_NULLPTR, 0, YY_MOVE (yyla));

  /*-----------------------------------------------.
  | yynewstate -- push a new symbol on the stack.  |
  `-----------------------------------------------*/
  yynewstate:
    YYCDEBUG << "Entering state " << int (yystack_[0].state) << '\n';
    YY_STACK_PRINT ();

    // Accept?
    if (yystack_[0].state == yyfinal_)
      YYACCEPT;

    goto yybackup;


  /*-----------.
  | yybackup.  |
  `-----------*/
  yybackup:
    // Try to take a decision without lookahead.
    yyn = yypact_[+yystack_[0].state];
    if (yy_pact_value_is_default_ (yyn))
      goto yydefault;

    // Read a lookahead token.
    if (yyla.empty ())
      {
        YYCDEBUG << "Reading a token\n";
#if YY_EXCEPTIONS
        try
#endif // YY_EXCEPTIONS
          {
            symbol_type yylookahead (yylex (yyscanner, drv));
            yyla.move (yylookahead);
          }
#if YY_EXCEPTIONS
        catch (const syntax_error& yyexc)
          {
            YYCDEBUG << "Caught exception: " << yyexc.what() << '\n';
            error (yyexc);
            goto yyerrlab1;
          }
#endif // YY_EXCEPTIONS
      }
    YY_SYMBOL_PRINT ("Next token is", yyla);

    if (yyla.kind () == symbol_kind::S_YYerror)
    {
      // The scanner already issued an error message, process directly
      // to error recovery.  But do not keep the error token as
      // lookahead, it is too special and may lead us to an endless
      // loop in error recovery. */
      yyla.kind_ = symbol_kind::S_YYUNDEF;
      goto yyerrlab1;
    }

    /* If the proper action on seeing token YYLA.TYPE is to reduce or
       to detect an error, take that action.  */
    yyn += yyla.kind ();
    if (yyn < 0 || yylast_ < yyn || yycheck_[yyn] != yyla.kind ())
      {
        goto yydefault;
      }

    // Reduce or error.
    yyn = yytable_[yyn];
    if (yyn <= 0)
      {
        if (yy_table_value_is_error_ (yyn))
          goto yyerrlab;
        yyn = -yyn;
        goto yyreduce;
      }

    // Count tokens shifted since error; after three, turn off error status.
    if (yyerrstatus_)
      --yyerrstatus_;

    // Shift the lookahead token.
    yypush_ ("Shifting", state_type (yyn), YY_MOVE (yyla));
    goto yynewstate;


  /*-----------------------------------------------------------.
  | yydefault -- do the default action for the current state.  |
  `-----------------------------------------------------------*/
  yydefault:
    yyn = yydefact_[+yystack_[0].state];
    if (yyn == 0)
      goto yyerrlab;
    goto yyreduce;


  /*-----------------------------.
  | yyreduce -- do a reduction.  |
  `-----------------------------*/
  yyreduce:
    yylen = yyr2_[yyn];
    {
      stack_symbol_type yylhs;
      yylhs.state = yy_lr_goto_state_ (yystack_[yylen].state, yyr1_[yyn]);
      /* Variants are always initialized to an empty instance of the
         correct type. The default '$$ = $1' action is NOT applied
         when using variants.  */
      switch (yyr1_[yyn])
    {
      case symbol_kind::S_columnconstraint: // columnconstraint
        yylhs.value.emplace< ColumnConstraint > ();
        break;

      case symbol_kind::S_columndef_list: // columndef_list
        yylhs.value.emplace< ColumnList > ();
        break;

      case symbol_kind::S_columnconstraint_list: // columnconstraint_list
      case symbol_kind::S_tableconstraint: // tableconstraint
      case symbol_kind::S_tableconstraint_list: // tableconstraint_list
      case symbol_kind::S_optional_tableconstraint_list: // optional_tableconstraint_list
        yylhs.value.emplace< TableConstraints > ();
        break;

      case symbol_kind::S_optional_if_not_exists: // optional_if_not_exists
      case symbol_kind::S_optional_unique: // optional_unique
      case symbol_kind::S_optional_temporary: // optional_temporary
      case symbol_kind::S_optional_always_generated: // optional_always_generated
        yylhs.value.emplace< bool > ();
        break;

      case symbol_kind::S_createindex_stmt: // createindex_stmt
        yylhs.value.emplace< sqlb::IndexPtr > ();
        break;

      case symbol_kind::S_indexed_column: // indexed_column
        yylhs.value.emplace< sqlb::IndexedColumn > ();
        break;

      case symbol_kind::S_indexed_column_list: // indexed_column_list
        yylhs.value.emplace< sqlb::IndexedColumnVector > ();
        break;

      case symbol_kind::S_columnid_list: // columnid_list
      case symbol_kind::S_optional_columnid_with_paren_list: // optional_columnid_with_paren_list
        yylhs.value.emplace< sqlb::StringVector > ();
        break;

      case symbol_kind::S_createvirtualtable_stmt: // createvirtualtable_stmt
      case symbol_kind::S_createtable_stmt: // createtable_stmt
        yylhs.value.emplace< sqlb::TablePtr > ();
        break;

      case symbol_kind::S_tableoption: // tableoption
      case symbol_kind::S_tableoptions_list: // tableoptions_list
      case symbol_kind::S_optional_tableoptions_list: // optional_tableoptions_list
        yylhs.value.emplace< std::bitset<sqlb::Table::NumOptions> > ();
        break;

      case symbol_kind::S_columndef: // columndef
        yylhs.value.emplace< std::shared_ptr<sqlb::Field> > ();
        break;

      case symbol_kind::S_ABORT: // "ABORT"
      case symbol_kind::S_ACTION: // "ACTION"
      case symbol_kind::S_ALWAYS: // "ALWAYS"
      case symbol_kind::S_AND: // "AND"
      case symbol_kind::S_AND_BETWEEN: // "AND BETWEEN"
      case symbol_kind::S_AS: // "AS"
      case symbol_kind::S_ASC: // "ASC"
      case symbol_kind::S_AUTOINCREMENT: // "AUTOINCREMENT"
      case symbol_kind::S_BETWEEN: // "BETWEEN"
      case symbol_kind::S_CASCADE: // "CASCADE"
      case symbol_kind::S_CASE: // "CASE"
      case symbol_kind::S_CAST: // "CAST"
      case symbol_kind::S_CHECK: // "CHECK"
      case symbol_kind::S_COLLATE: // "COLLATE"
      case symbol_kind::S_CONFLICT: // "CONFLICT"
      case symbol_kind::S_CONSTRAINT: // "CONSTRAINT"
      case symbol_kind::S_CREATE: // "CREATE"
      case symbol_kind::S_CURRENT_DATE: // "CURRENT_DATE"
      case symbol_kind::S_CURRENT_TIME: // "CURRENT_TIME"
      case symbol_kind::S_CURRENT_TIMESTAMP: // "CURRENT_TIMESTAMP"
      case symbol_kind::S_DEFAULT: // "DEFAULT"
      case symbol_kind::S_DEFERRABLE: // "DEFERRABLE"
      case symbol_kind::S_DEFERRED: // "DEFERRED"
      case symbol_kind::S_DELETE: // "DELETE"
      case symbol_kind::S_DESC: // "DESC"
      case symbol_kind::S_DISTINCT: // "DISTINCT"
      case symbol_kind::S_ELSE: // "ELSE"
      case symbol_kind::S_END: // "END"
      case symbol_kind::S_ESCAPE: // "ESCAPE"
      case symbol_kind::S_EXISTS: // "EXISTS"
      case symbol_kind::S_FAIL: // "FAIL"
      case symbol_kind::S_FALSE: // "FALSE"
      case symbol_kind::S_FILTER: // "FILTER"
      case symbol_kind::S_FOLLOWING: // "FOLLOWING"
      case symbol_kind::S_FOREIGN: // "FOREIGN"
      case symbol_kind::S_FROM: // "FROM"
      case symbol_kind::S_GENERATED: // "GENERATED"
      case symbol_kind::S_GLOB: // "GLOB"
      case symbol_kind::S_IF: // "IF"
      case symbol_kind::S_IGNORE: // "IGNORE"
      case symbol_kind::S_IMMEDIATE: // "IMMEDIATE"
      case symbol_kind::S_IN: // "IN"
      case symbol_kind::S_INDEX: // "INDEX"
      case symbol_kind::S_INITIALLY: // "INITIALLY"
      case symbol_kind::S_INSERT: // "INSERT"
      case symbol_kind::S_IS: // "IS"
      case symbol_kind::S_ISNULL: // "ISNULL"
      case symbol_kind::S_KEY: // "KEY"
      case symbol_kind::S_LIKE: // "LIKE"
      case symbol_kind::S_MATCH: // "MATCH"
      case symbol_kind::S_NO: // "NO"
      case symbol_kind::S_NOT: // "NOT"
      case symbol_kind::S_NOTNULL: // "NOTNULL"
      case symbol_kind::S_NULL: // "NULL"
      case symbol_kind::S_ON: // "ON"
      case symbol_kind::S_OR: // "OR"
      case symbol_kind::S_OVER: // "OVER"
      case symbol_kind::S_PARTITION: // "PARTITION"
      case symbol_kind::S_PRECEDING: // "PRECEDING"
      case symbol_kind::S_PRIMARY: // "PRIMARY"
      case symbol_kind::S_RAISE: // "RAISE"
      case symbol_kind::S_RANGE: // "RANGE"
      case symbol_kind::S_REFERENCES: // "REFERENCES"
      case symbol_kind::S_REGEXP: // "REGEXP"
      case symbol_kind::S_REPLACE: // "REPLACE"
      case symbol_kind::S_RESTRICT: // "RESTRICT"
      case symbol_kind::S_RETURNING: // "RETURNING"
      case symbol_kind::S_ROLLBACK: // "ROLLBACK"
      case symbol_kind::S_ROWID: // "ROWID"
      case symbol_kind::S_ROWS: // "ROWS"
      case symbol_kind::S_SELECT: // "SELECT"
      case symbol_kind::S_SET: // "SET"
      case symbol_kind::S_STORED: // "STORED"
      case symbol_kind::S_STRICT: // "STRICT"
      case symbol_kind::S_TABLE: // "TABLE"
      case symbol_kind::S_TEMP: // "TEMP"
      case symbol_kind::S_TEMPORARY: // "TEMPORARY"
      case symbol_kind::S_THEN: // "THEN"
      case symbol_kind::S_TRUE: // "TRUE"
      case symbol_kind::S_UNBOUNDED: // "UNBOUNDED"
      case symbol_kind::S_UNIQUE: // "UNIQUE"
      case symbol_kind::S_UPDATE: // "UPDATE"
      case symbol_kind::S_USING: // "USING"
      case symbol_kind::S_VIRTUAL: // "VIRTUAL"
      case symbol_kind::S_WHEN: // "WHEN"
      case symbol_kind::S_WHERE: // "WHERE"
      case symbol_kind::S_WITHOUT: // "WITHOUT"
      case symbol_kind::S_IDENTIFIER: // "identifier"
      case symbol_kind::S_NUMERIC: // "numeric"
      case symbol_kind::S_STRINGLITERAL: // "string literal"
      case symbol_kind::S_QUOTEDLITERAL: // "quoted literal"
      case symbol_kind::S_BLOBLITERAL: // "blob literal"
      case symbol_kind::S_BINDPARAMETER: // "bind parameter"
      case symbol_kind::S_literalvalue: // literalvalue
      case symbol_kind::S_id: // id
      case symbol_kind::S_allowed_keywords_as_identifier: // allowed_keywords_as_identifier
      case symbol_kind::S_tableid: // tableid
      case symbol_kind::S_columnid: // columnid
      case symbol_kind::S_signednumber: // signednumber
      case symbol_kind::S_signednumber_or_numeric: // signednumber_or_numeric
      case symbol_kind::S_typename_namelist: // typename_namelist
      case symbol_kind::S_type_name: // type_name
      case symbol_kind::S_unary_expr: // unary_expr
      case symbol_kind::S_binary_expr: // binary_expr
      case symbol_kind::S_like_expr: // like_expr
      case symbol_kind::S_exprlist_expr: // exprlist_expr
      case symbol_kind::S_function_name: // function_name
      case symbol_kind::S_function_expr: // function_expr
      case symbol_kind::S_isnull_expr: // isnull_expr
      case symbol_kind::S_between_expr: // between_expr
      case symbol_kind::S_in_expr: // in_expr
      case symbol_kind::S_whenthenlist_expr: // whenthenlist_expr
      case symbol_kind::S_case_expr: // case_expr
      case symbol_kind::S_raise_expr: // raise_expr
      case symbol_kind::S_expr: // expr
      case symbol_kind::S_select_stmt: // select_stmt
      case symbol_kind::S_optional_sort_order: // optional_sort_order
      case symbol_kind::S_optional_where: // optional_where
      case symbol_kind::S_tableid_with_uninteresting_schema: // tableid_with_uninteresting_schema
      case symbol_kind::S_optional_exprlist_with_paren: // optional_exprlist_with_paren
      case symbol_kind::S_optional_conflictclause: // optional_conflictclause
      case symbol_kind::S_optional_typename: // optional_typename
      case symbol_kind::S_optional_storage_identifier: // optional_storage_identifier
      case symbol_kind::S_optional_constraintname: // optional_constraintname
      case symbol_kind::S_fk_clause_part: // fk_clause_part
      case symbol_kind::S_fk_clause_part_list: // fk_clause_part_list
      case symbol_kind::S_optional_fk_clause: // optional_fk_clause
        yylhs.value.emplace< std::string > ();
        break;

      default:
        break;
    }


      // Default location.
      {
        stack_type::slice range (yystack_, yylen);
        YYLLOC_DEFAULT (yylhs.location, range, yylen);
        yyerror_range[1].location = yylhs.location;
      }

      // Perform the reduction.
      YY_REDUCE_PRINT (yyn);
#if YY_EXCEPTIONS
      try
#endif // YY_EXCEPTIONS
        {
          switch (yyn)
            {
  case 4: // statement: createindex_stmt
#line 292 "sqlite3_parser.yy"
                                        { drv.result = yystack_[0].value.as < sqlb::IndexPtr > (); }
#line 1487 "sqlite3_parser.cpp"
    break;

  case 5: // statement: createvirtualtable_stmt
#line 293 "sqlite3_parser.yy"
                                        { drv.result = yystack_[0].value.as < sqlb::TablePtr > (); }
#line 1493 "sqlite3_parser.cpp"
    break;

  case 6: // statement: createtable_stmt
#line 294 "sqlite3_parser.yy"
                                        { drv.result = yystack_[0].value.as < sqlb::TablePtr > (); }
#line 1499 "sqlite3_parser.cpp"
    break;

  case 7: // literalvalue: "numeric"
#line 302 "sqlite3_parser.yy"
        { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1505 "sqlite3_parser.cpp"
    break;

  case 8: // literalvalue: "string literal"
#line 303 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1511 "sqlite3_parser.cpp"
    break;

  case 9: // literalvalue: "blob literal"
#line 304 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1517 "sqlite3_parser.cpp"
    break;

  case 10: // literalvalue: "NULL"
#line 305 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1523 "sqlite3_parser.cpp"
    break;

  case 11: // literalvalue: "TRUE"
#line 306 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1529 "sqlite3_parser.cpp"
    break;

  case 12: // literalvalue: "FALSE"
#line 307 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1535 "sqlite3_parser.cpp"
    break;

  case 13: // literalvalue: "CURRENT_TIME"
#line 308 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1541 "sqlite3_parser.cpp"
    break;

  case 14: // literalvalue: "CURRENT_DATE"
#line 309 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1547 "sqlite3_parser.cpp"
    break;

  case 15: // literalvalue: "CURRENT_TIMESTAMP"
#line 310 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1553 "sqlite3_parser.cpp"
    break;

  case 16: // id: "identifier"
#line 314 "sqlite3_parser.yy"
        { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1559 "sqlite3_parser.cpp"
    break;

  case 17: // id: "quoted literal"
#line 315 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1565 "sqlite3_parser.cpp"
    break;

  case 18: // allowed_keywords_as_identifier: "ABORT"
#line 320 "sqlite3_parser.yy"
        { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1571 "sqlite3_parser.cpp"
    break;

  case 19: // allowed_keywords_as_identifier: "ACTION"
#line 321 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1577 "sqlite3_parser.cpp"
    break;

  case 20: // allowed_keywords_as_identifier: "ALWAYS"
#line 322 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1583 "sqlite3_parser.cpp"
    break;

  case 21: // allowed_keywords_as_identifier: "ASC"
#line 323 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1589 "sqlite3_parser.cpp"
    break;

  case 22: // allowed_keywords_as_identifier: "CASCADE"
#line 324 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1595 "sqlite3_parser.cpp"
    break;

  case 23: // allowed_keywords_as_identifier: "CAST"
#line 325 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1601 "sqlite3_parser.cpp"
    break;

  case 24: // allowed_keywords_as_identifier: "CONFLICT"
#line 326 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1607 "sqlite3_parser.cpp"
    break;

  case 25: // allowed_keywords_as_identifier: "DEFERRED"
#line 327 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1613 "sqlite3_parser.cpp"
    break;

  case 26: // allowed_keywords_as_identifier: "DESC"
#line 328 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1619 "sqlite3_parser.cpp"
    break;

  case 27: // allowed_keywords_as_identifier: "END"
#line 329 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1625 "sqlite3_parser.cpp"
    break;

  case 28: // allowed_keywords_as_identifier: "FAIL"
#line 330 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1631 "sqlite3_parser.cpp"
    break;

  case 29: // allowed_keywords_as_identifier: "FILTER"
#line 331 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1637 "sqlite3_parser.cpp"
    break;

  case 30: // allowed_keywords_as_identifier: "FOLLOWING"
#line 332 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1643 "sqlite3_parser.cpp"
    break;

  case 31: // allowed_keywords_as_identifier: "GENERATED"
#line 333 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1649 "sqlite3_parser.cpp"
    break;

  case 32: // allowed_keywords_as_identifier: "GLOB"
#line 334 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1655 "sqlite3_parser.cpp"
    break;

  case 33: // allowed_keywords_as_identifier: "KEY"
#line 335 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1661 "sqlite3_parser.cpp"
    break;

  case 34: // allowed_keywords_as_identifier: "LIKE"
#line 336 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1667 "sqlite3_parser.cpp"
    break;

  case 35: // allowed_keywords_as_identifier: "IGNORE"
#line 337 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1673 "sqlite3_parser.cpp"
    break;

  case 36: // allowed_keywords_as_identifier: "INITIALLY"
#line 338 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1679 "sqlite3_parser.cpp"
    break;

  case 37: // allowed_keywords_as_identifier: "IMMEDIATE"
#line 339 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1685 "sqlite3_parser.cpp"
    break;

  case 38: // allowed_keywords_as_identifier: "MATCH"
#line 340 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1691 "sqlite3_parser.cpp"
    break;

  case 39: // allowed_keywords_as_identifier: "NO"
#line 341 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1697 "sqlite3_parser.cpp"
    break;

  case 40: // allowed_keywords_as_identifier: "OVER"
#line 342 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1703 "sqlite3_parser.cpp"
    break;

  case 41: // allowed_keywords_as_identifier: "PARTITION"
#line 343 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1709 "sqlite3_parser.cpp"
    break;

  case 42: // allowed_keywords_as_identifier: "PRECEDING"
#line 344 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1715 "sqlite3_parser.cpp"
    break;

  case 43: // allowed_keywords_as_identifier: "RAISE"
#line 345 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1721 "sqlite3_parser.cpp"
    break;

  case 44: // allowed_keywords_as_identifier: "RANGE"
#line 346 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1727 "sqlite3_parser.cpp"
    break;

  case 45: // allowed_keywords_as_identifier: "REGEXP"
#line 347 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1733 "sqlite3_parser.cpp"
    break;

  case 46: // allowed_keywords_as_identifier: "REPLACE"
#line 348 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1739 "sqlite3_parser.cpp"
    break;

  case 47: // allowed_keywords_as_identifier: "RESTRICT"
#line 349 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1745 "sqlite3_parser.cpp"
    break;

  case 48: // allowed_keywords_as_identifier: "RETURNING"
#line 350 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1751 "sqlite3_parser.cpp"
    break;

  case 49: // allowed_keywords_as_identifier: "ROLLBACK"
#line 351 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1757 "sqlite3_parser.cpp"
    break;

  case 50: // allowed_keywords_as_identifier: "ROWID"
#line 352 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1763 "sqlite3_parser.cpp"
    break;

  case 51: // allowed_keywords_as_identifier: "ROWS"
#line 353 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1769 "sqlite3_parser.cpp"
    break;

  case 52: // allowed_keywords_as_identifier: "STORED"
#line 354 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1775 "sqlite3_parser.cpp"
    break;

  case 53: // allowed_keywords_as_identifier: "STRICT"
#line 355 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1781 "sqlite3_parser.cpp"
    break;

  case 54: // allowed_keywords_as_identifier: "TEMPORARY"
#line 356 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1787 "sqlite3_parser.cpp"
    break;

  case 55: // allowed_keywords_as_identifier: "TEMP"
#line 357 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1793 "sqlite3_parser.cpp"
    break;

  case 56: // allowed_keywords_as_identifier: "UNBOUNDED"
#line 358 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1799 "sqlite3_parser.cpp"
    break;

  case 57: // allowed_keywords_as_identifier: "VIRTUAL"
#line 359 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1805 "sqlite3_parser.cpp"
    break;

  case 58: // allowed_keywords_as_identifier: "WITHOUT"
#line 360 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1811 "sqlite3_parser.cpp"
    break;

  case 59: // tableid: allowed_keywords_as_identifier
#line 364 "sqlite3_parser.yy"
        { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1817 "sqlite3_parser.cpp"
    break;

  case 60: // tableid: "CURRENT_TIME"
#line 365 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1823 "sqlite3_parser.cpp"
    break;

  case 61: // tableid: "CURRENT_DATE"
#line 366 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1829 "sqlite3_parser.cpp"
    break;

  case 62: // tableid: "CURRENT_TIMESTAMP"
#line 367 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1835 "sqlite3_parser.cpp"
    break;

  case 63: // tableid: id
#line 368 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1841 "sqlite3_parser.cpp"
    break;

  case 64: // tableid: "string literal"
#line 369 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = unquote_text(yystack_[0].value.as < std::string > (), '\''); }
#line 1847 "sqlite3_parser.cpp"
    break;

  case 65: // columnid: allowed_keywords_as_identifier
#line 373 "sqlite3_parser.yy"
        { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1853 "sqlite3_parser.cpp"
    break;

  case 66: // columnid: "CURRENT_TIME"
#line 374 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1859 "sqlite3_parser.cpp"
    break;

  case 67: // columnid: "CURRENT_DATE"
#line 375 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1865 "sqlite3_parser.cpp"
    break;

  case 68: // columnid: "CURRENT_TIMESTAMP"
#line 376 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1871 "sqlite3_parser.cpp"
    break;

  case 69: // columnid: "IF"
#line 377 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1877 "sqlite3_parser.cpp"
    break;

  case 70: // columnid: id
#line 378 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1883 "sqlite3_parser.cpp"
    break;

  case 71: // columnid: "string literal"
#line 379 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = unquote_text(yystack_[0].value.as < std::string > (), '\''); }
#line 1889 "sqlite3_parser.cpp"
    break;

  case 72: // signednumber: "+" "numeric"
#line 383 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = "+" + yystack_[0].value.as < std::string > (); }
#line 1895 "sqlite3_parser.cpp"
    break;

  case 73: // signednumber: "-" "numeric"
#line 384 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = "-" + yystack_[0].value.as < std::string > (); }
#line 1901 "sqlite3_parser.cpp"
    break;

  case 74: // signednumber_or_numeric: signednumber
#line 388 "sqlite3_parser.yy"
        { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1907 "sqlite3_parser.cpp"
    break;

  case 75: // signednumber_or_numeric: "numeric"
#line 389 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1913 "sqlite3_parser.cpp"
    break;

  case 76: // typename_namelist: tableid
#line 393 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1919 "sqlite3_parser.cpp"
    break;

  case 77: // typename_namelist: typename_namelist tableid
#line 394 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 1925 "sqlite3_parser.cpp"
    break;

  case 78: // type_name: typename_namelist
#line 398 "sqlite3_parser.yy"
                                                                                        { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 1931 "sqlite3_parser.cpp"
    break;

  case 79: // type_name: typename_namelist "(" signednumber_or_numeric ")"
#line 399 "sqlite3_parser.yy"
                                                                                        { yylhs.value.as < std::string > () = yystack_[3].value.as < std::string > () + "(" + yystack_[1].value.as < std::string > () + ")"; }
#line 1937 "sqlite3_parser.cpp"
    break;

  case 80: // type_name: typename_namelist "(" signednumber_or_numeric "," signednumber_or_numeric ")"
#line 400 "sqlite3_parser.yy"
                                                                                        { yylhs.value.as < std::string > () = yystack_[5].value.as < std::string > () + "(" + yystack_[3].value.as < std::string > () + ", " + yystack_[1].value.as < std::string > () + ")"; }
#line 1943 "sqlite3_parser.cpp"
    break;

  case 81: // unary_expr: "-" expr
#line 404 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = (yystack_[0].value.as < std::string > ().front() == '-' ? "- " : "-") + yystack_[0].value.as < std::string > (); }
#line 1949 "sqlite3_parser.cpp"
    break;

  case 82: // unary_expr: "+" expr
#line 405 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = "+" + yystack_[0].value.as < std::string > (); }
#line 1955 "sqlite3_parser.cpp"
    break;

  case 83: // unary_expr: "~" expr
#line 406 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = "~" + yystack_[0].value.as < std::string > (); }
#line 1961 "sqlite3_parser.cpp"
    break;

  case 84: // unary_expr: "NOT" expr
#line 407 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = "NOT " + yystack_[0].value.as < std::string > (); }
#line 1967 "sqlite3_parser.cpp"
    break;

  case 85: // binary_expr: expr "||" expr
#line 411 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " || " + yystack_[0].value.as < std::string > (); }
#line 1973 "sqlite3_parser.cpp"
    break;

  case 86: // binary_expr: expr "->" expr
#line 412 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " -> " + yystack_[0].value.as < std::string > (); }
#line 1979 "sqlite3_parser.cpp"
    break;

  case 87: // binary_expr: expr "->>" expr
#line 413 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " ->> " + yystack_[0].value.as < std::string > (); }
#line 1985 "sqlite3_parser.cpp"
    break;

  case 88: // binary_expr: expr "*" expr
#line 414 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " * " + yystack_[0].value.as < std::string > (); }
#line 1991 "sqlite3_parser.cpp"
    break;

  case 89: // binary_expr: expr "/" expr
#line 415 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " / " + yystack_[0].value.as < std::string > (); }
#line 1997 "sqlite3_parser.cpp"
    break;

  case 90: // binary_expr: expr "%" expr
#line 416 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " % " + yystack_[0].value.as < std::string > (); }
#line 2003 "sqlite3_parser.cpp"
    break;

  case 91: // binary_expr: expr "+" expr
#line 417 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " + " + yystack_[0].value.as < std::string > (); }
#line 2009 "sqlite3_parser.cpp"
    break;

  case 92: // binary_expr: expr "-" expr
#line 418 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " - " + yystack_[0].value.as < std::string > (); }
#line 2015 "sqlite3_parser.cpp"
    break;

  case 93: // binary_expr: expr "<<" expr
#line 419 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " << " + yystack_[0].value.as < std::string > (); }
#line 2021 "sqlite3_parser.cpp"
    break;

  case 94: // binary_expr: expr ">>" expr
#line 420 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " >> " + yystack_[0].value.as < std::string > (); }
#line 2027 "sqlite3_parser.cpp"
    break;

  case 95: // binary_expr: expr "&" expr
#line 421 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " & " + yystack_[0].value.as < std::string > (); }
#line 2033 "sqlite3_parser.cpp"
    break;

  case 96: // binary_expr: expr "|" expr
#line 422 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " | " + yystack_[0].value.as < std::string > (); }
#line 2039 "sqlite3_parser.cpp"
    break;

  case 97: // binary_expr: expr "<" expr
#line 423 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " < " + yystack_[0].value.as < std::string > (); }
#line 2045 "sqlite3_parser.cpp"
    break;

  case 98: // binary_expr: expr "<=" expr
#line 424 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " <= " + yystack_[0].value.as < std::string > (); }
#line 2051 "sqlite3_parser.cpp"
    break;

  case 99: // binary_expr: expr ">" expr
#line 425 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " > " + yystack_[0].value.as < std::string > (); }
#line 2057 "sqlite3_parser.cpp"
    break;

  case 100: // binary_expr: expr ">=" expr
#line 426 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " >= " + yystack_[0].value.as < std::string > (); }
#line 2063 "sqlite3_parser.cpp"
    break;

  case 101: // binary_expr: expr "=" expr
#line 427 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " = " + yystack_[0].value.as < std::string > (); }
#line 2069 "sqlite3_parser.cpp"
    break;

  case 102: // binary_expr: expr "==" expr
#line 428 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " == " + yystack_[0].value.as < std::string > (); }
#line 2075 "sqlite3_parser.cpp"
    break;

  case 103: // binary_expr: expr "!=" expr
#line 429 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " != " + yystack_[0].value.as < std::string > (); }
#line 2081 "sqlite3_parser.cpp"
    break;

  case 104: // binary_expr: expr "<>" expr
#line 430 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " <> " + yystack_[0].value.as < std::string > (); }
#line 2087 "sqlite3_parser.cpp"
    break;

  case 105: // binary_expr: expr "IS" expr
#line 431 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " IS " + yystack_[0].value.as < std::string > (); }
#line 2093 "sqlite3_parser.cpp"
    break;

  case 106: // binary_expr: expr "IS" "DISTINCT" "FROM" expr
#line 432 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[4].value.as < std::string > () + " IS DISTINCT FROM " + yystack_[0].value.as < std::string > (); }
#line 2099 "sqlite3_parser.cpp"
    break;

  case 107: // binary_expr: expr "IS" "NOT" "DISTINCT" "FROM" expr
#line 433 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[5].value.as < std::string > () + " IS NOT DISTINCT FROM " + yystack_[0].value.as < std::string > (); }
#line 2105 "sqlite3_parser.cpp"
    break;

  case 108: // binary_expr: expr "AND" expr
#line 434 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " AND " + yystack_[0].value.as < std::string > (); }
#line 2111 "sqlite3_parser.cpp"
    break;

  case 109: // binary_expr: expr "OR" expr
#line 435 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " OR " + yystack_[0].value.as < std::string > (); }
#line 2117 "sqlite3_parser.cpp"
    break;

  case 110: // like_expr: expr "LIKE" expr
#line 439 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " LIKE " + yystack_[0].value.as < std::string > (); }
#line 2123 "sqlite3_parser.cpp"
    break;

  case 111: // like_expr: expr "GLOB" expr
#line 440 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " GLOB " + yystack_[0].value.as < std::string > (); }
#line 2129 "sqlite3_parser.cpp"
    break;

  case 112: // like_expr: expr "MATCH" expr
#line 441 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " MATCH " + yystack_[0].value.as < std::string > (); }
#line 2135 "sqlite3_parser.cpp"
    break;

  case 113: // like_expr: expr "REGEXP" expr
#line 442 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " REGEXP " + yystack_[0].value.as < std::string > (); }
#line 2141 "sqlite3_parser.cpp"
    break;

  case 114: // like_expr: expr "NOT" "LIKE" expr
#line 443 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[3].value.as < std::string > () + " NOT LIKE " + yystack_[0].value.as < std::string > (); }
#line 2147 "sqlite3_parser.cpp"
    break;

  case 115: // like_expr: expr "NOT" "GLOB" expr
#line 444 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[3].value.as < std::string > () + " NOT GLOB " + yystack_[0].value.as < std::string > (); }
#line 2153 "sqlite3_parser.cpp"
    break;

  case 116: // like_expr: expr "NOT" "MATCH" expr
#line 445 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[3].value.as < std::string > () + " NOT MATCH " + yystack_[0].value.as < std::string > (); }
#line 2159 "sqlite3_parser.cpp"
    break;

  case 117: // like_expr: expr "NOT" "REGEXP" expr
#line 446 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[3].value.as < std::string > () + " NOT REGEXP " + yystack_[0].value.as < std::string > (); }
#line 2165 "sqlite3_parser.cpp"
    break;

  case 118: // like_expr: expr "LIKE" expr "ESCAPE" expr
#line 447 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[4].value.as < std::string > () + " LIKE " + yystack_[2].value.as < std::string > () + " ESCAPE " + yystack_[0].value.as < std::string > (); }
#line 2171 "sqlite3_parser.cpp"
    break;

  case 119: // like_expr: expr "GLOB" expr "ESCAPE" expr
#line 448 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[4].value.as < std::string > () + " GLOB " + yystack_[2].value.as < std::string > () + " ESCAPE " + yystack_[0].value.as < std::string > (); }
#line 2177 "sqlite3_parser.cpp"
    break;

  case 120: // like_expr: expr "MATCH" expr "ESCAPE" expr
#line 449 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[4].value.as < std::string > () + " MATCH " + yystack_[2].value.as < std::string > () + " ESCAPE " + yystack_[0].value.as < std::string > (); }
#line 2183 "sqlite3_parser.cpp"
    break;

  case 121: // like_expr: expr "REGEXP" expr "ESCAPE" expr
#line 450 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[4].value.as < std::string > () + " REGEXP " + yystack_[2].value.as < std::string > () + " ESCAPE " + yystack_[0].value.as < std::string > (); }
#line 2189 "sqlite3_parser.cpp"
    break;

  case 122: // like_expr: expr "NOT" "LIKE" expr "ESCAPE" expr
#line 451 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[5].value.as < std::string > () + " NOT LIKE " + yystack_[2].value.as < std::string > () + " ESCAPE " + yystack_[0].value.as < std::string > (); }
#line 2195 "sqlite3_parser.cpp"
    break;

  case 123: // like_expr: expr "NOT" "GLOB" expr "ESCAPE" expr
#line 452 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[5].value.as < std::string > () + " NOT GLOB " + yystack_[2].value.as < std::string > () + " ESCAPE " + yystack_[0].value.as < std::string > (); }
#line 2201 "sqlite3_parser.cpp"
    break;

  case 124: // like_expr: expr "NOT" "MATCH" expr "ESCAPE" expr
#line 453 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[5].value.as < std::string > () + " NOT MATCH " + yystack_[2].value.as < std::string > () + " ESCAPE " + yystack_[0].value.as < std::string > (); }
#line 2207 "sqlite3_parser.cpp"
    break;

  case 125: // like_expr: expr "NOT" "REGEXP" expr "ESCAPE" expr
#line 454 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[5].value.as < std::string > () + " NOT REGEXP " + yystack_[2].value.as < std::string > () + " ESCAPE " + yystack_[0].value.as < std::string > (); }
#line 2213 "sqlite3_parser.cpp"
    break;

  case 126: // exprlist_expr: expr
#line 458 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2219 "sqlite3_parser.cpp"
    break;

  case 127: // exprlist_expr: exprlist_expr "," expr
#line 459 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + ", " + yystack_[0].value.as < std::string > (); }
#line 2225 "sqlite3_parser.cpp"
    break;

  case 128: // function_name: id
#line 463 "sqlite3_parser.yy"
        { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2231 "sqlite3_parser.cpp"
    break;

  case 129: // function_name: "GLOB"
#line 465 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2237 "sqlite3_parser.cpp"
    break;

  case 130: // function_name: "IF"
#line 466 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2243 "sqlite3_parser.cpp"
    break;

  case 131: // function_name: "LIKE"
#line 467 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2249 "sqlite3_parser.cpp"
    break;

  case 132: // function_name: "MATCH"
#line 468 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2255 "sqlite3_parser.cpp"
    break;

  case 133: // function_name: "REGEXP"
#line 469 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2261 "sqlite3_parser.cpp"
    break;

  case 134: // function_name: "REPLACE"
#line 470 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2267 "sqlite3_parser.cpp"
    break;

  case 135: // function_expr: function_name "(" exprlist_expr ")"
#line 474 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[3].value.as < std::string > () + "(" + yystack_[1].value.as < std::string > () + ")"; }
#line 2273 "sqlite3_parser.cpp"
    break;

  case 136: // function_expr: function_name "(" "DISTINCT" exprlist_expr ")"
#line 475 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[4].value.as < std::string > () + "(DISTINCT " + yystack_[1].value.as < std::string > () + ")"; }
#line 2279 "sqlite3_parser.cpp"
    break;

  case 137: // function_expr: function_name "(" ")"
#line 476 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + "()"; }
#line 2285 "sqlite3_parser.cpp"
    break;

  case 138: // function_expr: function_name "(" "*" ")"
#line 477 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[3].value.as < std::string > () + "(*)"; }
#line 2291 "sqlite3_parser.cpp"
    break;

  case 139: // isnull_expr: expr "ISNULL"
#line 481 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = yystack_[1].value.as < std::string > () + " ISNULL"; }
#line 2297 "sqlite3_parser.cpp"
    break;

  case 140: // isnull_expr: expr "NOTNULL"
#line 482 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = yystack_[1].value.as < std::string > () + " NOTNULL"; }
#line 2303 "sqlite3_parser.cpp"
    break;

  case 141: // isnull_expr: expr "NOT" "NULL"
#line 483 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " NOT NULL"; }
#line 2309 "sqlite3_parser.cpp"
    break;

  case 142: // between_expr: expr "BETWEEN" expr "AND BETWEEN" expr
#line 487 "sqlite3_parser.yy"
                                                                { yylhs.value.as < std::string > () = yystack_[4].value.as < std::string > () + " BETWEEN " + yystack_[2].value.as < std::string > () + " AND " + yystack_[0].value.as < std::string > (); }
#line 2315 "sqlite3_parser.cpp"
    break;

  case 143: // between_expr: expr "NOT" "BETWEEN" expr "AND BETWEEN" expr
#line 488 "sqlite3_parser.yy"
                                                                { yylhs.value.as < std::string > () = yystack_[5].value.as < std::string > () + " NOT BETWEEN " + yystack_[2].value.as < std::string > () + " AND " + yystack_[0].value.as < std::string > (); }
#line 2321 "sqlite3_parser.cpp"
    break;

  case 144: // in_expr: expr "IN" "(" ")"
#line 492 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[3].value.as < std::string > () + " IN ()"; }
#line 2327 "sqlite3_parser.cpp"
    break;

  case 145: // in_expr: expr "IN" "(" select_stmt ")"
#line 493 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[4].value.as < std::string > () + " IN (" + yystack_[1].value.as < std::string > () + ")"; }
#line 2333 "sqlite3_parser.cpp"
    break;

  case 146: // in_expr: expr "IN" "(" exprlist_expr ")"
#line 494 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[4].value.as < std::string > () + " IN (" + yystack_[1].value.as < std::string > () + ")"; }
#line 2339 "sqlite3_parser.cpp"
    break;

  case 147: // in_expr: expr "IN" id "." tableid
#line 495 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[4].value.as < std::string > () + " IN " + sqlb::escapeIdentifier(yystack_[2].value.as < std::string > ()) + "." + sqlb::escapeIdentifier(yystack_[0].value.as < std::string > ()); }
#line 2345 "sqlite3_parser.cpp"
    break;

  case 148: // in_expr: expr "IN" tableid
#line 496 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " IN " + sqlb::escapeIdentifier(yystack_[0].value.as < std::string > ()); }
#line 2351 "sqlite3_parser.cpp"
    break;

  case 149: // in_expr: expr "IN" id "." id "(" ")"
#line 497 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[6].value.as < std::string > () + " IN " + sqlb::escapeIdentifier(yystack_[4].value.as < std::string > ()) + "." + yystack_[2].value.as < std::string > () + "()"; }
#line 2357 "sqlite3_parser.cpp"
    break;

  case 150: // in_expr: expr "IN" id "." id "(" exprlist_expr ")"
#line 498 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[7].value.as < std::string > () + " IN " + sqlb::escapeIdentifier(yystack_[5].value.as < std::string > ()) + "." + yystack_[3].value.as < std::string > () + "(" + yystack_[1].value.as < std::string > () + ")"; }
#line 2363 "sqlite3_parser.cpp"
    break;

  case 151: // in_expr: expr "IN" id "(" exprlist_expr ")"
#line 499 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[5].value.as < std::string > () + " IN " + yystack_[3].value.as < std::string > () + "(" + yystack_[1].value.as < std::string > () + ")"; }
#line 2369 "sqlite3_parser.cpp"
    break;

  case 152: // in_expr: expr "NOT" "IN" "(" ")"
#line 500 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[4].value.as < std::string > () + " NOT IN ()"; }
#line 2375 "sqlite3_parser.cpp"
    break;

  case 153: // in_expr: expr "NOT" "IN" "(" select_stmt ")"
#line 501 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[5].value.as < std::string > () + " NOT IN (" + yystack_[1].value.as < std::string > () + ")"; }
#line 2381 "sqlite3_parser.cpp"
    break;

  case 154: // in_expr: expr "NOT" "IN" "(" exprlist_expr ")"
#line 502 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[5].value.as < std::string > () + " NOT IN (" + yystack_[1].value.as < std::string > () + ")"; }
#line 2387 "sqlite3_parser.cpp"
    break;

  case 155: // in_expr: expr "NOT" "IN" id "." tableid
#line 503 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[5].value.as < std::string > () + " NOT IN " + sqlb::escapeIdentifier(yystack_[2].value.as < std::string > ()) + "." + sqlb::escapeIdentifier(yystack_[0].value.as < std::string > ()); }
#line 2393 "sqlite3_parser.cpp"
    break;

  case 156: // in_expr: expr "NOT" "IN" tableid
#line 504 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[3].value.as < std::string > () + " NOT IN " + sqlb::escapeIdentifier(yystack_[0].value.as < std::string > ()); }
#line 2399 "sqlite3_parser.cpp"
    break;

  case 157: // in_expr: expr "NOT" "IN" id "." id "(" ")"
#line 505 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[7].value.as < std::string > () + " NOT IN " + sqlb::escapeIdentifier(yystack_[4].value.as < std::string > ()) + "." + yystack_[2].value.as < std::string > () + "()"; }
#line 2405 "sqlite3_parser.cpp"
    break;

  case 158: // in_expr: expr "NOT" "IN" id "." id "(" exprlist_expr ")"
#line 506 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[8].value.as < std::string > () + " NOT IN " + sqlb::escapeIdentifier(yystack_[5].value.as < std::string > ()) + "." + yystack_[3].value.as < std::string > () + "(" + yystack_[1].value.as < std::string > () + ")"; }
#line 2411 "sqlite3_parser.cpp"
    break;

  case 159: // in_expr: expr "NOT" "IN" id "(" exprlist_expr ")"
#line 507 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[6].value.as < std::string > () + " NOT IN " + yystack_[3].value.as < std::string > () + "(" + yystack_[1].value.as < std::string > () + ")"; }
#line 2417 "sqlite3_parser.cpp"
    break;

  case 160: // whenthenlist_expr: "WHEN" expr "THEN" expr
#line 511 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = "WHEN " + yystack_[2].value.as < std::string > () + " THEN " + yystack_[0].value.as < std::string > (); }
#line 2423 "sqlite3_parser.cpp"
    break;

  case 161: // whenthenlist_expr: whenthenlist_expr "WHEN" expr "THEN" expr
#line 512 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[4].value.as < std::string > () + " WHEN " + yystack_[2].value.as < std::string > () + " THEN " + yystack_[0].value.as < std::string > (); }
#line 2429 "sqlite3_parser.cpp"
    break;

  case 162: // case_expr: "CASE" expr whenthenlist_expr "ELSE" expr "END"
#line 516 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = "CASE " + yystack_[4].value.as < std::string > () + " " + yystack_[3].value.as < std::string > () + " ELSE " + yystack_[1].value.as < std::string > () + " END"; }
#line 2435 "sqlite3_parser.cpp"
    break;

  case 163: // case_expr: "CASE" expr whenthenlist_expr "END"
#line 517 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = "CASE " + yystack_[2].value.as < std::string > () + " " + yystack_[1].value.as < std::string > () + " END"; }
#line 2441 "sqlite3_parser.cpp"
    break;

  case 164: // case_expr: "CASE" whenthenlist_expr "ELSE" expr "END"
#line 518 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = "CASE " + yystack_[3].value.as < std::string > () + " ELSE " + yystack_[1].value.as < std::string > () + " END"; }
#line 2447 "sqlite3_parser.cpp"
    break;

  case 165: // case_expr: "CASE" whenthenlist_expr "END"
#line 519 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = "CASE " + yystack_[1].value.as < std::string > () + " END"; }
#line 2453 "sqlite3_parser.cpp"
    break;

  case 166: // raise_expr: "RAISE" "(" "IGNORE" ")"
#line 523 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = "RAISE(IGNORE)"; }
#line 2459 "sqlite3_parser.cpp"
    break;

  case 167: // raise_expr: "RAISE" "(" "ROLLBACK" "," "string literal" ")"
#line 524 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = "RAISE(ROLLBACK, " + yystack_[1].value.as < std::string > () + ")"; }
#line 2465 "sqlite3_parser.cpp"
    break;

  case 168: // raise_expr: "RAISE" "(" "ABORT" "," "string literal" ")"
#line 525 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = "RAISE(ABORT, " + yystack_[1].value.as < std::string > () + ")"; }
#line 2471 "sqlite3_parser.cpp"
    break;

  case 169: // raise_expr: "RAISE" "(" "FAIL" "," "string literal" ")"
#line 526 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = "RAISE(FAIL, " + yystack_[1].value.as < std::string > () + ")"; }
#line 2477 "sqlite3_parser.cpp"
    break;

  case 170: // expr: literalvalue
#line 530 "sqlite3_parser.yy"
        { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2483 "sqlite3_parser.cpp"
    break;

  case 171: // expr: allowed_keywords_as_identifier
#line 531 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = sqlb::escapeIdentifier(yystack_[0].value.as < std::string > ()); }
#line 2489 "sqlite3_parser.cpp"
    break;

  case 172: // expr: "bind parameter"
#line 532 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2495 "sqlite3_parser.cpp"
    break;

  case 173: // expr: id "." id "." id
#line 533 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = sqlb::escapeIdentifier(yystack_[4].value.as < std::string > ()) + "." + sqlb::escapeIdentifier(yystack_[2].value.as < std::string > ()) + "." + sqlb::escapeIdentifier(yystack_[0].value.as < std::string > ()); }
#line 2501 "sqlite3_parser.cpp"
    break;

  case 174: // expr: id "." id
#line 534 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = sqlb::escapeIdentifier(yystack_[2].value.as < std::string > ()) + "." + sqlb::escapeIdentifier(yystack_[0].value.as < std::string > ()); }
#line 2507 "sqlite3_parser.cpp"
    break;

  case 175: // expr: id
#line 535 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = sqlb::escapeIdentifier(yystack_[0].value.as < std::string > ()); }
#line 2513 "sqlite3_parser.cpp"
    break;

  case 176: // expr: unary_expr
#line 536 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2519 "sqlite3_parser.cpp"
    break;

  case 177: // expr: binary_expr
#line 537 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2525 "sqlite3_parser.cpp"
    break;

  case 178: // expr: function_expr
#line 538 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2531 "sqlite3_parser.cpp"
    break;

  case 179: // expr: "(" exprlist_expr ")"
#line 539 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = "(" + yystack_[1].value.as < std::string > () + ")"; }
#line 2537 "sqlite3_parser.cpp"
    break;

  case 180: // expr: "CAST" "(" expr "AS" type_name ")"
#line 540 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = "CAST(" + yystack_[3].value.as < std::string > () + " AS " + yystack_[1].value.as < std::string > () + ")"; }
#line 2543 "sqlite3_parser.cpp"
    break;

  case 181: // expr: expr "COLLATE" id
#line 541 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " COLLATE " + yystack_[0].value.as < std::string > (); }
#line 2549 "sqlite3_parser.cpp"
    break;

  case 182: // expr: like_expr
#line 542 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2555 "sqlite3_parser.cpp"
    break;

  case 183: // expr: isnull_expr
#line 543 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2561 "sqlite3_parser.cpp"
    break;

  case 184: // expr: between_expr
#line 544 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2567 "sqlite3_parser.cpp"
    break;

  case 185: // expr: in_expr
#line 545 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2573 "sqlite3_parser.cpp"
    break;

  case 186: // expr: case_expr
#line 546 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2579 "sqlite3_parser.cpp"
    break;

  case 187: // expr: raise_expr
#line 547 "sqlite3_parser.yy"
          { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2585 "sqlite3_parser.cpp"
    break;

  case 188: // select_stmt: "SELECT"
#line 556 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = "SELECT"; }
#line 2591 "sqlite3_parser.cpp"
    break;

  case 189: // optional_if_not_exists: %empty
#line 564 "sqlite3_parser.yy"
                                                { yylhs.value.as < bool > () = false; }
#line 2597 "sqlite3_parser.cpp"
    break;

  case 190: // optional_if_not_exists: "IF" "NOT" "EXISTS"
#line 565 "sqlite3_parser.yy"
                                                { yylhs.value.as < bool > () = true; }
#line 2603 "sqlite3_parser.cpp"
    break;

  case 191: // optional_sort_order: %empty
#line 569 "sqlite3_parser.yy"
                                                { }
#line 2609 "sqlite3_parser.cpp"
    break;

  case 192: // optional_sort_order: "ASC"
#line 570 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = "ASC"; }
#line 2615 "sqlite3_parser.cpp"
    break;

  case 193: // optional_sort_order: "DESC"
#line 571 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = "DESC"; }
#line 2621 "sqlite3_parser.cpp"
    break;

  case 194: // optional_unique: %empty
#line 579 "sqlite3_parser.yy"
                                                { yylhs.value.as < bool > () = false; }
#line 2627 "sqlite3_parser.cpp"
    break;

  case 195: // optional_unique: "UNIQUE"
#line 580 "sqlite3_parser.yy"
                                                { yylhs.value.as < bool > () = true; }
#line 2633 "sqlite3_parser.cpp"
    break;

  case 196: // optional_where: %empty
#line 584 "sqlite3_parser.yy"
                                                { }
#line 2639 "sqlite3_parser.cpp"
    break;

  case 197: // optional_where: "WHERE" expr
#line 585 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2645 "sqlite3_parser.cpp"
    break;

  case 198: // tableid_with_uninteresting_schema: id "." tableid
#line 589 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2651 "sqlite3_parser.cpp"
    break;

  case 199: // tableid_with_uninteresting_schema: "TEMP" "." tableid
#line 590 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2657 "sqlite3_parser.cpp"
    break;

  case 200: // tableid_with_uninteresting_schema: tableid
#line 591 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2663 "sqlite3_parser.cpp"
    break;

  case 201: // indexed_column: expr optional_sort_order
#line 595 "sqlite3_parser.yy"
                                                {
							// If the expression is only one column name and nothing else, treat it as a column name; otherwise as an expression.
							char quote = getIdentifierQuoteChar();
							if((quote == '[' && std::count(yystack_[1].value.as < std::string > ().begin(), yystack_[1].value.as < std::string > ().end(), quote) == 1 && yystack_[1].value.as < std::string > ().front() == '[' && yystack_[1].value.as < std::string > ().back() == ']') ||
								(quote != '[' && std::count(yystack_[1].value.as < std::string > ().begin(), yystack_[1].value.as < std::string > ().end(), quote) == 2 && yystack_[1].value.as < std::string > ().front() == quote && yystack_[1].value.as < std::string > ().back() == quote))
							{
								yylhs.value.as < sqlb::IndexedColumn > () = sqlb::IndexedColumn(unquote_text(yystack_[1].value.as < std::string > (), quote), false, yystack_[0].value.as < std::string > ());
							} else if(std::count(yystack_[1].value.as < std::string > ().begin(), yystack_[1].value.as < std::string > ().end(), '\'') == 2 && yystack_[1].value.as < std::string > ().front() == '\'' && yystack_[1].value.as < std::string > ().back() == '\'') {
								// Also remove single quotes when this actually is a string literal but looks like a columnid
								yylhs.value.as < sqlb::IndexedColumn > () = sqlb::IndexedColumn(unquote_text(yystack_[1].value.as < std::string > (), '\''), false, yystack_[0].value.as < std::string > ());
							} else {
								yylhs.value.as < sqlb::IndexedColumn > () = sqlb::IndexedColumn(yystack_[1].value.as < std::string > (), true, yystack_[0].value.as < std::string > ());
							}
						}
#line 2682 "sqlite3_parser.cpp"
    break;

  case 202: // indexed_column_list: indexed_column
#line 612 "sqlite3_parser.yy"
                                                        { yylhs.value.as < sqlb::IndexedColumnVector > () = sqlb::IndexedColumnVector(1, yystack_[0].value.as < sqlb::IndexedColumn > ()); }
#line 2688 "sqlite3_parser.cpp"
    break;

  case 203: // indexed_column_list: indexed_column_list "," indexed_column
#line 613 "sqlite3_parser.yy"
                                                        { yylhs.value.as < sqlb::IndexedColumnVector > () = yystack_[2].value.as < sqlb::IndexedColumnVector > (); yylhs.value.as < sqlb::IndexedColumnVector > ().push_back(yystack_[0].value.as < sqlb::IndexedColumn > ()); }
#line 2694 "sqlite3_parser.cpp"
    break;

  case 204: // createindex_stmt: "CREATE" optional_unique "INDEX" optional_if_not_exists tableid_with_uninteresting_schema "ON" tableid "(" indexed_column_list ")" optional_where
#line 617 "sqlite3_parser.yy"
                                                                                                                                                                {
													yylhs.value.as < sqlb::IndexPtr > () = std::make_shared<sqlb::Index>(yystack_[6].value.as < std::string > ());
													yylhs.value.as < sqlb::IndexPtr > ()->setTable(yystack_[4].value.as < std::string > ());
													yylhs.value.as < sqlb::IndexPtr > ()->setUnique(yystack_[9].value.as < bool > ());
													yylhs.value.as < sqlb::IndexPtr > ()->setWhereExpr(yystack_[0].value.as < std::string > ());
													yylhs.value.as < sqlb::IndexPtr > ()->fields = yystack_[2].value.as < sqlb::IndexedColumnVector > ();
													yylhs.value.as < sqlb::IndexPtr > ()->setFullyParsed(true);
												}
#line 2707 "sqlite3_parser.cpp"
    break;

  case 205: // optional_exprlist_with_paren: %empty
#line 632 "sqlite3_parser.yy"
                                                { }
#line 2713 "sqlite3_parser.cpp"
    break;

  case 206: // optional_exprlist_with_paren: "(" ")"
#line 633 "sqlite3_parser.yy"
                                                { }
#line 2719 "sqlite3_parser.cpp"
    break;

  case 207: // optional_exprlist_with_paren: "(" exprlist_expr ")"
#line 634 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = yystack_[1].value.as < std::string > (); }
#line 2725 "sqlite3_parser.cpp"
    break;

  case 208: // createvirtualtable_stmt: "CREATE" "VIRTUAL" "TABLE" optional_if_not_exists tableid_with_uninteresting_schema "USING" id optional_exprlist_with_paren
#line 638 "sqlite3_parser.yy"
                                                                                                                                {
													yylhs.value.as < sqlb::TablePtr > () = std::make_shared<sqlb::Table>(yystack_[3].value.as < std::string > ());
													yylhs.value.as < sqlb::TablePtr > ()->setVirtualUsing(yystack_[1].value.as < std::string > ());
													yylhs.value.as < sqlb::TablePtr > ()->setFullyParsed(false);
												}
#line 2735 "sqlite3_parser.cpp"
    break;

  case 209: // optional_temporary: %empty
#line 650 "sqlite3_parser.yy"
                                                        { yylhs.value.as < bool > () = false; }
#line 2741 "sqlite3_parser.cpp"
    break;

  case 210: // optional_temporary: "TEMP"
#line 651 "sqlite3_parser.yy"
                                                        { yylhs.value.as < bool > () = true; }
#line 2747 "sqlite3_parser.cpp"
    break;

  case 211: // optional_temporary: "TEMPORARY"
#line 652 "sqlite3_parser.yy"
                                                        { yylhs.value.as < bool > () = true; }
#line 2753 "sqlite3_parser.cpp"
    break;

  case 212: // tableoption: "WITHOUT" "ROWID"
#line 656 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::bitset<sqlb::Table::NumOptions> > ().set(sqlb::Table::WithoutRowid, true); }
#line 2759 "sqlite3_parser.cpp"
    break;

  case 213: // tableoption: "STRICT"
#line 657 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::bitset<sqlb::Table::NumOptions> > ().set(sqlb::Table::Strict, true); }
#line 2765 "sqlite3_parser.cpp"
    break;

  case 214: // tableoptions_list: tableoption
#line 661 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::bitset<sqlb::Table::NumOptions> > () = yystack_[0].value.as < std::bitset<sqlb::Table::NumOptions> > (); }
#line 2771 "sqlite3_parser.cpp"
    break;

  case 215: // tableoptions_list: tableoptions_list "," tableoption
#line 662 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::bitset<sqlb::Table::NumOptions> > () = yystack_[2].value.as < std::bitset<sqlb::Table::NumOptions> > () | yystack_[0].value.as < std::bitset<sqlb::Table::NumOptions> > (); }
#line 2777 "sqlite3_parser.cpp"
    break;

  case 216: // tableoptions_list: tableoptions_list tableoption
#line 663 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::bitset<sqlb::Table::NumOptions> > () = yystack_[1].value.as < std::bitset<sqlb::Table::NumOptions> > () | yystack_[0].value.as < std::bitset<sqlb::Table::NumOptions> > (); }
#line 2783 "sqlite3_parser.cpp"
    break;

  case 217: // optional_tableoptions_list: %empty
#line 667 "sqlite3_parser.yy"
                                                        { }
#line 2789 "sqlite3_parser.cpp"
    break;

  case 218: // optional_tableoptions_list: tableoptions_list
#line 668 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::bitset<sqlb::Table::NumOptions> > () = yystack_[0].value.as < std::bitset<sqlb::Table::NumOptions> > (); }
#line 2795 "sqlite3_parser.cpp"
    break;

  case 219: // optional_conflictclause: %empty
#line 672 "sqlite3_parser.yy"
                                                        { }
#line 2801 "sqlite3_parser.cpp"
    break;

  case 220: // optional_conflictclause: "ON" "CONFLICT" "ROLLBACK"
#line 673 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2807 "sqlite3_parser.cpp"
    break;

  case 221: // optional_conflictclause: "ON" "CONFLICT" "ABORT"
#line 674 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2813 "sqlite3_parser.cpp"
    break;

  case 222: // optional_conflictclause: "ON" "CONFLICT" "FAIL"
#line 675 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2819 "sqlite3_parser.cpp"
    break;

  case 223: // optional_conflictclause: "ON" "CONFLICT" "IGNORE"
#line 676 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2825 "sqlite3_parser.cpp"
    break;

  case 224: // optional_conflictclause: "ON" "CONFLICT" "REPLACE"
#line 677 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2831 "sqlite3_parser.cpp"
    break;

  case 225: // optional_typename: %empty
#line 681 "sqlite3_parser.yy"
                                                { }
#line 2837 "sqlite3_parser.cpp"
    break;

  case 226: // optional_typename: type_name
#line 682 "sqlite3_parser.yy"
                                                { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 2843 "sqlite3_parser.cpp"
    break;

  case 227: // optional_storage_identifier: %empty
#line 686 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = "VIRTUAL"; }
#line 2849 "sqlite3_parser.cpp"
    break;

  case 228: // optional_storage_identifier: "STORED"
#line 687 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = "STORED"; }
#line 2855 "sqlite3_parser.cpp"
    break;

  case 229: // optional_storage_identifier: "VIRTUAL"
#line 688 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = "VIRTUAL"; }
#line 2861 "sqlite3_parser.cpp"
    break;

  case 230: // optional_always_generated: %empty
#line 692 "sqlite3_parser.yy"
                                                        { yylhs.value.as < bool > () = false; }
#line 2867 "sqlite3_parser.cpp"
    break;

  case 231: // optional_always_generated: "GENERATED" "ALWAYS"
#line 693 "sqlite3_parser.yy"
                                                        { yylhs.value.as < bool > () = true; }
#line 2873 "sqlite3_parser.cpp"
    break;

  case 232: // columnconstraint: optional_constraintname "PRIMARY" "KEY" optional_sort_order optional_conflictclause
#line 697 "sqlite3_parser.yy"
                                                                                        {
												auto pk = std::make_shared<sqlb::PrimaryKeyConstraint>();
												pk->setName(yystack_[4].value.as < std::string > ());
												pk->setConflictAction(yystack_[0].value.as < std::string > ());
												yylhs.value.as < ColumnConstraint > ().pk = pk;
											}
#line 2884 "sqlite3_parser.cpp"
    break;

  case 233: // columnconstraint: optional_constraintname "PRIMARY" "KEY" optional_sort_order optional_conflictclause "AUTOINCREMENT"
#line 703 "sqlite3_parser.yy"
                                                                                                        {
												auto pk = std::make_shared<sqlb::PrimaryKeyConstraint>();
												pk->setName(yystack_[5].value.as < std::string > ());
												pk->setConflictAction(yystack_[1].value.as < std::string > ());
												pk->setAutoIncrement(true);
												yylhs.value.as < ColumnConstraint > ().pk = pk;
											}
#line 2896 "sqlite3_parser.cpp"
    break;

  case 234: // columnconstraint: optional_constraintname "NOT" "NULL" optional_conflictclause
#line 710 "sqlite3_parser.yy"
                                                                                        {
												auto nn = std::make_shared<sqlb::NotNullConstraint>();
												nn->setName(yystack_[3].value.as < std::string > ());
												nn->setConflictAction(yystack_[0].value.as < std::string > ());
												drv.last_table_column->setNotNull(nn);
											}
#line 2907 "sqlite3_parser.cpp"
    break;

  case 235: // columnconstraint: optional_constraintname "NULL" optional_conflictclause
#line 716 "sqlite3_parser.yy"
                                                                                        {	// A conflict clause is allowed here but has no effect
											}
#line 2914 "sqlite3_parser.cpp"
    break;

  case 236: // columnconstraint: optional_constraintname "UNIQUE" optional_conflictclause
#line 718 "sqlite3_parser.yy"
                                                                                        {
												auto u = std::make_shared<sqlb::UniqueConstraint>();
												u->setName(yystack_[2].value.as < std::string > ());
												u->setConflictAction(yystack_[0].value.as < std::string > ());
												drv.last_table_column->setUnique(u);
											}
#line 2925 "sqlite3_parser.cpp"
    break;

  case 237: // columnconstraint: optional_constraintname "CHECK" "(" expr ")"
#line 724 "sqlite3_parser.yy"
                                                                                        {
												auto c = std::make_shared<sqlb::CheckConstraint>(yystack_[1].value.as < std::string > ());
												c->setName(yystack_[4].value.as < std::string > ());
												if(drv.last_table_column->checkConstraint())
													yylhs.value.as < ColumnConstraint > ().check = c;
												else
													drv.last_table_column->setCheck(c);
											}
#line 2938 "sqlite3_parser.cpp"
    break;

  case 238: // columnconstraint: optional_constraintname "DEFAULT" signednumber
#line 732 "sqlite3_parser.yy"
                                                                                        {
												auto d = std::make_shared<sqlb::DefaultConstraint>(yystack_[0].value.as < std::string > ());
												d->setName(yystack_[2].value.as < std::string > ());
												drv.last_table_column->setDefaultValue(d);
											}
#line 2948 "sqlite3_parser.cpp"
    break;

  case 239: // columnconstraint: optional_constraintname "DEFAULT" literalvalue
#line 737 "sqlite3_parser.yy"
                                                                                        {
												auto d = std::make_shared<sqlb::DefaultConstraint>(yystack_[0].value.as < std::string > ());
												d->setName(yystack_[2].value.as < std::string > ());
												drv.last_table_column->setDefaultValue(d);
											}
#line 2958 "sqlite3_parser.cpp"
    break;

  case 240: // columnconstraint: optional_constraintname "DEFAULT" "identifier"
#line 742 "sqlite3_parser.yy"
                                                                                        {
												auto d = std::make_shared<sqlb::DefaultConstraint>(yystack_[0].value.as < std::string > ());
												d->setName(yystack_[2].value.as < std::string > ());
												drv.last_table_column->setDefaultValue(d);
											}
#line 2968 "sqlite3_parser.cpp"
    break;

  case 241: // columnconstraint: optional_constraintname "DEFAULT" "quoted literal"
#line 747 "sqlite3_parser.yy"
                                                                                        {	// A double-quoted default value is a string literal: keep it quoted so
												// the value survives being written out again, e.g. when exporting to SQL.
												auto d = std::make_shared<sqlb::DefaultConstraint>(sqlb::escapeString(yystack_[0].value.as < std::string > ()));
												d->setName(yystack_[2].value.as < std::string > ());
												drv.last_table_column->setDefaultValue(d);
											}
#line 2979 "sqlite3_parser.cpp"
    break;

  case 242: // columnconstraint: optional_constraintname "DEFAULT" allowed_keywords_as_identifier
#line 753 "sqlite3_parser.yy"
                                                                                        {	// We must allow the same keywords as unquoted default values as in the columnid context.
												// But we do not use columnid here in order to avoid reduce/reduce conflicts.
												auto d = std::make_shared<sqlb::DefaultConstraint>(yystack_[0].value.as < std::string > ());
												d->setName(yystack_[2].value.as < std::string > ());
												drv.last_table_column->setDefaultValue(d);
											}
#line 2990 "sqlite3_parser.cpp"
    break;

  case 243: // columnconstraint: optional_constraintname "DEFAULT" "IF"
#line 759 "sqlite3_parser.yy"
                                                                                        {	// Same as above.
												auto d = std::make_shared<sqlb::DefaultConstraint>(yystack_[0].value.as < std::string > ());
												d->setName(yystack_[2].value.as < std::string > ());
												drv.last_table_column->setDefaultValue(d);
											}
#line 3000 "sqlite3_parser.cpp"
    break;

  case 244: // columnconstraint: optional_constraintname "DEFAULT" "(" expr ")"
#line 764 "sqlite3_parser.yy"
                                                                                        {
												auto d = std::make_shared<sqlb::DefaultConstraint>("(" + yystack_[1].value.as < std::string > () + ")");
												d->setName(yystack_[4].value.as < std::string > ());
												drv.last_table_column->setDefaultValue(d);
											}
#line 3010 "sqlite3_parser.cpp"
    break;

  case 245: // columnconstraint: optional_constraintname "COLLATE" id
#line 769 "sqlite3_parser.yy"
                                                                                        {
												auto c = std::make_shared<sqlb::CollateConstraint>(yystack_[0].value.as < std::string > ());
												c->setName(yystack_[2].value.as < std::string > ());
												drv.last_table_column->setCollation(c);
											}
#line 3020 "sqlite3_parser.cpp"
    break;

  case 246: // columnconstraint: optional_constraintname "REFERENCES" tableid optional_columnid_with_paren_list optional_fk_clause
#line 774 "sqlite3_parser.yy"
                                                                                                                {	// TODO Solve shift/reduce conflict. It is not super important though as shifting seems to be right here.
												auto fk = std::make_shared<sqlb::ForeignKeyClause>();
												fk->setName(yystack_[4].value.as < std::string > ());
												fk->setTable(yystack_[2].value.as < std::string > ());
												fk->setColumns(yystack_[1].value.as < sqlb::StringVector > ());
												fk->setConstraint(yystack_[0].value.as < std::string > ());
												yylhs.value.as < ColumnConstraint > ().fk = fk;
											}
#line 3033 "sqlite3_parser.cpp"
    break;

  case 247: // columnconstraint: optional_constraintname "REFERENCES" tableid optional_columnid_with_paren_list "NOT" "NULL" optional_conflictclause
#line 782 "sqlite3_parser.yy"
                                                                                                                        {	// The NOT after a foreign key clause is always shifted because it might start a NOT DEFERRABLE.
												// So a NOT NULL which follows a foreign key clause needs to be parsed here.
												auto fk = std::make_shared<sqlb::ForeignKeyClause>();
												fk->setName(yystack_[6].value.as < std::string > ());
												fk->setTable(yystack_[4].value.as < std::string > ());
												fk->setColumns(yystack_[3].value.as < sqlb::StringVector > ());
												yylhs.value.as < ColumnConstraint > ().fk = fk;

												auto nn = std::make_shared<sqlb::NotNullConstraint>();
												nn->setConflictAction(yystack_[0].value.as < std::string > ());
												drv.last_table_column->setNotNull(nn);
											}
#line 3050 "sqlite3_parser.cpp"
    break;

  case 248: // columnconstraint: optional_constraintname "REFERENCES" tableid optional_columnid_with_paren_list fk_clause_part_list "NOT" "NULL" optional_conflictclause
#line 794 "sqlite3_parser.yy"
                                                                                                                                                {	// Same as above.
												auto fk = std::make_shared<sqlb::ForeignKeyClause>();
												fk->setName(yystack_[7].value.as < std::string > ());
												fk->setTable(yystack_[5].value.as < std::string > ());
												fk->setColumns(yystack_[4].value.as < sqlb::StringVector > ());
												fk->setConstraint(yystack_[3].value.as < std::string > ());
												yylhs.value.as < ColumnConstraint > ().fk = fk;

												auto nn = std::make_shared<sqlb::NotNullConstraint>();
												nn->setConflictAction(yystack_[0].value.as < std::string > ());
												drv.last_table_column->setNotNull(nn);
											}
#line 3067 "sqlite3_parser.cpp"
    break;

  case 249: // columnconstraint: optional_constraintname optional_always_generated "AS" "(" expr ")" optional_storage_identifier
#line 806 "sqlite3_parser.yy"
                                                                                                        {		// TODO Solve shift/reduce conflict.
												auto g = std::make_shared<sqlb::GeneratedColumnConstraint>(yystack_[2].value.as < std::string > (), yystack_[0].value.as < std::string > ());
												g->setName(yystack_[6].value.as < std::string > ());

												drv.last_table_column->setGenerated(g);

												// This is a hack which removes any "GENERATED ALWAYS" from the end of the type name.
												// As of now these are shifted to the type instead of reducing the type when seeing the GENERATED identifier.
												// TODO Remove this once the grammar is conflict free
												const std::string generated_always = "GENERATED ALWAYS";
												const std::string& full_type = drv.last_table_column->type();
												if(full_type.size() >= generated_always.size() && std::equal(generated_always.rbegin(), generated_always.rend(), full_type.rbegin(),
														[](char x, char y) { return x == std::toupper(static_cast<unsigned char>(y)); }))
												{
													std::string type = full_type.substr(0, full_type.size()-generated_always.size());
													if(!type.empty() && type.back() == ' ')
														type.pop_back();
													drv.last_table_column->setType(type);
												}
											}
#line 3092 "sqlite3_parser.cpp"
    break;

  case 250: // columnconstraint_list: %empty
#line 829 "sqlite3_parser.yy"
                                                        { }
#line 3098 "sqlite3_parser.cpp"
    break;

  case 251: // columnconstraint_list: columnconstraint_list columnconstraint
#line 830 "sqlite3_parser.yy"
                                                        {
								yylhs.value.as < TableConstraints > () = yystack_[1].value.as < TableConstraints > ();

								// Primary key and foreign key constraints are converted to table constraints
								// because we cannot store them as column constraints at the moment.
								if(yystack_[0].value.as < ColumnConstraint > ().pk)
									yylhs.value.as < TableConstraints > ().index.insert(std::make_pair(sqlb::IndexedColumnVector{sqlb::IndexedColumn(drv.last_table_column->name(), false)}, yystack_[0].value.as < ColumnConstraint > ().pk));
								if(yystack_[0].value.as < ColumnConstraint > ().fk)
									yylhs.value.as < TableConstraints > ().fk.insert(std::make_pair(sqlb::StringVector{drv.last_table_column->name()}, yystack_[0].value.as < ColumnConstraint > ().fk));

								// We can only store one check constraint per column. Any further ones are converted to table constraints, too.
								if(yystack_[0].value.as < ColumnConstraint > ().check)
									yylhs.value.as < TableConstraints > ().check.push_back(yystack_[0].value.as < ColumnConstraint > ().check);
							}
#line 3117 "sqlite3_parser.cpp"
    break;

  case 252: // columndef: columnid optional_typename
#line 847 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::shared_ptr<sqlb::Field> > () = std::make_shared<sqlb::Field>(yystack_[1].value.as < std::string > (), yystack_[0].value.as < std::string > ()); drv.last_table_column = yylhs.value.as < std::shared_ptr<sqlb::Field> > (); }
#line 3123 "sqlite3_parser.cpp"
    break;

  case 253: // columndef_list: columndef columnconstraint_list
#line 851 "sqlite3_parser.yy"
                                                                { yylhs.value.as < ColumnList > ().first.push_back(yystack_[1].value.as < std::shared_ptr<sqlb::Field> > ()); yylhs.value.as < ColumnList > ().second = yystack_[0].value.as < TableConstraints > (); }
#line 3129 "sqlite3_parser.cpp"
    break;

  case 254: // columndef_list: columndef_list "," columndef columnconstraint_list
#line 852 "sqlite3_parser.yy"
                                                                { yylhs.value.as < ColumnList > () = yystack_[3].value.as < ColumnList > (); yylhs.value.as < ColumnList > ().first.push_back(yystack_[1].value.as < std::shared_ptr<sqlb::Field> > ()); yylhs.value.as < ColumnList > ().second.index.insert(yystack_[0].value.as < TableConstraints > ().index.begin(), yystack_[0].value.as < TableConstraints > ().index.end()); yylhs.value.as < ColumnList > ().second.fk.insert(yystack_[0].value.as < TableConstraints > ().fk.begin(), yystack_[0].value.as < TableConstraints > ().fk.end()); std::copy(yystack_[0].value.as < TableConstraints > ().check.begin(), yystack_[0].value.as < TableConstraints > ().check.end(), std::back_inserter(yylhs.value.as < ColumnList > ().second.check)); }
#line 3135 "sqlite3_parser.cpp"
    break;

  case 255: // optional_constraintname: %empty
#line 856 "sqlite3_parser.yy"
                                                        { }
#line 3141 "sqlite3_parser.cpp"
    break;

  case 256: // optional_constraintname: "CONSTRAINT" id
#line 857 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 3147 "sqlite3_parser.cpp"
    break;

  case 257: // optional_constraintname: "CONSTRAINT" "string literal"
#line 858 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 3153 "sqlite3_parser.cpp"
    break;

  case 258: // columnid_list: columnid
#line 862 "sqlite3_parser.yy"
                                                        { yylhs.value.as < sqlb::StringVector > () = sqlb::StringVector(1, yystack_[0].value.as < std::string > ()); }
#line 3159 "sqlite3_parser.cpp"
    break;

  case 259: // columnid_list: columnid_list "," columnid
#line 863 "sqlite3_parser.yy"
                                                        { yylhs.value.as < sqlb::StringVector > () = yystack_[2].value.as < sqlb::StringVector > (); yylhs.value.as < sqlb::StringVector > ().push_back(yystack_[0].value.as < std::string > ()); }
#line 3165 "sqlite3_parser.cpp"
    break;

  case 260: // optional_columnid_with_paren_list: %empty
#line 867 "sqlite3_parser.yy"
                                                        { }
#line 3171 "sqlite3_parser.cpp"
    break;

  case 261: // optional_columnid_with_paren_list: "(" columnid_list ")"
#line 868 "sqlite3_parser.yy"
                                                        { yylhs.value.as < sqlb::StringVector > () = yystack_[1].value.as < sqlb::StringVector > (); }
#line 3177 "sqlite3_parser.cpp"
    break;

  case 262: // fk_clause_part: "ON" "DELETE" "SET" "NULL"
#line 872 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[3].value.as < std::string > () + " " + yystack_[2].value.as < std::string > () + " " + yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 3183 "sqlite3_parser.cpp"
    break;

  case 263: // fk_clause_part: "ON" "DELETE" "SET" "DEFAULT"
#line 873 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[3].value.as < std::string > () + " " + yystack_[2].value.as < std::string > () + " " + yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 3189 "sqlite3_parser.cpp"
    break;

  case 264: // fk_clause_part: "ON" "DELETE" "CASCADE"
#line 874 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " " + yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 3195 "sqlite3_parser.cpp"
    break;

  case 265: // fk_clause_part: "ON" "DELETE" "RESTRICT"
#line 875 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " " + yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 3201 "sqlite3_parser.cpp"
    break;

  case 266: // fk_clause_part: "ON" "DELETE" "NO" "ACTION"
#line 876 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[3].value.as < std::string > () + " " + yystack_[2].value.as < std::string > () + " " + yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 3207 "sqlite3_parser.cpp"
    break;

  case 267: // fk_clause_part: "ON" "UPDATE" "SET" "NULL"
#line 877 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[3].value.as < std::string > () + " " + yystack_[2].value.as < std::string > () + " " + yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 3213 "sqlite3_parser.cpp"
    break;

  case 268: // fk_clause_part: "ON" "UPDATE" "SET" "DEFAULT"
#line 878 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[3].value.as < std::string > () + " " + yystack_[2].value.as < std::string > () + " " + yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 3219 "sqlite3_parser.cpp"
    break;

  case 269: // fk_clause_part: "ON" "UPDATE" "CASCADE"
#line 879 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " " + yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 3225 "sqlite3_parser.cpp"
    break;

  case 270: // fk_clause_part: "ON" "UPDATE" "RESTRICT"
#line 880 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " " + yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 3231 "sqlite3_parser.cpp"
    break;

  case 271: // fk_clause_part: "ON" "UPDATE" "NO" "ACTION"
#line 881 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[3].value.as < std::string > () + " " + yystack_[2].value.as < std::string > () + " " + yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 3237 "sqlite3_parser.cpp"
    break;

  case 272: // fk_clause_part: "ON" "INSERT" "SET" "NULL"
#line 882 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[3].value.as < std::string > () + " " + yystack_[2].value.as < std::string > () + " " + yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 3243 "sqlite3_parser.cpp"
    break;

  case 273: // fk_clause_part: "ON" "INSERT" "SET" "DEFAULT"
#line 883 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[3].value.as < std::string > () + " " + yystack_[2].value.as < std::string > () + " " + yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 3249 "sqlite3_parser.cpp"
    break;

  case 274: // fk_clause_part: "ON" "INSERT" "CASCADE"
#line 884 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " " + yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 3255 "sqlite3_parser.cpp"
    break;

  case 275: // fk_clause_part: "ON" "INSERT" "RESTRICT"
#line 885 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " " + yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 3261 "sqlite3_parser.cpp"
    break;

  case 276: // fk_clause_part: "ON" "INSERT" "NO" "ACTION"
#line 886 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[3].value.as < std::string > () + " " + yystack_[2].value.as < std::string > () + " " + yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 3267 "sqlite3_parser.cpp"
    break;

  case 277: // fk_clause_part: "MATCH" id
#line 887 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 3273 "sqlite3_parser.cpp"
    break;

  case 278: // fk_clause_part_list: fk_clause_part
#line 891 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 3279 "sqlite3_parser.cpp"
    break;

  case 279: // fk_clause_part_list: fk_clause_part_list fk_clause_part
#line 892 "sqlite3_parser.yy"
                                                        { yylhs.value.as < std::string > () = yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 3285 "sqlite3_parser.cpp"
    break;

  case 280: // optional_fk_clause: %empty
#line 896 "sqlite3_parser.yy"
                                                                        { }
#line 3291 "sqlite3_parser.cpp"
    break;

  case 281: // optional_fk_clause: fk_clause_part_list
#line 897 "sqlite3_parser.yy"
                                                                        { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 3297 "sqlite3_parser.cpp"
    break;

  case 282: // optional_fk_clause: fk_clause_part_list "DEFERRABLE" "INITIALLY" "DEFERRED"
#line 898 "sqlite3_parser.yy"
                                                                        { yylhs.value.as < std::string > () = yystack_[3].value.as < std::string > () + " " + yystack_[2].value.as < std::string > () + " " + yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 3303 "sqlite3_parser.cpp"
    break;

  case 283: // optional_fk_clause: fk_clause_part_list "DEFERRABLE" "INITIALLY" "IMMEDIATE"
#line 899 "sqlite3_parser.yy"
                                                                        { yylhs.value.as < std::string > () = yystack_[3].value.as < std::string > () + " " + yystack_[2].value.as < std::string > () + " " + yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 3309 "sqlite3_parser.cpp"
    break;

  case 284: // optional_fk_clause: fk_clause_part_list "DEFERRABLE"
#line 900 "sqlite3_parser.yy"
                                                                        { yylhs.value.as < std::string > () = yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 3315 "sqlite3_parser.cpp"
    break;

  case 285: // optional_fk_clause: fk_clause_part_list "NOT" "DEFERRABLE" "INITIALLY" "DEFERRED"
#line 901 "sqlite3_parser.yy"
                                                                        { yylhs.value.as < std::string > () = yystack_[4].value.as < std::string > () + " " + yystack_[3].value.as < std::string > () + " " + yystack_[2].value.as < std::string > () + " " + yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 3321 "sqlite3_parser.cpp"
    break;

  case 286: // optional_fk_clause: fk_clause_part_list "NOT" "DEFERRABLE" "INITIALLY" "IMMEDIATE"
#line 902 "sqlite3_parser.yy"
                                                                        { yylhs.value.as < std::string > () = yystack_[4].value.as < std::string > () + " " + yystack_[3].value.as < std::string > () + " " + yystack_[2].value.as < std::string > () + " " + yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 3327 "sqlite3_parser.cpp"
    break;

  case 287: // optional_fk_clause: fk_clause_part_list "NOT" "DEFERRABLE"
#line 903 "sqlite3_parser.yy"
                                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " " + yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 3333 "sqlite3_parser.cpp"
    break;

  case 288: // optional_fk_clause: "DEFERRABLE" "INITIALLY" "DEFERRED"
#line 904 "sqlite3_parser.yy"
                                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " " + yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 3339 "sqlite3_parser.cpp"
    break;

  case 289: // optional_fk_clause: "DEFERRABLE" "INITIALLY" "IMMEDIATE"
#line 905 "sqlite3_parser.yy"
                                                                        { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + " " + yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 3345 "sqlite3_parser.cpp"
    break;

  case 290: // optional_fk_clause: "DEFERRABLE"
#line 906 "sqlite3_parser.yy"
                                                                        { yylhs.value.as < std::string > () = yystack_[0].value.as < std::string > (); }
#line 3351 "sqlite3_parser.cpp"
    break;

  case 291: // optional_fk_clause: "NOT" "DEFERRABLE" "INITIALLY" "DEFERRED"
#line 907 "sqlite3_parser.yy"
                                                                        { yylhs.value.as < std::string > () = yystack_[3].value.as < std::string > () + " " + yystack_[2].value.as < std::string > () + " " + yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 3357 "sqlite3_parser.cpp"
    break;

  case 292: // optional_fk_clause: "NOT" "DEFERRABLE" "INITIALLY" "IMMEDIATE"
#line 908 "sqlite3_parser.yy"
                                                                        { yylhs.value.as < std::string > () = yystack_[3].value.as < std::string > () + " " + yystack_[2].value.as < std::string > () + " " + yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 3363 "sqlite3_parser.cpp"
    break;

  case 293: // optional_fk_clause: "NOT" "DEFERRABLE"
#line 909 "sqlite3_parser.yy"
                                                                        { yylhs.value.as < std::string > () = yystack_[1].value.as < std::string > () + " " + yystack_[0].value.as < std::string > (); }
#line 3369 "sqlite3_parser.cpp"
    break;

  case 294: // tableconstraint: optional_constraintname "PRIMARY" "KEY" "(" indexed_column_list ")" optional_conflictclause
#line 913 "sqlite3_parser.yy"
                                                                                                        {
														auto pk = std::make_shared<sqlb::PrimaryKeyConstraint>();
														pk->setName(yystack_[6].value.as < std::string > ());
														pk->setConflictAction(yystack_[0].value.as < std::string > ());
														yylhs.value.as < TableConstraints > ().index.insert(std::make_pair(yystack_[2].value.as < sqlb::IndexedColumnVector > (), pk));
													}
#line 3380 "sqlite3_parser.cpp"
    break;

  case 295: // tableconstraint: optional_constraintname "PRIMARY" "KEY" "(" indexed_column_list "AUTOINCREMENT" ")" optional_conflictclause
#line 919 "sqlite3_parser.yy"
                                                                                                                {
														auto pk = std::make_shared<sqlb::PrimaryKeyConstraint>();
														pk->setName(yystack_[7].value.as < std::string > ());
														pk->setConflictAction(yystack_[0].value.as < std::string > ());
														pk->setAutoIncrement(true);
														yylhs.value.as < TableConstraints > ().index.insert(std::make_pair(yystack_[3].value.as < sqlb::IndexedColumnVector > (), pk));
													}
#line 3392 "sqlite3_parser.cpp"
    break;

  case 296: // tableconstraint: optional_constraintname "UNIQUE" "(" indexed_column_list ")" optional_conflictclause
#line 926 "sqlite3_parser.yy"
                                                                                                        {
														auto u = std::make_shared<sqlb::UniqueConstraint>();
														u->setName(yystack_[5].value.as < std::string > ());
														u->setConflictAction(yystack_[0].value.as < std::string > ());
														sqlb::StringVector columns;
														yylhs.value.as < TableConstraints > ().index.insert(std::make_pair(yystack_[2].value.as < sqlb::IndexedColumnVector > (), u));
													}
#line 3404 "sqlite3_parser.cpp"
    break;

  case 297: // tableconstraint: optional_constraintname "CHECK" "(" expr ")" optional_conflictclause
#line 933 "sqlite3_parser.yy"
                                                                                                        {
														auto c = std::make_shared<sqlb::CheckConstraint>(yystack_[2].value.as < std::string > ());
														c->setName(yystack_[5].value.as < std::string > ());
														c->setConflictAction(yystack_[0].value.as < std::string > ());
														yylhs.value.as < TableConstraints > ().check.push_back(c);
													}
#line 3415 "sqlite3_parser.cpp"
    break;

  case 298: // tableconstraint: optional_constraintname "FOREIGN" "KEY" "(" columnid_list ")" "REFERENCES" tableid optional_columnid_with_paren_list optional_fk_clause
#line 939 "sqlite3_parser.yy"
                                                                                                                                                {
														auto f = std::make_shared<sqlb::ForeignKeyClause>(yystack_[2].value.as < std::string > (), yystack_[1].value.as < sqlb::StringVector > (), yystack_[0].value.as < std::string > ());
														f->setName(yystack_[9].value.as < std::string > ());
														yylhs.value.as < TableConstraints > ().fk.insert(std::make_pair(yystack_[5].value.as < sqlb::StringVector > (), f));
													}
#line 3425 "sqlite3_parser.cpp"
    break;

  case 299: // tableconstraint_list: tableconstraint
#line 947 "sqlite3_parser.yy"
                                                        { yylhs.value.as < TableConstraints > () = yystack_[0].value.as < TableConstraints > (); }
#line 3431 "sqlite3_parser.cpp"
    break;

  case 300: // tableconstraint_list: tableconstraint_list "," tableconstraint
#line 948 "sqlite3_parser.yy"
                                                        { yylhs.value.as < TableConstraints > () = yystack_[2].value.as < TableConstraints > (); yylhs.value.as < TableConstraints > ().index.insert(yystack_[0].value.as < TableConstraints > ().index.begin(), yystack_[0].value.as < TableConstraints > ().index.end()); yylhs.value.as < TableConstraints > ().fk.insert(yystack_[0].value.as < TableConstraints > ().fk.begin(), yystack_[0].value.as < TableConstraints > ().fk.end()); std::copy(yystack_[0].value.as < TableConstraints > ().check.begin(), yystack_[0].value.as < TableConstraints > ().check.end(), std::back_inserter(yylhs.value.as < TableConstraints > ().check)); }
#line 3437 "sqlite3_parser.cpp"
    break;

  case 301: // tableconstraint_list: tableconstraint_list tableconstraint
#line 949 "sqlite3_parser.yy"
                                                        { yylhs.value.as < TableConstraints > () = yystack_[1].value.as < TableConstraints > (); yylhs.value.as < TableConstraints > ().index.insert(yystack_[0].value.as < TableConstraints > ().index.begin(), yystack_[0].value.as < TableConstraints > ().index.end()); yylhs.value.as < TableConstraints > ().fk.insert(yystack_[0].value.as < TableConstraints > ().fk.begin(), yystack_[0].value.as < TableConstraints > ().fk.end()); std::copy(yystack_[0].value.as < TableConstraints > ().check.begin(), yystack_[0].value.as < TableConstraints > ().check.end(), std::back_inserter(yylhs.value.as < TableConstraints > ().check)); }
#line 3443 "sqlite3_parser.cpp"
    break;

  case 302: // optional_tableconstraint_list: %empty
#line 953 "sqlite3_parser.yy"
                                                        { }
#line 3449 "sqlite3_parser.cpp"
    break;

  case 303: // optional_tableconstraint_list: "," tableconstraint_list
#line 954 "sqlite3_parser.yy"
                                                        { yylhs.value.as < TableConstraints > () = yystack_[0].value.as < TableConstraints > (); }
#line 3455 "sqlite3_parser.cpp"
    break;

  case 304: // createtable_stmt: "CREATE" optional_temporary "TABLE" optional_if_not_exists tableid_with_uninteresting_schema "AS" select_stmt
#line 958 "sqlite3_parser.yy"
                                                                                                                        {
										yylhs.value.as < sqlb::TablePtr > () = std::make_shared<sqlb::Table>(yystack_[2].value.as < std::string > ());
										yylhs.value.as < sqlb::TablePtr > ()->setFullyParsed(false);
									}
#line 3464 "sqlite3_parser.cpp"
    break;

  case 305: // createtable_stmt: "CREATE" optional_temporary "TABLE" optional_if_not_exists tableid_with_uninteresting_schema "(" columndef_list optional_tableconstraint_list ")" optional_tableoptions_list
#line 962 "sqlite3_parser.yy"
                                                                                                                                                                                                {
										yylhs.value.as < sqlb::TablePtr > () = std::make_shared<sqlb::Table>(yystack_[5].value.as < std::string > ());
										yylhs.value.as < sqlb::TablePtr > ()->setWithoutRowidTable(yystack_[0].value.as < std::bitset<sqlb::Table::NumOptions> > ().test(sqlb::Table::WithoutRowid));
										yylhs.value.as < sqlb::TablePtr > ()->setStrict(yystack_[0].value.as < std::bitset<sqlb::Table::NumOptions> > ().test(sqlb::Table::Strict));
										for(const auto& i : yystack_[2].value.as < TableConstraints > ().index)
											yylhs.value.as < sqlb::TablePtr > ()->addConstraint(i.first, i.second);
										for(const auto& i : yystack_[2].value.as < TableConstraints > ().fk)
											yylhs.value.as < sqlb::TablePtr > ()->addConstraint(i.first, i.second);
										for(const auto& i : yystack_[3].value.as < ColumnList > ().second.check)
											yylhs.value.as < sqlb::TablePtr > ()->addConstraint(i);
										for(const auto& i : yystack_[2].value.as < TableConstraints > ().check)
											yylhs.value.as < sqlb::TablePtr > ()->addConstraint(i);
										yylhs.value.as < sqlb::TablePtr > ()->setFullyParsed(true);

										for(const auto& f : yystack_[3].value.as < ColumnList > ().first)
											yylhs.value.as < sqlb::TablePtr > ()->fields.push_back(*f);
										for(const auto& pk : yystack_[3].value.as < ColumnList > ().second.index)
											yylhs.value.as < sqlb::TablePtr > ()->addConstraint(pk.first, pk.second);
										for(const auto& fk : yystack_[3].value.as < ColumnList > ().second.fk)
											yylhs.value.as < sqlb::TablePtr > ()->addConstraint(fk.first, fk.second);
									}
#line 3490 "sqlite3_parser.cpp"
    break;


#line 3494 "sqlite3_parser.cpp"

            default:
              break;
            }
        }
#if YY_EXCEPTIONS
      catch (const syntax_error& yyexc)
        {
          YYCDEBUG << "Caught exception: " << yyexc.what() << '\n';
          error (yyexc);
          YYERROR;
        }
#endif // YY_EXCEPTIONS
      YY_SYMBOL_PRINT ("-> $$ =", yylhs);
      yypop_ (yylen);
      yylen = 0;

      // Shift the result of the reduction.
      yypush_ (YY_NULLPTR, YY_MOVE (yylhs));
    }
    goto yynewstate;


  /*--------------------------------------.
  | yyerrlab -- here on detecting error.  |
  `--------------------------------------*/
  yyerrlab:
    // If not already recovering from an error, report this error.
    if (!yyerrstatus_)
      {
        ++yynerrs_;
        context yyctx (*this, yyla);
        std::string msg = yysyntax_error_ (yyctx);
        error (yyla.location, YY_MOVE (msg));
      }


    yyerror_range[1].location = yyla.location;
    if (yyerrstatus_ == 3)
      {
        /* If just tried and failed to reuse lookahead token after an
           error, discard it.  */

        // Return failure if at end of input.
        if (yyla.kind () == symbol_kind::S_YYEOF)
          YYABORT;
        else if (!yyla.empty ())
          {
            yy_destroy_ ("Error: discarding", yyla);
            yyla.clear ();
          }
      }

    // Else will try to reuse lookahead token after shifting the error token.
    goto yyerrlab1;


  /*---------------------------------------------------.
  | yyerrorlab -- error raised explicitly by YYERROR.  |
  `---------------------------------------------------*/
  yyerrorlab:
    /* Pacify compilers when the user code never invokes YYERROR and
       the label yyerrorlab therefore never appears in user code.  */
    if (false)
      YYERROR;

    /* Do not reclaim the symbols of the rule whose action triggered
       this YYERROR.  */
    yypop_ (yylen);
    yylen = 0;
    YY_STACK_PRINT ();
    goto yyerrlab1;


  /*-------------------------------------------------------------.
  | yyerrlab1 -- common code for both syntax error and YYERROR.  |
  `-------------------------------------------------------------*/
  yyerrlab1:
    yyerrstatus_ = 3;   // Each real token shifted decrements this.
    // Pop stack until we find a state that shifts the error token.
    for (;;)
      {
        yyn = yypact_[+yystack_[0].state];
        if (!yy_pact_value_is_default_ (yyn))
          {
            yyn += symbol_kind::S_YYerror;
            if (0 <= yyn && yyn <= yylast_
                && yycheck_[yyn] == symbol_kind::S_YYerror)
              {
                yyn = yytable_[yyn];
                if (0 < yyn)
                  break;
              }
          }

        // Pop the current state because it cannot handle the error token.
        if (yystack_.size () == 1)
          YYABORT;

        yyerror_range[1].location = yystack_[0].location;
        yy_destroy_ ("Error: popping", yystack_[0]);
        yypop_ ();
        YY_STACK_PRINT ();
      }
    {
      stack_symbol_type error_token;

      yyerror_range[2].location = yyla.location;
      YYLLOC_DEFAULT (error_token.location, yyerror_range, 2);

      // Shift the error token.
      error_token.state = state_type (yyn);
      yypush_ ("Shifting", YY_MOVE (error_token));
    }
    goto yynewstate;


  /*-------------------------------------.
  | yyacceptlab -- YYACCEPT comes here.  |
  `-------------------------------------*/
  yyacceptlab:
    yyresult = 0;
    goto yyreturn;


  /*-----------------------------------.
  | yyabortlab -- YYABORT comes here.  |
  `-----------------------------------*/
  yyabortlab:
    yyresult = 1;
    goto yyreturn;


  /*-----------------------------------------------------.
  | yyreturn -- parsing is finished, return the result.  |
  `-----------------------------------------------------*/
  yyreturn:
    if (!yyla.empty ())
      yy_destroy_ ("Cleanup: discarding lookahead", yyla);

    /* Do not reclaim the symbols of the rule whose action triggered
       this YYABORT or YYACCEPT.  */
    yypop_ (yylen);
    YY_STACK_PRINT ();
    while (1 < yystack_.size ())
      {
        yy_destroy_ ("Cleanup: popping", yystack_[0]);
        yypop_ ();
      }

    return yyresult;
  }
#if YY_EXCEPTIONS
    catch (...)
      {
        YYCDEBUG << "Exception caught: cleaning lookahead and stack\n";
        // Do not try to display the values of the reclaimed symbols,
        // as their printers might throw an exception.
        if (!yyla.empty ())
          yy_destroy_ (YY_NULLPTR, yyla);

        while (1 < yystack_.size ())
          {
            yy_destroy_ (YY_NULLPTR, yystack_[0]);
            yypop_ ();
          }
        throw;
      }
#endif // YY_EXCEPTIONS
  }

  void
  parser::error (const syntax_error& yyexc)
  {
    error (yyexc.location, yyexc.what ());
  }

  /* Return YYSTR after stripping away unnecessary quotes and
     backslashes, so that it's suitable for yyerror.  The heuristic is
     that double-quoting is unnecessary unless the string contains an
     apostrophe, a comma, or backslash (other than backslash-backslash).
     YYSTR is taken from yytname.  */
  std::string
  parser::yytnamerr_ (const char *yystr)
  {
    if (*yystr == '"')
      {
        std::string yyr;
        char const *yyp = yystr;

        for (;;)
          switch (*++yyp)
            {
            case '\'':
            case ',':
              goto do_not_strip_quotes;

            case '\\':
              if (*++yyp != '\\')
                goto do_not_strip_quotes;
              else
                goto append;

            append:
            default:
              yyr += *yyp;
              break;

            case '"':
              return yyr;
            }
      do_not_strip_quotes: ;
      }

    return yystr;
  }

  std::string
  parser::symbol_name (symbol_kind_type yysymbol)
  {
    return yytnamerr_ (yytname_[yysymbol]);
  }



  // parser::context.
  parser::context::context (const parser& yyparser, const symbol_type& yyla)
    : yyparser_ (yyparser)
    , yyla_ (yyla)
  {}

  int
  parser::context::expected_tokens (symbol_kind_type yyarg[], int yyargn) const
  {
    // Actual number of expected tokens
    int yycount = 0;

    const int yyn = yypact_[+yyparser_.yystack_[0].state];
    if (!yy_pact_value_is_default_ (yyn))
      {
        /* Start YYX at -YYN if negative to avoid negative indexes in
           YYCHECK.  In other words, skip the first -YYN actions for
           this state because they are default actions.  */
        const int yyxbegin = yyn < 0 ? -yyn : 0;
        // Stay within bounds of both yycheck and yytname.
        const int yychecklim = yylast_ - yyn + 1;
        const int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
        for (int yyx = yyxbegin; yyx < yyxend; ++yyx)
          if (yycheck_[yyx + yyn] == yyx && yyx != symbol_kind::S_YYerror
              && !yy_table_value_is_error_ (yytable_[yyx + yyn]))
            {
              if (!yyarg)
                ++yycount;
              else if (yycount == yyargn)
                return 0;
              else
                yyarg[yycount++] = YY_CAST (symbol_kind_type, yyx);
            }
      }

    if (yyarg && yycount == 0 && 0 < yyargn)
      yyarg[0] = symbol_kind::S_YYEMPTY;
    return yycount;
  }






  int
  parser::yy_syntax_error_arguments_ (const context& yyctx,
                                                 symbol_kind_type yyarg[], int yyargn) const
  {
    /* There are many possibilities here to consider:
       - If this state is a consistent state with a default action, then
         the only way this function was invoked is if the default action
         is an error action.  In that case, don't check for expected
         tokens because there are none.
       - The only way there can be no lookahead present (in yyla) is
         if this state is a consistent state with a default action.
         Thus, detecting the absence of a lookahead is sufficient to
         determine that there is no unexpected or expected token to
         report.  In that case, just report a simple "syntax error".
       - Don't assume there isn't a lookahead just because this state is
         a consistent state with a default action.  There might have
         been a previous inconsistent state, consistent state with a
         non-default action, or user semantic action that manipulated
         yyla.  (However, yyla is currently not documented for users.)
       - Of course, the expected token list depends on states to have
         correct lookahead information, and it depends on the parser not
         to perform extra reductions after fetching a lookahead from the
         scanner and before detecting a syntax error.  Thus, state merging
         (from LALR or IELR) and default reductions corrupt the expected
         token list.  However, the list is correct for canonical LR with
         one exception: it will still contain any token that will not be
         accepted due to an error action in a later state.
    */

    if (!yyctx.lookahead ().empty ())
      {
        if (yyarg)
          yyarg[0] = yyctx.token ();
        int yyn = yyctx.expected_tokens (yyarg ? yyarg + 1 : yyarg, yyargn - 1);
        return yyn + 1;
      }
    return 0;
  }

  // Generate an error message.
  std::string
  parser::yysyntax_error_ (const context& yyctx) const
  {
    // Its maximum.
    enum { YYARGS_MAX = 5 };
    // Arguments of yyformat.
    symbol_kind_type yyarg[YYARGS_MAX];
    int yycount = yy_syntax_error_arguments_ (yyctx, yyarg, YYARGS_MAX);

    char const* yyformat = YY_NULLPTR;
    switch (yycount)
      {
#define YYCASE_(N, S)                         \
        case N:                               \
          yyformat = S;                       \
        break
      default: // Avoid compiler warnings.
        YYCASE_ (0, YY_("syntax error"));
        YYCASE_ (1, YY_("syntax error, unexpected %s"));
        YYCASE_ (2, YY_("syntax error, unexpected %s, expecting %s"));
        YYCASE_ (3, YY_("syntax error, unexpected %s, expecting %s or %s"));
        YYCASE_ (4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
        YYCASE_ (5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
#undef YYCASE_
      }

    std::string yyres;
    // Argument number.
    std::ptrdiff_t yyi = 0;
    for (char const* yyp = yyformat; *yyp; ++yyp)
      if (yyp[0] == '%' && yyp[1] == 's' && yyi < yycount)
        {
          yyres += symbol_name (yyarg[yyi++]);
          ++yyp;
        }
      else
        yyres += *yyp;
    return yyres;
  }


  const short parser::yypact_ninf_ = -422;

  const short parser::yytable_ninf_ = -304;

  const short
  parser::yypact_[] =
  {
      44,   111,    27,   121,  -422,  -422,  -422,  -422,  -422,  -422,
      42,    79,    61,  -422,  -422,   103,   103,   103,   104,  2472,
    2472,  2472,   136,  -422,  -422,  -422,  -422,  -422,  -422,  -422,
    -422,  -422,  -422,  -422,  -422,  -422,  -422,  -422,  -422,  -422,
    -422,  -422,  -422,  -422,  -422,  -422,  -422,  -422,  -422,  -422,
    -422,  -422,  -422,  -422,  -422,  -422,  -422,  -422,  -422,  -422,
    -422,  -422,   201,  -422,  -422,  -422,  -422,  -422,  -422,  -422,
     208,  -422,  -422,   107,   138,   145,  -422,  2563,  2563,   -76,
    2563,  2381,   128,  -422,  -422,  -422,  -422,   238,   253,  -422,
    -422,  -422,  -422,  -422,  -422,  -422,  2563,  -422,   260,  -422,
    -422,   971,  -422,  1685,  -422,  1900,  -422,  -422,    40,  2290,
     240,  1685,  -422,  1685,  1685,  1685,  1090,   257,  -422,  -422,
    -422,  -422,   268,  -422,   275,   294,  1685,  -422,   310,   321,
     326,  -422,  -422,  -422,  -422,  -422,  -422,   231,  -422,  -422,
    -422,  -422,   241,   328,  -422,  -422,  -422,  -422,  -422,  -422,
    3281,  2901,  -422,   245,     5,  -422,   114,  -422,   -10,  -422,
     -15,  -422,    41,   -77,   246,  -422,  -422,  -422,  1685,   -26,
     493,  1685,  3391,     7,   -76,  -422,  1685,   614,  1685,  1685,
    1685,  1685,  1685,  1685,  1685,  1685,  1685,  1685,  1685,  1685,
    1685,  1685,  1685,  1685,  1685,  1685,  1685,  1685,  1685,  1685,
     -76,  1685,  1996,  1209,  -422,  1685,  1685,    39,  -422,  1685,
    1685,  -422,  -422,  -422,   171,  1685,   202,   216,  -422,  -422,
     249,  -422,  -422,   331,   -76,  1804,   309,   259,   252,   263,
    2563,   252,   311,    76,   341,   270,   276,   348,   312,  -422,
    -422,   256,  -422,    -1,  -422,  -422,  2204,  1685,  -422,  1685,
      -6,  2981,   349,   352,   350,   353,   357,  3281,  -422,   360,
    1685,   255,   215,   215,   158,   158,   130,   158,   130,   323,
     369,   369,   290,   290,   290,   290,   369,   369,   130,   130,
     323,   323,  3391,  3011,  -422,   182,   733,   232,  -422,   302,
    1328,   369,   254,   442,  1685,  1685,  2092,  1685,  1685,  -422,
    1685,  3311,  2931,  1685,  -422,  -422,  -422,  -422,  -422,     5,
    1685,  -422,  1685,  -422,  -422,  -422,  -422,  -422,  -422,  -422,
     252,   325,  -422,   -12,   366,  -422,   367,  1685,   368,   370,
    1685,  -422,  -422,   -77,  -422,  1685,  3091,  2234,  1685,  -422,
    2563,   258,   269,  -422,   281,   -76,  -422,   282,  -422,  1685,
    1685,  -422,   285,   371,  1685,  2563,  1685,   317,  1685,  1685,
    3171,  3116,   852,   235,  -422,  3416,  3466,  3490,  1685,  3281,
     382,  2676,  2706,  -422,    -5,   252,  2381,    73,  1685,  2791,
    2381,  1685,   288,  -422,  3281,  -422,  1685,  3201,   389,   396,
     397,   399,  -422,  -422,   369,   369,  -422,  -422,   289,   401,
    -422,  -422,  1685,   369,   369,  1685,  1685,  -422,   303,   402,
    1685,  2563,  1685,  1685,  1685,   369,  -422,  -422,  -422,  -422,
    -422,  -422,  -422,  -422,   338,  -422,   304,   335,   -76,    50,
     -31,  -422,    83,  -422,  2821,   252,   308,   163,   252,  3281,
    -422,  -422,  -422,  -422,  -422,  -422,  1447,  -422,   369,   369,
    -422,  -422,   316,   405,  -422,   369,   369,   369,  -422,  -422,
    2381,   -18,  -422,   362,   252,    18,    19,    36,   373,    60,
    -422,    53,  -422,   347,   252,   438,  -422,  -422,   319,  -422,
    1566,  -422,  -422,  -422,   -17,  -422,  -422,   416,  -422,    78,
    -422,   418,  -422,    86,  -422,   424,  -422,   100,   -16,   387,
     252,  -422,  -422,  -422,  2563,  -422,   252,  -422,  -422,   324,
    -422,  -422,  -422,  -422,  -422,  -422,  -422,  -422,  -422,  -422,
    -422,  -422,  -422,    57,  -422,   366,  -422,  -422,  -422,  -422,
      93,   410,    97,  -422,   415
  };

  const short
  parser::yydefact_[] =
  {
       0,   194,     0,     2,     4,     5,     6,   210,   211,   195,
       0,     0,     0,     1,     3,   189,   189,   189,     0,     0,
       0,     0,     0,    18,    19,    20,    21,    22,    23,    24,
      61,    60,    62,    25,    26,    27,    28,    29,    30,    31,
      32,    35,    37,    36,    33,    34,    38,    39,    40,    41,
      42,    43,    44,    45,    46,    47,    48,    49,    50,    51,
      52,    53,    55,    54,    56,    57,    58,    16,    64,    17,
      63,    59,   200,     0,     0,     0,   190,     0,     0,     0,
       0,     0,     0,    55,    63,   199,   198,   205,     0,    67,
      66,    68,    69,    71,    70,    65,   225,   250,   302,   188,
     304,     0,   208,     0,    76,    78,   226,   252,   255,   255,
       0,     0,   206,     0,     0,     0,     0,    23,    14,    13,
      15,    12,    32,   130,    34,    38,     0,    10,    43,    45,
      46,    11,     7,     8,     9,   172,   170,   175,   171,   176,
     177,   182,     0,     0,   178,   183,   184,   185,   186,   187,
     126,   191,   202,     0,     0,    77,     0,   251,   230,   250,
       0,   299,   255,   217,     0,    82,    81,    83,     0,     0,
       0,     0,    84,     0,     0,   207,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   139,     0,     0,     0,   140,     0,
       0,   192,   193,   201,   196,     0,     0,     0,    75,    74,
       0,   257,   256,     0,     0,     0,     0,     0,   219,     0,
       0,   219,     0,   255,     0,     0,     0,     0,   255,   301,
     213,     0,   214,   218,   305,   179,     0,     0,   165,     0,
       0,     0,     0,     0,     0,     0,   174,   127,   137,     0,
       0,     0,    91,    92,    88,    89,    95,    90,    96,    85,
     101,   102,    99,   100,    97,    98,   103,   104,    93,    94,
      86,    87,   108,     0,   181,   111,     0,    63,   148,     0,
       0,   105,   110,   112,     0,     0,     0,     0,     0,   141,
       0,   109,   113,     0,   204,   203,    72,    73,    79,     0,
       0,   245,     0,   243,   240,   241,   239,   242,   238,   231,
     219,     0,   235,   191,   260,   236,     0,     0,     0,     0,
       0,   300,   212,     0,   216,     0,     0,     0,     0,   163,
       0,     0,     0,   166,     0,     0,   138,     0,   135,     0,
       0,   144,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   115,     0,    63,   156,   114,   116,   117,     0,   197,
       0,     0,     0,   234,     0,   219,     0,   280,     0,     0,
       0,     0,     0,   215,   160,   164,     0,     0,     0,     0,
       0,     0,   173,   136,   142,   119,   146,   145,     0,    63,
     147,   106,     0,   118,   120,     0,     0,   152,     0,     0,
       0,     0,     0,     0,     0,   121,    80,   237,   244,   221,
     222,   223,   224,   220,   232,   258,     0,   290,     0,     0,
       0,   278,   281,   246,     0,   219,     0,     0,   219,   161,
     162,   180,   168,   169,   167,   151,     0,   107,   143,   123,
     154,   153,     0,    63,   155,   122,   124,   125,   233,   261,
       0,     0,   277,   293,   219,     0,     0,     0,   284,     0,
     279,   227,   297,     0,   219,     0,   296,   149,     0,   159,
       0,   259,   288,   289,     0,   247,   264,     0,   265,     0,
     274,     0,   275,     0,   269,     0,   270,     0,     0,   287,
     219,   228,   229,   249,     0,   294,   219,   150,   157,     0,
     291,   292,   266,   263,   262,   276,   273,   272,   271,   268,
     267,   282,   283,     0,   248,   260,   295,   158,   285,   286,
     280,     0,   281,   298,     0
  };

  const short
  parser::yypgoto_[] =
  {
    -422,  -422,  -422,   247,   -19,   -13,   -68,  -358,   248,   157,
    -422,   131,  -422,  -422,  -422,  -108,  -422,  -422,  -422,  -422,
    -422,   305,  -422,  -422,   234,  -269,   108,   151,  -422,  -422,
     167,   261,  -310,  -422,  -422,  -422,  -422,  -227,  -422,  -422,
    -216,  -422,  -422,  -422,  -422,   318,   377,  -422,  -104,    98,
     -46,  -421,   -50,   -48,  -143,  -422,  -422,  -422
  };

  const short
  parser::yydefgoto_[] =
  {
       0,     2,     3,   136,   137,   138,    72,    96,   219,   220,
     105,   106,   139,   140,   141,   142,   143,   144,   145,   146,
     147,   169,   148,   149,   150,   100,    19,   213,    11,   304,
      73,   152,   153,     4,   102,     5,    12,   242,   243,   244,
     322,   107,   503,   232,   157,   108,    97,    98,   160,   426,
     377,   431,   432,   433,   161,   162,   110,     6
  };

  const short
  parser::yytable_[] =
  {
      70,    70,    70,   164,   158,   333,    71,    71,    71,    85,
      86,   470,    88,   216,   217,   325,   334,   353,   425,   239,
     382,   465,   425,   211,   419,   240,   234,    13,   104,   247,
     248,   223,   224,   482,   510,   521,   252,   155,   241,   225,
      67,   212,   466,    69,  -253,  -303,  -253,   238,   235,   338,
     339,   483,   511,   522,   420,   226,   486,   490,    84,    84,
      87,    84,    94,   421,    71,    71,   253,    71,    95,   261,
     227,   437,   228,   236,   494,   254,   294,    84,   229,   467,
    -254,   230,  -254,    71,   156,   156,    84,   249,   422,     1,
      94,   423,    71,   409,   237,   331,    95,   487,   491,   231,
     463,   240,   481,   255,   373,   295,   383,   249,   528,   296,
     499,   470,   488,   492,   241,   495,   297,   298,   489,   493,
     156,   299,   218,   427,    20,    21,   529,   513,    14,   158,
     496,   300,   464,   468,   288,   516,   497,   222,   178,   179,
     180,   181,   500,   427,   183,    15,   185,   468,    81,   519,
      16,   428,   347,   429,   501,   256,   430,   196,   197,   424,
     514,   428,   324,   469,    17,   502,   430,   474,   517,   215,
      18,   428,   200,   531,   185,   428,   430,   534,   352,    82,
     430,   284,   520,   287,    22,   196,   197,    74,    75,    71,
     178,   179,   180,   181,    76,   182,   183,   184,   185,   475,
     200,   188,   189,   190,   191,   311,    77,   194,   195,   196,
     197,    84,   317,    78,  -209,     7,     8,    71,    79,   472,
       9,    80,   476,    10,   200,   180,   181,    99,   364,   183,
      67,   185,   221,    69,  -128,   354,   174,   355,   410,   350,
     411,   101,   196,   197,   163,   175,   398,   176,   485,   214,
     245,   215,   176,   308,   408,   309,   103,   200,   505,   348,
     171,   176,   178,   179,   180,   181,   109,   182,   183,   184,
     185,  -129,   104,   188,   189,   190,   191,   363,  -131,   194,
     195,   196,   197,    71,   524,   303,   393,   400,   176,   396,
     526,   176,   438,   445,   215,   176,   200,  -132,   178,   179,
     180,   181,   452,   182,   183,   184,   185,   450,   459,   176,
     460,   358,   473,   173,   460,   194,   195,   196,   197,   306,
     479,    84,   176,   507,  -133,   176,   392,    71,   527,  -134,
     176,   177,   200,   307,   310,   321,   399,   151,   478,   323,
     319,   320,    71,   454,   327,   326,   328,   165,   166,   167,
     170,   330,   329,   332,   343,   341,   156,    94,   342,   344,
     172,    94,   345,    95,   346,   200,   356,    95,   374,   376,
     378,   380,   509,   381,   458,   397,   389,   178,   179,   180,
     181,   402,   182,   183,   184,   185,   416,   390,   188,   189,
     190,   191,   453,   441,   194,   195,   196,   197,    71,   391,
     442,   443,   246,   444,   446,   251,   451,   461,   480,   462,
     257,   200,   262,   263,   264,   265,   266,   267,   268,   269,
     270,   271,   272,   273,   274,   275,   276,   277,   278,   279,
     280,   281,   282,   283,   484,   285,   525,   291,   504,   292,
     293,    94,   506,   301,   302,   498,   512,    95,   515,   151,
     178,   179,   180,   181,   518,   182,   183,   184,   185,   523,
     463,   188,   189,   190,   191,   499,   370,   194,   195,   196,
     197,   388,   316,   318,   375,   250,   305,   233,   436,   530,
     532,   336,   533,   337,   200,    84,   159,     0,     0,     0,
       0,    71,     0,     0,     0,     0,     0,     0,     0,   359,
       0,   178,   179,   180,   181,     0,   182,   183,   184,   185,
     186,   187,   188,   189,   190,   191,   192,   193,   194,   195,
     196,   197,     0,     0,   172,   198,     0,     0,   360,   361,
     199,   365,   366,     0,   367,   200,     0,   369,     0,     0,
       0,     0,     0,     0,   371,     0,   372,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   201,
       0,   379,     0,   202,   151,     0,     0,   203,   204,   384,
     205,   206,   387,   207,   208,     0,     0,   209,     0,     0,
       0,     0,     0,   394,   395,   210,     0,     0,     0,     0,
     401,     0,   403,   404,     0,     0,     0,     0,     0,     0,
       0,     0,   415,     0,     0,     0,   168,     0,     0,     0,
       0,     0,   434,     0,     0,   151,     0,   111,   258,     0,
     439,     0,   113,   114,   259,     0,   115,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   447,     0,     0,   448,
     449,     0,     0,    23,    24,    25,   455,   456,   457,    26,
       0,     0,    27,   116,   117,     0,     0,    29,     0,     0,
     118,   119,   120,     0,     0,    33,     0,    34,   260,     0,
      35,     0,     0,    36,   121,    37,    38,     0,     0,    39,
     122,   123,    41,    42,     0,     0,    43,     0,     0,     0,
      44,   124,   125,    47,   126,     0,   127,     0,     0,    48,
      49,    50,     0,   128,    52,     0,   129,   130,    55,    56,
      57,    58,    59,     0,     0,    60,    61,     0,    83,    63,
       0,   131,    64,     0,     0,     0,    65,     0,     0,    66,
      67,   132,   133,    69,   134,   135,   111,   351,     0,     0,
       0,   113,   114,     0,     0,   115,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    23,    24,    25,     0,     0,     0,    26,     0,
       0,    27,   116,   117,     0,     0,    29,     0,     0,   118,
     119,   120,     0,     0,    33,     0,    34,     0,     0,    35,
       0,     0,    36,   121,    37,    38,     0,     0,    39,   122,
     123,    41,    42,     0,     0,    43,     0,     0,     0,    44,
     124,   125,    47,   126,     0,   127,     0,     0,    48,    49,
      50,     0,   128,    52,     0,   129,   130,    55,    56,    57,
      58,    59,    99,     0,    60,    61,     0,    83,    63,     0,
     131,    64,     0,     0,     0,    65,     0,     0,    66,    67,
     132,   133,    69,   134,   135,   111,   407,     0,     0,     0,
     113,   114,     0,     0,   115,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    23,    24,    25,     0,     0,     0,    26,     0,     0,
      27,   116,   117,     0,     0,    29,     0,     0,   118,   119,
     120,     0,     0,    33,     0,    34,     0,     0,    35,     0,
       0,    36,   121,    37,    38,     0,     0,    39,   122,   123,
      41,    42,     0,     0,    43,     0,     0,     0,    44,   124,
     125,    47,   126,     0,   127,     0,     0,    48,    49,    50,
       0,   128,    52,     0,   129,   130,    55,    56,    57,    58,
      59,    99,     0,    60,    61,     0,    83,    63,     0,   131,
      64,     0,     0,     0,    65,     0,     0,    66,    67,   132,
     133,    69,   134,   135,   111,   112,     0,     0,     0,   113,
     114,     0,     0,   115,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      23,    24,    25,     0,     0,     0,    26,     0,     0,    27,
     116,   117,     0,     0,    29,     0,     0,   118,   119,   120,
       0,     0,    33,     0,    34,     0,     0,    35,     0,     0,
      36,   121,    37,    38,     0,     0,    39,   122,   123,    41,
      42,     0,     0,    43,     0,     0,     0,    44,   124,   125,
      47,   126,     0,   127,     0,     0,    48,    49,    50,     0,
     128,    52,     0,   129,   130,    55,    56,    57,    58,    59,
       0,     0,    60,    61,     0,    83,    63,     0,   131,    64,
       0,     0,     0,    65,     0,     0,    66,    67,   132,   133,
      69,   134,   135,   111,     0,     0,     0,     0,   113,   114,
       0,     0,   115,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    23,
      24,    25,     0,     0,     0,    26,     0,     0,    27,   116,
     117,     0,     0,    29,     0,     0,   118,   119,   120,     0,
       0,    33,     0,    34,     0,     0,    35,     0,     0,    36,
     121,    37,    38,     0,     0,    39,   122,   123,    41,    42,
       0,     0,    43,     0,     0,     0,    44,   124,   125,    47,
     126,     0,   127,     0,     0,    48,    49,    50,     0,   128,
      52,     0,   129,   130,    55,    56,    57,    58,    59,     0,
       0,    60,    61,     0,    83,    63,     0,   131,    64,     0,
       0,     0,    65,   168,     0,    66,    67,   132,   133,    69,
     134,   135,   111,     0,     0,     0,     0,   113,   114,     0,
       0,   115,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    23,    24,
      25,     0,     0,     0,    26,     0,     0,    27,   116,   117,
       0,     0,    29,     0,     0,   118,   119,   120,     0,     0,
      33,     0,    34,   289,     0,    35,     0,     0,    36,   121,
      37,    38,     0,     0,    39,   122,   123,    41,    42,     0,
       0,    43,     0,     0,     0,    44,   124,   125,    47,   290,
       0,   127,     0,     0,    48,    49,    50,     0,   128,    52,
       0,   129,   130,    55,    56,    57,    58,    59,     0,     0,
      60,    61,     0,    83,    63,     0,   131,    64,     0,     0,
       0,    65,     0,     0,    66,    67,   132,   133,    69,   134,
     135,   111,     0,     0,     0,     0,   113,   114,     0,     0,
     115,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    23,    24,    25,
       0,     0,     0,    26,     0,     0,    27,   116,   117,     0,
       0,    29,     0,     0,   118,   119,   120,     0,     0,    33,
       0,    34,   357,     0,    35,     0,     0,    36,   121,    37,
      38,     0,     0,    39,   122,   123,    41,    42,     0,     0,
      43,     0,     0,     0,    44,   124,   125,    47,   126,     0,
     127,     0,     0,    48,    49,    50,     0,   128,    52,     0,
     129,   130,    55,    56,    57,    58,    59,     0,     0,    60,
      61,     0,    83,    63,     0,   131,    64,     0,     0,     0,
      65,     0,     0,    66,    67,   132,   133,    69,   134,   135,
     111,   477,     0,     0,     0,   113,   114,     0,     0,   115,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    23,    24,    25,     0,
       0,     0,    26,     0,     0,    27,   116,   117,     0,     0,
      29,     0,     0,   118,   119,   120,     0,     0,    33,     0,
      34,     0,     0,    35,     0,     0,    36,   121,    37,    38,
       0,     0,    39,   122,   123,    41,    42,     0,     0,    43,
       0,     0,     0,    44,   124,   125,    47,   126,     0,   127,
       0,     0,    48,    49,    50,     0,   128,    52,     0,   129,
     130,    55,    56,    57,    58,    59,     0,     0,    60,    61,
       0,    83,    63,     0,   131,    64,     0,     0,     0,    65,
       0,     0,    66,    67,   132,   133,    69,   134,   135,   111,
     508,     0,     0,     0,   113,   114,     0,     0,   115,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    23,    24,    25,     0,     0,
       0,    26,     0,     0,    27,   116,   117,     0,     0,    29,
       0,     0,   118,   119,   120,     0,     0,    33,     0,    34,
       0,     0,    35,     0,     0,    36,   121,    37,    38,     0,
       0,    39,   122,   123,    41,    42,     0,     0,    43,     0,
       0,     0,    44,   124,   125,    47,   126,     0,   127,     0,
       0,    48,    49,    50,     0,   128,    52,     0,   129,   130,
      55,    56,    57,    58,    59,     0,     0,    60,    61,     0,
      83,    63,     0,   131,    64,     0,     0,     0,    65,     0,
       0,    66,    67,   132,   133,    69,   134,   135,   111,     0,
       0,     0,     0,   113,   114,     0,     0,   115,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    23,    24,    25,     0,     0,     0,
      26,     0,     0,    27,   116,   117,     0,     0,    29,     0,
       0,   118,   119,   120,     0,     0,    33,     0,    34,     0,
       0,    35,     0,     0,    36,   121,    37,    38,     0,     0,
      39,   122,   123,    41,    42,     0,     0,    43,     0,     0,
       0,    44,   124,   125,    47,   126,     0,   127,     0,     0,
      48,    49,    50,     0,   128,    52,     0,   129,   130,    55,
      56,    57,    58,    59,     0,     0,    60,    61,     0,    83,
      63,     0,   131,    64,     0,     0,     0,    65,     0,     0,
      66,    67,   132,   133,    69,   134,   135,   312,     0,     0,
       0,     0,   216,   217,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    23,    24,    25,     0,     0,     0,    26,
       0,     0,    27,     0,    28,     0,     0,    29,     0,     0,
     118,   119,   120,     0,     0,    33,     0,    34,     0,     0,
      35,     0,     0,    36,   121,    37,    38,     0,     0,    39,
      40,   313,    41,    42,     0,     0,    43,     0,     0,     0,
      44,    45,    46,    47,     0,     0,   127,     0,     0,    48,
      49,    50,     0,    51,    52,     0,    53,    54,    55,    56,
      57,    58,    59,   154,     0,    60,    61,     0,    83,    63,
       0,   131,    64,     0,     0,     0,    65,     0,     0,    66,
     314,   132,   133,   315,   134,     0,     0,     0,     0,    23,
      24,    25,     0,     0,     0,    26,     0,     0,    27,     0,
      28,     0,     0,    29,     0,     0,    30,    31,    32,     0,
       0,    33,     0,    34,     0,     0,    35,     0,     0,    36,
       0,    37,    38,     0,     0,    39,    40,     0,    41,    42,
       0,     0,    43,     0,     0,     0,    44,    45,    46,    47,
       0,     0,     0,     0,     0,    48,    49,    50,     0,    51,
      52,     0,    53,    54,    55,    56,    57,    58,    59,   286,
       0,    60,    61,     0,    83,    63,     0,     0,    64,     0,
       0,     0,    65,     0,     0,    66,    67,     0,    68,    69,
       0,     0,     0,     0,     0,    23,    24,    25,     0,     0,
       0,    26,     0,     0,    27,     0,    28,     0,     0,    29,
       0,     0,    30,    31,    32,     0,     0,    33,     0,    34,
       0,     0,    35,     0,     0,    36,     0,    37,    38,     0,
       0,    39,    40,     0,    41,    42,     0,     0,    43,     0,
       0,     0,    44,    45,    46,    47,     0,     0,     0,     0,
       0,    48,    49,    50,     0,    51,    52,     0,    53,    54,
      55,    56,    57,    58,    59,   362,     0,    60,    61,     0,
      83,    63,     0,     0,    64,     0,     0,     0,    65,     0,
       0,    66,    67,     0,    68,    69,     0,     0,     0,     0,
       0,    23,    24,    25,     0,     0,     0,    26,     0,     0,
      27,     0,    28,     0,     0,    29,     0,     0,    30,    31,
      32,     0,     0,    33,     0,    34,     0,     0,    35,     0,
       0,    36,     0,    37,    38,     0,     0,    39,    40,     0,
      41,    42,     0,     0,    43,     0,     0,     0,    44,    45,
      46,    47,     0,     0,     0,     0,     0,    48,    49,    50,
       0,    51,    52,     0,    53,    54,    55,    56,    57,    58,
      59,     0,     0,    60,    61,     0,    83,    63,     0,     0,
      64,     0,     0,     0,    65,     0,     0,    66,    67,     0,
      68,    69,   178,   179,   180,   181,     0,   182,   183,   184,
     185,   186,   187,   188,   189,   190,   191,   192,   193,   194,
     195,   196,   197,     0,     0,     0,   198,     0,     0,     0,
       0,   199,   178,   179,   180,   181,   200,   182,   183,   184,
     185,   186,   187,   188,   189,   190,   191,   192,   193,   194,
     195,   196,   197,     0,     0,     0,   198,     0,     0,     0,
     201,   199,     0,     0,   202,     0,   200,     0,   203,   204,
       0,   205,   206,     0,   207,   208,     0,     0,   209,     0,
       0,     0,     0,     0,     0,     0,   210,     0,     0,     0,
     201,     0,     0,     0,   202,     0,     0,     0,   203,   204,
     335,   205,   206,     0,   207,   208,     0,     0,   209,    23,
      24,    25,     0,     0,     0,    26,   210,     0,    27,     0,
      28,     0,     0,    29,   156,     0,    89,    90,    91,     0,
     386,    33,     0,    34,     0,     0,    35,     0,     0,    36,
       0,    37,    38,     0,     0,    39,    40,    92,    41,    42,
       0,     0,    43,     0,     0,     0,    44,    45,    46,    47,
       0,     0,     0,     0,     0,    48,    49,    50,     0,    51,
      52,     0,    53,    54,    55,    56,    57,    58,    59,     0,
       0,    60,    61,     0,    83,    63,     0,     0,    64,     0,
       0,     0,    65,     0,     0,    66,    67,     0,    93,    69,
      23,    24,    25,     0,     0,     0,    26,     0,     0,    27,
       0,    28,     0,     0,    29,     0,     0,    89,    90,    91,
       0,     0,    33,     0,    34,     0,     0,    35,     0,     0,
      36,     0,    37,    38,     0,     0,    39,    40,    92,    41,
      42,     0,     0,    43,     0,     0,     0,    44,    45,    46,
      47,     0,     0,     0,     0,     0,    48,    49,    50,     0,
      51,    52,     0,    53,    54,    55,    56,    57,    58,    59,
       0,     0,    60,    61,     0,    83,    63,     0,     0,    64,
       0,     0,     0,    65,     0,     0,    66,    67,     0,    93,
      69,    23,    24,    25,     0,     0,     0,    26,     0,     0,
      27,     0,    28,     0,     0,    29,     0,     0,    30,    31,
      32,     0,     0,    33,     0,    34,     0,     0,    35,     0,
       0,    36,     0,    37,    38,     0,     0,    39,    40,     0,
      41,    42,     0,     0,    43,     0,     0,     0,    44,    45,
      46,    47,     0,     0,     0,     0,     0,    48,    49,    50,
       0,    51,    52,     0,    53,    54,    55,    56,    57,    58,
      59,     0,     0,    60,    61,     0,    62,    63,     0,     0,
      64,     0,     0,     0,    65,     0,     0,    66,    67,     0,
      68,    69,    23,    24,    25,     0,     0,     0,    26,     0,
       0,    27,     0,    28,     0,     0,    29,     0,     0,    30,
      31,    32,     0,     0,    33,     0,    34,     0,     0,    35,
       0,     0,    36,     0,    37,    38,     0,     0,    39,    40,
       0,    41,    42,     0,     0,    43,     0,     0,     0,    44,
      45,    46,    47,     0,     0,     0,     0,     0,    48,    49,
      50,     0,    51,    52,     0,    53,    54,    55,    56,    57,
      58,    59,     0,     0,    60,    61,     0,    83,    63,     0,
       0,    64,     0,     0,     0,    65,     0,     0,    66,    67,
     417,    68,    69,     0,   178,   179,   180,   181,     0,   182,
     183,   184,   185,   186,   187,   188,   189,   190,   191,   192,
     193,   194,   195,   196,   197,     0,     0,     0,   198,     0,
     418,     0,     0,   199,   178,   179,   180,   181,   200,   182,
     183,   184,   185,   186,   187,   188,   189,   190,   191,   192,
     193,   194,   195,   196,   197,     0,     0,     0,   198,     0,
       0,     0,   201,   199,     0,     0,   202,     0,   200,     0,
     203,   204,     0,   205,   206,     0,   207,   208,     0,     0,
     209,     0,     0,     0,     0,     0,     0,     0,   210,     0,
       0,     0,   201,     0,     0,     0,   202,     0,     0,     0,
     203,   204,     0,   205,   206,     0,   207,   208,     0,     0,
     209,     0,     0,     0,     0,   435,     0,     0,   210,   178,
     179,   180,   181,     0,   182,   183,   184,   185,   186,   187,
     188,   189,   190,   191,   192,   193,   194,   195,   196,   197,
       0,     0,     0,   198,     0,   471,     0,     0,   199,   178,
     179,   180,   181,   200,   182,   183,   184,   185,   186,   187,
     188,   189,   190,   191,   192,   193,   194,   195,   196,   197,
       0,     0,     0,   198,     0,     0,     0,   201,   199,     0,
       0,   202,     0,   200,     0,   203,   204,     0,   205,   206,
       0,   207,   208,     0,     0,   209,     0,     0,     0,     0,
       0,     0,     0,   210,     0,     0,     0,   201,     0,     0,
       0,   202,     0,     0,     0,   203,   204,     0,   205,   206,
       0,   207,   208,     0,     0,   209,     0,     0,     0,   178,
     179,   180,   181,   210,   182,   183,   184,   185,   186,   187,
     188,   189,   190,   191,   192,   193,   194,   195,   196,   197,
       0,     0,     0,   198,     0,     0,   211,     0,   199,   178,
     179,   180,   181,   200,   182,   183,   184,   185,     0,     0,
     188,   189,   190,   191,   212,     0,   194,   195,   196,   197,
       0,     0,     0,     0,     0,     0,     0,   201,     0,     0,
       0,   202,     0,   200,     0,   203,   204,     0,   205,   206,
       0,   207,   208,     0,     0,   209,     0,     0,   368,   178,
     179,   180,   181,   210,   182,   183,   184,   185,   186,   187,
     188,   189,   190,   191,   192,   193,   194,   195,   196,   197,
       0,     0,     0,   198,     0,   340,     0,     0,   199,   178,
     179,   180,   181,   200,   182,   183,   184,   185,   186,   187,
     188,   189,   190,   191,   192,   193,   194,   195,   196,   197,
       0,     0,     0,   198,   349,     0,     0,   201,   199,     0,
       0,   202,     0,   200,     0,   203,   204,     0,   205,   206,
       0,   207,   208,     0,     0,   209,     0,     0,     0,     0,
       0,     0,     0,   210,     0,     0,     0,   201,     0,     0,
       0,   202,     0,     0,     0,   203,   204,     0,   205,   206,
       0,   207,   208,     0,     0,   209,     0,     0,     0,   178,
     179,   180,   181,   210,   182,   183,   184,   185,   186,   187,
     188,   189,   190,   191,   192,   193,   194,   195,   196,   197,
       0,     0,     0,   198,   178,   179,   180,   181,   199,   182,
     183,   184,   185,   200,     0,   188,   189,   190,   191,     0,
       0,   194,   195,   196,   197,     0,     0,   385,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   201,   200,     0,
       0,   202,     0,     0,     0,   203,   204,     0,   205,   206,
       0,   207,   208,   406,     0,   209,     0,     0,     0,   178,
     179,   180,   181,   210,   182,   183,   184,   185,   186,   187,
     188,   189,   190,   191,   192,   193,   194,   195,   196,   197,
       0,     0,     0,   198,   405,     0,     0,     0,   199,   178,
     179,   180,   181,   200,   182,   183,   184,   185,   186,   187,
     188,   189,   190,   191,   192,   193,   194,   195,   196,   197,
       0,     0,     0,   198,     0,     0,     0,   201,   199,     0,
       0,   202,     0,   200,     0,   203,   204,     0,   205,   206,
       0,   207,   208,     0,     0,   209,     0,   440,     0,     0,
       0,     0,     0,   210,     0,     0,     0,   201,     0,     0,
       0,   202,     0,     0,     0,   203,   204,     0,   205,   206,
       0,   207,   208,     0,     0,   209,     0,     0,     0,   178,
     179,   180,   181,   210,   182,   183,   184,   185,   186,   187,
     188,   189,   190,   191,   192,   193,   194,   195,   196,   197,
       0,     0,     0,   198,     0,     0,     0,     0,   199,   178,
     179,   180,   181,   200,   182,   183,   184,   185,   186,   187,
     188,   189,   190,   191,   192,   193,   194,   195,   196,   197,
       0,     0,     0,   198,     0,     0,     0,   201,   199,     0,
       0,   202,     0,   200,     0,   203,   204,     0,   205,   206,
       0,   207,   208,     0,     0,   209,     0,     0,     0,     0,
       0,     0,     0,   210,     0,     0,     0,   201,     0,     0,
       0,   202,     0,     0,     0,   203,   204,     0,   205,   206,
       0,   207,   208,     0,     0,     0,     0,     0,     0,   178,
     179,   180,   181,   210,   182,   183,   184,   185,   186,   187,
     188,   189,   190,   191,   192,   193,   194,   195,   196,   197,
       0,     0,     0,     0,   178,   179,   180,   181,   199,   182,
     183,   184,   185,   200,     0,   188,   189,   190,   191,     0,
       0,   194,   195,   196,   197,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   201,   200,     0,
       0,   202,     0,     0,     0,   203,   204,     0,   205,   206,
       0,   207,   208,   412,   178,   179,   180,   181,     0,   182,
     183,   184,   185,   210,     0,   188,   189,   190,   191,     0,
       0,   194,   195,   196,   197,     0,     0,     0,   178,   179,
     180,   181,     0,   182,   183,   184,   185,     0,   200,   188,
     189,   190,   191,     0,     0,   194,   195,   196,   197,     0,
       0,     0,     0,   413,     0,     0,     0,     0,     0,     0,
       0,     0,   200,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   414
  };

  const short
  parser::yycheck_[] =
  {
      19,    20,    21,   111,   108,     6,    19,    20,    21,    77,
      78,   432,    80,     8,     9,   231,   243,   286,   376,   162,
     330,    52,   380,    35,    29,   102,    41,     0,    96,    55,
      56,    41,    42,    51,    51,    51,    29,   105,   115,    49,
     116,    53,    73,   119,     4,     4,     6,     6,    63,    55,
      56,    69,    69,    69,    59,    65,    38,    38,    77,    78,
      79,    80,    81,    68,    77,    78,    59,    80,    81,   177,
      80,   381,    82,    88,    38,    68,    37,    96,    88,   110,
       4,    91,     6,    96,    44,    44,   105,   113,    93,    45,
     109,    96,   105,   362,   109,   238,   109,    79,    79,   109,
      50,   102,   460,    96,   320,    66,   333,   113,    51,    70,
      50,   532,    94,    94,   115,    79,    77,    78,   100,   100,
      44,    82,   117,    50,    16,    17,    69,    49,     7,   233,
      94,    92,    82,    50,   202,    49,   100,   156,     8,     9,
      10,    11,    82,    50,    14,   103,    16,    50,     3,    49,
      71,    78,   260,    80,   101,   174,    83,    27,    28,   375,
      82,    78,   230,    80,   103,   112,    83,     4,    82,     6,
      67,    78,    42,    80,    16,    78,    83,    80,   286,    34,
      83,   200,    82,   202,    80,    27,    28,    20,    21,   202,
       8,     9,    10,    11,    58,    13,    14,    15,    16,    36,
      42,    19,    20,    21,    22,   224,     5,    25,    26,    27,
      28,   230,   225,     5,   103,   104,   105,   230,   111,   435,
     109,    83,   438,   112,    42,    10,    11,    99,   296,    14,
     116,    16,   118,   119,     3,     3,     5,     5,     3,    57,
       5,     3,    27,    28,     4,     4,   354,     6,   464,     4,
       4,     6,     6,     4,   362,     6,     3,    42,   474,     4,
       3,     6,     8,     9,    10,    11,     6,    13,    14,    15,
      16,     3,   340,    19,    20,    21,    22,   296,     3,    25,
      26,    27,    28,   296,   500,   114,     4,   355,     6,     4,
     506,     6,     4,     4,     6,     6,    42,     3,     8,     9,
      10,    11,   410,    13,    14,    15,    16,     4,     4,     6,
       6,    57,     4,     3,     6,    25,    26,    27,    28,   117,
       4,   340,     6,     4,     3,     6,   345,   340,     4,     3,
       6,     3,    42,   117,     3,    83,   355,   103,   446,    76,
      31,    82,   355,   411,     3,    34,    76,   113,   114,   115,
     116,     3,    76,    97,     4,     6,    44,   376,     6,     6,
     126,   380,     5,   376,     4,    42,    64,   380,    43,     3,
       3,     3,   480,     3,    36,     4,   118,     8,     9,    10,
      11,    64,    13,    14,    15,    16,     4,   118,    19,    20,
      21,    22,   411,     4,    25,    26,    27,    28,   411,   118,
       4,     4,   168,     4,     3,   171,     4,    72,     3,   428,
     176,    42,   178,   179,   180,   181,   182,   183,   184,   185,
     186,   187,   188,   189,   190,   191,   192,   193,   194,   195,
     196,   197,   198,   199,    72,   201,   504,   203,    91,   205,
     206,   460,     4,   209,   210,    72,    30,   460,    30,   215,
       8,     9,    10,    11,    30,    13,    14,    15,    16,    72,
      50,    19,    20,    21,    22,    50,   309,    25,    26,    27,
      28,   340,   225,   225,   323,   170,   215,   159,   380,   525,
     530,   247,   530,   249,    42,   504,   109,    -1,    -1,    -1,
      -1,   504,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    57,
      -1,     8,     9,    10,    11,    -1,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,    24,    25,    26,
      27,    28,    -1,    -1,   290,    32,    -1,    -1,   294,   295,
      37,   297,   298,    -1,   300,    42,    -1,   303,    -1,    -1,
      -1,    -1,    -1,    -1,   310,    -1,   312,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    66,
      -1,   327,    -1,    70,   330,    -1,    -1,    74,    75,   335,
      77,    78,   338,    80,    81,    -1,    -1,    84,    -1,    -1,
      -1,    -1,    -1,   349,   350,    92,    -1,    -1,    -1,    -1,
     356,    -1,   358,   359,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   368,    -1,    -1,    -1,   113,    -1,    -1,    -1,
      -1,    -1,   378,    -1,    -1,   381,    -1,     3,     4,    -1,
     386,    -1,     8,     9,    10,    -1,    12,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   402,    -1,    -1,   405,
     406,    -1,    -1,    29,    30,    31,   412,   413,   414,    35,
      -1,    -1,    38,    39,    40,    -1,    -1,    43,    -1,    -1,
      46,    47,    48,    -1,    -1,    51,    -1,    53,    54,    -1,
      56,    -1,    -1,    59,    60,    61,    62,    -1,    -1,    65,
      66,    67,    68,    69,    -1,    -1,    72,    -1,    -1,    -1,
      76,    77,    78,    79,    80,    -1,    82,    -1,    -1,    85,
      86,    87,    -1,    89,    90,    -1,    92,    93,    94,    95,
      96,    97,    98,    -1,    -1,   101,   102,    -1,   104,   105,
      -1,   107,   108,    -1,    -1,    -1,   112,    -1,    -1,   115,
     116,   117,   118,   119,   120,   121,     3,     4,    -1,    -1,
      -1,     8,     9,    -1,    -1,    12,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    29,    30,    31,    -1,    -1,    -1,    35,    -1,
      -1,    38,    39,    40,    -1,    -1,    43,    -1,    -1,    46,
      47,    48,    -1,    -1,    51,    -1,    53,    -1,    -1,    56,
      -1,    -1,    59,    60,    61,    62,    -1,    -1,    65,    66,
      67,    68,    69,    -1,    -1,    72,    -1,    -1,    -1,    76,
      77,    78,    79,    80,    -1,    82,    -1,    -1,    85,    86,
      87,    -1,    89,    90,    -1,    92,    93,    94,    95,    96,
      97,    98,    99,    -1,   101,   102,    -1,   104,   105,    -1,
     107,   108,    -1,    -1,    -1,   112,    -1,    -1,   115,   116,
     117,   118,   119,   120,   121,     3,     4,    -1,    -1,    -1,
       8,     9,    -1,    -1,    12,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    29,    30,    31,    -1,    -1,    -1,    35,    -1,    -1,
      38,    39,    40,    -1,    -1,    43,    -1,    -1,    46,    47,
      48,    -1,    -1,    51,    -1,    53,    -1,    -1,    56,    -1,
      -1,    59,    60,    61,    62,    -1,    -1,    65,    66,    67,
      68,    69,    -1,    -1,    72,    -1,    -1,    -1,    76,    77,
      78,    79,    80,    -1,    82,    -1,    -1,    85,    86,    87,
      -1,    89,    90,    -1,    92,    93,    94,    95,    96,    97,
      98,    99,    -1,   101,   102,    -1,   104,   105,    -1,   107,
     108,    -1,    -1,    -1,   112,    -1,    -1,   115,   116,   117,
     118,   119,   120,   121,     3,     4,    -1,    -1,    -1,     8,
       9,    -1,    -1,    12,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      29,    30,    31,    -1,    -1,    -1,    35,    -1,    -1,    38,
      39,    40,    -1,    -1,    43,    -1,    -1,    46,    47,    48,
      -1,    -1,    51,    -1,    53,    -1,    -1,    56,    -1,    -1,
      59,    60,    61,    62,    -1,    -1,    65,    66,    67,    68,
      69,    -1,    -1,    72,    -1,    -1,    -1,    76,    77,    78,
      79,    80,    -1,    82,    -1,    -1,    85,    86,    87,    -1,
      89,    90,    -1,    92,    93,    94,    95,    96,    97,    98,
      -1,    -1,   101,   102,    -1,   104,   105,    -1,   107,   108,
      -1,    -1,    -1,   112,    -1,    -1,   115,   116,   117,   118,
     119,   120,   121,     3,    -1,    -1,    -1,    -1,     8,     9,
      -1,    -1,    12,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    29,
      30,    31,    -1,    -1,    -1,    35,    -1,    -1,    38,    39,
      40,    -1,    -1,    43,    -1,    -1,    46,    47,    48,    -1,
      -1,    51,    -1,    53,    -1,    -1,    56,    -1,    -1,    59,
      60,    61,    62,    -1,    -1,    65,    66,    67,    68,    69,
      -1,    -1,    72,    -1,    -1,    -1,    76,    77,    78,    79,
      80,    -1,    82,    -1,    -1,    85,    86,    87,    -1,    89,
      90,    -1,    92,    93,    94,    95,    96,    97,    98,    -1,
      -1,   101,   102,    -1,   104,   105,    -1,   107,   108,    -1,
      -1,    -1,   112,   113,    -1,   115,   116,   117,   118,   119,
     120,   121,     3,    -1,    -1,    -1,    -1,     8,     9,    -1,
      -1,    12,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    29,    30,
      31,    -1,    -1,    -1,    35,    -1,    -1,    38,    39,    40,
      -1,    -1,    43,    -1,    -1,    46,    47,    48,    -1,    -1,
      51,    -1,    53,    54,    -1,    56,    -1,    -1,    59,    60,
      61,    62,    -1,    -1,    65,    66,    67,    68,    69,    -1,
      -1,    72,    -1,    -1,    -1,    76,    77,    78,    79,    80,
      -1,    82,    -1,    -1,    85,    86,    87,    -1,    89,    90,
      -1,    92,    93,    94,    95,    96,    97,    98,    -1,    -1,
     101,   102,    -1,   104,   105,    -1,   107,   108,    -1,    -1,
      -1,   112,    -1,    -1,   115,   116,   117,   118,   119,   120,
     121,     3,    -1,    -1,    -1,    -1,     8,     9,    -1,    -1,
      12,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    29,    30,    31,
      -1,    -1,    -1,    35,    -1,    -1,    38,    39,    40,    -1,
      -1,    43,    -1,    -1,    46,    47,    48,    -1,    -1,    51,
      -1,    53,    54,    -1,    56,    -1,    -1,    59,    60,    61,
      62,    -1,    -1,    65,    66,    67,    68,    69,    -1,    -1,
      72,    -1,    -1,    -1,    76,    77,    78,    79,    80,    -1,
      82,    -1,    -1,    85,    86,    87,    -1,    89,    90,    -1,
      92,    93,    94,    95,    96,    97,    98,    -1,    -1,   101,
     102,    -1,   104,   105,    -1,   107,   108,    -1,    -1,    -1,
     112,    -1,    -1,   115,   116,   117,   118,   119,   120,   121,
       3,     4,    -1,    -1,    -1,     8,     9,    -1,    -1,    12,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    29,    30,    31,    -1,
      -1,    -1,    35,    -1,    -1,    38,    39,    40,    -1,    -1,
      43,    -1,    -1,    46,    47,    48,    -1,    -1,    51,    -1,
      53,    -1,    -1,    56,    -1,    -1,    59,    60,    61,    62,
      -1,    -1,    65,    66,    67,    68,    69,    -1,    -1,    72,
      -1,    -1,    -1,    76,    77,    78,    79,    80,    -1,    82,
      -1,    -1,    85,    86,    87,    -1,    89,    90,    -1,    92,
      93,    94,    95,    96,    97,    98,    -1,    -1,   101,   102,
      -1,   104,   105,    -1,   107,   108,    -1,    -1,    -1,   112,
      -1,    -1,   115,   116,   117,   118,   119,   120,   121,     3,
       4,    -1,    -1,    -1,     8,     9,    -1,    -1,    12,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    29,    30,    31,    -1,    -1,
      -1,    35,    -1,    -1,    38,    39,    40,    -1,    -1,    43,
      -1,    -1,    46,    47,    48,    -1,    -1,    51,    -1,    53,
      -1,    -1,    56,    -1,    -1,    59,    60,    61,    62,    -1,
      -1,    65,    66,    67,    68,    69,    -1,    -1,    72,    -1,
      -1,    -1,    76,    77,    78,    79,    80,    -1,    82,    -1,
      -1,    85,    86,    87,    -1,    89,    90,    -1,    92,    93,
      94,    95,    96,    97,    98,    -1,    -1,   101,   102,    -1,
     104,   105,    -1,   107,   108,    -1,    -1,    -1,   112,    -1,
      -1,   115,   116,   117,   118,   119,   120,   121,     3,    -1,
      -1,    -1,    -1,     8,     9,    -1,    -1,    12,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    29,    30,    31,    -1,    -1,    -1,
      35,    -1,    -1,    38,    39,    40,    -1,    -1,    43,    -1,
      -1,    46,    47,    48,    -1,    -1,    51,    -1,    53,    -1,
      -1,    56,    -1,    -1,    59,    60,    61,    62,    -1,    -1,
      65,    66,    67,    68,    69,    -1,    -1,    72,    -1,    -1,
      -1,    76,    77,    78,    79,    80,    -1,    82,    -1,    -1,
      85,    86,    87,    -1,    89,    90,    -1,    92,    93,    94,
      95,    96,    97,    98,    -1,    -1,   101,   102,    -1,   104,
     105,    -1,   107,   108,    -1,    -1,    -1,   112,    -1,    -1,
     115,   116,   117,   118,   119,   120,   121,     3,    -1,    -1,
      -1,    -1,     8,     9,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    29,    30,    31,    -1,    -1,    -1,    35,
      -1,    -1,    38,    -1,    40,    -1,    -1,    43,    -1,    -1,
      46,    47,    48,    -1,    -1,    51,    -1,    53,    -1,    -1,
      56,    -1,    -1,    59,    60,    61,    62,    -1,    -1,    65,
      66,    67,    68,    69,    -1,    -1,    72,    -1,    -1,    -1,
      76,    77,    78,    79,    -1,    -1,    82,    -1,    -1,    85,
      86,    87,    -1,    89,    90,    -1,    92,    93,    94,    95,
      96,    97,    98,     3,    -1,   101,   102,    -1,   104,   105,
      -1,   107,   108,    -1,    -1,    -1,   112,    -1,    -1,   115,
     116,   117,   118,   119,   120,    -1,    -1,    -1,    -1,    29,
      30,    31,    -1,    -1,    -1,    35,    -1,    -1,    38,    -1,
      40,    -1,    -1,    43,    -1,    -1,    46,    47,    48,    -1,
      -1,    51,    -1,    53,    -1,    -1,    56,    -1,    -1,    59,
      -1,    61,    62,    -1,    -1,    65,    66,    -1,    68,    69,
      -1,    -1,    72,    -1,    -1,    -1,    76,    77,    78,    79,
      -1,    -1,    -1,    -1,    -1,    85,    86,    87,    -1,    89,
      90,    -1,    92,    93,    94,    95,    96,    97,    98,     3,
      -1,   101,   102,    -1,   104,   105,    -1,    -1,   108,    -1,
      -1,    -1,   112,    -1,    -1,   115,   116,    -1,   118,   119,
      -1,    -1,    -1,    -1,    -1,    29,    30,    31,    -1,    -1,
      -1,    35,    -1,    -1,    38,    -1,    40,    -1,    -1,    43,
      -1,    -1,    46,    47,    48,    -1,    -1,    51,    -1,    53,
      -1,    -1,    56,    -1,    -1,    59,    -1,    61,    62,    -1,
      -1,    65,    66,    -1,    68,    69,    -1,    -1,    72,    -1,
      -1,    -1,    76,    77,    78,    79,    -1,    -1,    -1,    -1,
      -1,    85,    86,    87,    -1,    89,    90,    -1,    92,    93,
      94,    95,    96,    97,    98,     3,    -1,   101,   102,    -1,
     104,   105,    -1,    -1,   108,    -1,    -1,    -1,   112,    -1,
      -1,   115,   116,    -1,   118,   119,    -1,    -1,    -1,    -1,
      -1,    29,    30,    31,    -1,    -1,    -1,    35,    -1,    -1,
      38,    -1,    40,    -1,    -1,    43,    -1,    -1,    46,    47,
      48,    -1,    -1,    51,    -1,    53,    -1,    -1,    56,    -1,
      -1,    59,    -1,    61,    62,    -1,    -1,    65,    66,    -1,
      68,    69,    -1,    -1,    72,    -1,    -1,    -1,    76,    77,
      78,    79,    -1,    -1,    -1,    -1,    -1,    85,    86,    87,
      -1,    89,    90,    -1,    92,    93,    94,    95,    96,    97,
      98,    -1,    -1,   101,   102,    -1,   104,   105,    -1,    -1,
     108,    -1,    -1,    -1,   112,    -1,    -1,   115,   116,    -1,
     118,   119,     8,     9,    10,    11,    -1,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    27,    28,    -1,    -1,    -1,    32,    -1,    -1,    -1,
      -1,    37,     8,     9,    10,    11,    42,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    27,    28,    -1,    -1,    -1,    32,    -1,    -1,    -1,
      66,    37,    -1,    -1,    70,    -1,    42,    -1,    74,    75,
      -1,    77,    78,    -1,    80,    81,    -1,    -1,    84,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    92,    -1,    -1,    -1,
      66,    -1,    -1,    -1,    70,    -1,    -1,    -1,    74,    75,
     106,    77,    78,    -1,    80,    81,    -1,    -1,    84,    29,
      30,    31,    -1,    -1,    -1,    35,    92,    -1,    38,    -1,
      40,    -1,    -1,    43,    44,    -1,    46,    47,    48,    -1,
     106,    51,    -1,    53,    -1,    -1,    56,    -1,    -1,    59,
      -1,    61,    62,    -1,    -1,    65,    66,    67,    68,    69,
      -1,    -1,    72,    -1,    -1,    -1,    76,    77,    78,    79,
      -1,    -1,    -1,    -1,    -1,    85,    86,    87,    -1,    89,
      90,    -1,    92,    93,    94,    95,    96,    97,    98,    -1,
      -1,   101,   102,    -1,   104,   105,    -1,    -1,   108,    -1,
      -1,    -1,   112,    -1,    -1,   115,   116,    -1,   118,   119,
      29,    30,    31,    -1,    -1,    -1,    35,    -1,    -1,    38,
      -1,    40,    -1,    -1,    43,    -1,    -1,    46,    47,    48,
      -1,    -1,    51,    -1,    53,    -1,    -1,    56,    -1,    -1,
      59,    -1,    61,    62,    -1,    -1,    65,    66,    67,    68,
      69,    -1,    -1,    72,    -1,    -1,    -1,    76,    77,    78,
      79,    -1,    -1,    -1,    -1,    -1,    85,    86,    87,    -1,
      89,    90,    -1,    92,    93,    94,    95,    96,    97,    98,
      -1,    -1,   101,   102,    -1,   104,   105,    -1,    -1,   108,
      -1,    -1,    -1,   112,    -1,    -1,   115,   116,    -1,   118,
     119,    29,    30,    31,    -1,    -1,    -1,    35,    -1,    -1,
      38,    -1,    40,    -1,    -1,    43,    -1,    -1,    46,    47,
      48,    -1,    -1,    51,    -1,    53,    -1,    -1,    56,    -1,
      -1,    59,    -1,    61,    62,    -1,    -1,    65,    66,    -1,
      68,    69,    -1,    -1,    72,    -1,    -1,    -1,    76,    77,
      78,    79,    -1,    -1,    -1,    -1,    -1,    85,    86,    87,
      -1,    89,    90,    -1,    92,    93,    94,    95,    96,    97,
      98,    -1,    -1,   101,   102,    -1,   104,   105,    -1,    -1,
     108,    -1,    -1,    -1,   112,    -1,    -1,   115,   116,    -1,
     118,   119,    29,    30,    31,    -1,    -1,    -1,    35,    -1,
      -1,    38,    -1,    40,    -1,    -1,    43,    -1,    -1,    46,
      47,    48,    -1,    -1,    51,    -1,    53,    -1,    -1,    56,
      -1,    -1,    59,    -1,    61,    62,    -1,    -1,    65,    66,
      -1,    68,    69,    -1,    -1,    72,    -1,    -1,    -1,    76,
      77,    78,    79,    -1,    -1,    -1,    -1,    -1,    85,    86,
      87,    -1,    89,    90,    -1,    92,    93,    94,    95,    96,
      97,    98,    -1,    -1,   101,   102,    -1,   104,   105,    -1,
      -1,   108,    -1,    -1,    -1,   112,    -1,    -1,   115,   116,
       4,   118,   119,    -1,     8,     9,    10,    11,    -1,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    26,    27,    28,    -1,    -1,    -1,    32,    -1,
       4,    -1,    -1,    37,     8,     9,    10,    11,    42,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    26,    27,    28,    -1,    -1,    -1,    32,    -1,
      -1,    -1,    66,    37,    -1,    -1,    70,    -1,    42,    -1,
      74,    75,    -1,    77,    78,    -1,    80,    81,    -1,    -1,
      84,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    92,    -1,
      -1,    -1,    66,    -1,    -1,    -1,    70,    -1,    -1,    -1,
      74,    75,    -1,    77,    78,    -1,    80,    81,    -1,    -1,
      84,    -1,    -1,    -1,    -1,     4,    -1,    -1,    92,     8,
       9,    10,    11,    -1,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    28,
      -1,    -1,    -1,    32,    -1,     4,    -1,    -1,    37,     8,
       9,    10,    11,    42,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    28,
      -1,    -1,    -1,    32,    -1,    -1,    -1,    66,    37,    -1,
      -1,    70,    -1,    42,    -1,    74,    75,    -1,    77,    78,
      -1,    80,    81,    -1,    -1,    84,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    92,    -1,    -1,    -1,    66,    -1,    -1,
      -1,    70,    -1,    -1,    -1,    74,    75,    -1,    77,    78,
      -1,    80,    81,    -1,    -1,    84,    -1,    -1,    -1,     8,
       9,    10,    11,    92,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    28,
      -1,    -1,    -1,    32,    -1,    -1,    35,    -1,    37,     8,
       9,    10,    11,    42,    13,    14,    15,    16,    -1,    -1,
      19,    20,    21,    22,    53,    -1,    25,    26,    27,    28,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    66,    -1,    -1,
      -1,    70,    -1,    42,    -1,    74,    75,    -1,    77,    78,
      -1,    80,    81,    -1,    -1,    84,    -1,    -1,    57,     8,
       9,    10,    11,    92,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    28,
      -1,    -1,    -1,    32,    -1,    34,    -1,    -1,    37,     8,
       9,    10,    11,    42,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    28,
      -1,    -1,    -1,    32,    33,    -1,    -1,    66,    37,    -1,
      -1,    70,    -1,    42,    -1,    74,    75,    -1,    77,    78,
      -1,    80,    81,    -1,    -1,    84,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    92,    -1,    -1,    -1,    66,    -1,    -1,
      -1,    70,    -1,    -1,    -1,    74,    75,    -1,    77,    78,
      -1,    80,    81,    -1,    -1,    84,    -1,    -1,    -1,     8,
       9,    10,    11,    92,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    28,
      -1,    -1,    -1,    32,     8,     9,    10,    11,    37,    13,
      14,    15,    16,    42,    -1,    19,    20,    21,    22,    -1,
      -1,    25,    26,    27,    28,    -1,    -1,    56,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    66,    42,    -1,
      -1,    70,    -1,    -1,    -1,    74,    75,    -1,    77,    78,
      -1,    80,    81,    57,    -1,    84,    -1,    -1,    -1,     8,
       9,    10,    11,    92,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    28,
      -1,    -1,    -1,    32,    33,    -1,    -1,    -1,    37,     8,
       9,    10,    11,    42,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    28,
      -1,    -1,    -1,    32,    -1,    -1,    -1,    66,    37,    -1,
      -1,    70,    -1,    42,    -1,    74,    75,    -1,    77,    78,
      -1,    80,    81,    -1,    -1,    84,    -1,    56,    -1,    -1,
      -1,    -1,    -1,    92,    -1,    -1,    -1,    66,    -1,    -1,
      -1,    70,    -1,    -1,    -1,    74,    75,    -1,    77,    78,
      -1,    80,    81,    -1,    -1,    84,    -1,    -1,    -1,     8,
       9,    10,    11,    92,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    28,
      -1,    -1,    -1,    32,    -1,    -1,    -1,    -1,    37,     8,
       9,    10,    11,    42,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    28,
      -1,    -1,    -1,    32,    -1,    -1,    -1,    66,    37,    -1,
      -1,    70,    -1,    42,    -1,    74,    75,    -1,    77,    78,
      -1,    80,    81,    -1,    -1,    84,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    92,    -1,    -1,    -1,    66,    -1,    -1,
      -1,    70,    -1,    -1,    -1,    74,    75,    -1,    77,    78,
      -1,    80,    81,    -1,    -1,    -1,    -1,    -1,    -1,     8,
       9,    10,    11,    92,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    28,
      -1,    -1,    -1,    -1,     8,     9,    10,    11,    37,    13,
      14,    15,    16,    42,    -1,    19,    20,    21,    22,    -1,
      -1,    25,    26,    27,    28,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    66,    42,    -1,
      -1,    70,    -1,    -1,    -1,    74,    75,    -1,    77,    78,
      -1,    80,    81,    57,     8,     9,    10,    11,    -1,    13,
      14,    15,    16,    92,    -1,    19,    20,    21,    22,    -1,
      -1,    25,    26,    27,    28,    -1,    -1,    -1,     8,     9,
      10,    11,    -1,    13,    14,    15,    16,    -1,    42,    19,
      20,    21,    22,    -1,    -1,    25,    26,    27,    28,    -1,
      -1,    -1,    -1,    57,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    42,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    57
  };

  const unsigned char
  parser::yystos_[] =
  {
       0,    45,   123,   124,   155,   157,   179,   104,   105,   109,
     112,   150,   158,     0,     7,   103,    71,   103,    67,   148,
     148,   148,    80,    29,    30,    31,    35,    38,    40,    43,
      46,    47,    48,    51,    53,    56,    59,    61,    62,    65,
      66,    68,    69,    72,    76,    77,    78,    79,    85,    86,
      87,    89,    90,    92,    93,    94,    95,    96,    97,    98,
     101,   102,   104,   105,   108,   112,   115,   116,   118,   119,
     126,   127,   128,   152,   152,   152,    58,     5,     5,   111,
      83,     3,    34,   104,   126,   128,   128,   126,   128,    46,
      47,    48,    67,   118,   126,   127,   129,   168,   169,    99,
     147,     3,   156,     3,   128,   132,   133,   163,   167,     6,
     178,     3,     4,     8,     9,    12,    39,    40,    46,    47,
      48,    60,    66,    67,    77,    78,    80,    82,    89,    92,
      93,   107,   117,   118,   120,   121,   125,   126,   127,   134,
     135,   136,   137,   138,   139,   140,   141,   142,   144,   145,
     146,   146,   153,   154,     3,   128,    44,   166,   170,   168,
     170,   176,   177,     4,   137,   146,   146,   146,   113,   143,
     146,     3,   146,     3,     5,     4,     6,     3,     8,     9,
      10,    11,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    32,    37,
      42,    66,    70,    74,    75,    77,    78,    80,    81,    84,
      92,    35,    53,   149,     4,     6,     8,     9,   117,   130,
     131,   118,   126,    41,    42,    49,    65,    80,    82,    88,
      91,   109,   165,   167,    41,    63,    88,   109,     6,   176,
     102,   115,   159,   160,   161,     4,   146,    55,    56,   113,
     143,   146,    29,    59,    68,    96,   126,   146,     4,    10,
      54,   137,   146,   146,   146,   146,   146,   146,   146,   146,
     146,   146,   146,   146,   146,   146,   146,   146,   146,   146,
     146,   146,   146,   146,   126,   146,     3,   126,   128,    54,
      80,   146,   146,   146,    37,    66,    70,    77,    78,    82,
      92,   146,   146,   114,   151,   153,   117,   117,     4,     6,
       3,   126,     3,    67,   116,   119,   125,   127,   130,    31,
      82,    83,   162,    76,   128,   162,    34,     3,    76,    76,
       3,   176,    97,     6,   159,   106,   146,   146,    55,    56,
      34,     6,     6,     4,     6,     5,     4,   137,     4,    33,
      57,     4,   137,   147,     3,     5,    64,    54,    57,    57,
     146,   146,     3,   126,   128,   146,   146,   146,    57,   146,
     131,   146,   146,   162,    43,   149,     3,   172,     3,   146,
       3,     3,   154,   159,   146,    56,   106,   146,   133,   118,
     118,   118,   126,     4,   146,   146,     4,     4,   137,   126,
     128,   146,    64,   146,   146,    33,    57,     4,   137,   147,
       3,     5,    57,    57,    57,   146,     4,     4,     4,    29,
      59,    68,    93,    96,   162,   129,   171,    50,    78,    80,
      83,   173,   174,   175,   146,     4,   171,   154,     4,   146,
      56,     4,     4,     4,     4,     4,     3,   146,   146,   146,
       4,     4,   137,   126,   128,   146,   146,   146,    36,     4,
       6,    72,   126,    50,    82,    52,    73,   110,    50,    80,
     173,     4,   162,     4,     4,    36,   162,     4,   137,     4,
       3,   129,    51,    69,    72,   162,    38,    79,    94,   100,
      38,    79,    94,   100,    38,    79,    94,   100,    72,    50,
      82,   101,   112,   164,    91,   162,     4,     4,     4,   137,
      51,    69,    30,    49,    82,    30,    49,    82,    30,    49,
      82,    51,    69,    72,   162,   128,   162,     4,    51,    69,
     172,    80,   174,   175,    80
  };

  const unsigned char
  parser::yyr1_[] =
  {
       0,   122,   123,   123,   124,   124,   124,   125,   125,   125,
     125,   125,   125,   125,   125,   125,   126,   126,   127,   127,
     127,   127,   127,   127,   127,   127,   127,   127,   127,   127,
     127,   127,   127,   127,   127,   127,   127,   127,   127,   127,
     127,   127,   127,   127,   127,   127,   127,   127,   127,   127,
     127,   127,   127,   127,   127,   127,   127,   127,   127,   128,
     128,   128,   128,   128,   128,   129,   129,   129,   129,   129,
     129,   129,   130,   130,   131,   131,   132,   132,   133,   133,
     133,   134,   134,   134,   134,   135,   135,   135,   135,   135,
     135,   135,   135,   135,   135,   135,   135,   135,   135,   135,
     135,   135,   135,   135,   135,   135,   135,   135,   135,   135,
     136,   136,   136,   136,   136,   136,   136,   136,   136,   136,
     136,   136,   136,   136,   136,   136,   137,   137,   138,   138,
     138,   138,   138,   138,   138,   139,   139,   139,   139,   140,
     140,   140,   141,   141,   142,   142,   142,   142,   142,   142,
     142,   142,   142,   142,   142,   142,   142,   142,   142,   142,
     143,   143,   144,   144,   144,   144,   145,   145,   145,   145,
     146,   146,   146,   146,   146,   146,   146,   146,   146,   146,
     146,   146,   146,   146,   146,   146,   146,   146,   147,   148,
     148,   149,   149,   149,   150,   150,   151,   151,   152,   152,
     152,   153,   154,   154,   155,   156,   156,   156,   157,   158,
     158,   158,   159,   159,   160,   160,   160,   161,   161,   162,
     162,   162,   162,   162,   162,   163,   163,   164,   164,   164,
     165,   165,   166,   166,   166,   166,   166,   166,   166,   166,
     166,   166,   166,   166,   166,   166,   166,   166,   166,   166,
     167,   167,   168,   169,   169,   170,   170,   170,   171,   171,
     172,   172,   173,   173,   173,   173,   173,   173,   173,   173,
     173,   173,   173,   173,   173,   173,   173,   173,   174,   174,
     175,   175,   175,   175,   175,   175,   175,   175,   175,   175,
     175,   175,   175,   175,   176,   176,   176,   176,   176,   177,
     177,   177,   178,   178,   179,   179
  };

  const signed char
  parser::yyr2_[] =
  {
       0,     2,     1,     2,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     2,     2,     1,     1,     1,     2,     1,     4,
       6,     2,     2,     2,     2,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     5,     6,     3,     3,
       3,     3,     3,     3,     4,     4,     4,     4,     5,     5,
       5,     5,     6,     6,     6,     6,     1,     3,     1,     1,
       1,     1,     1,     1,     1,     4,     5,     3,     4,     2,
       2,     3,     5,     6,     4,     5,     5,     5,     3,     7,
       8,     6,     5,     6,     6,     6,     4,     8,     9,     7,
       4,     5,     6,     4,     5,     3,     4,     6,     6,     6,
       1,     1,     1,     5,     3,     1,     1,     1,     1,     3,
       6,     3,     1,     1,     1,     1,     1,     1,     1,     0,
       3,     0,     1,     1,     0,     1,     0,     2,     3,     3,
       1,     2,     1,     3,    11,     0,     2,     3,     8,     0,
       1,     1,     2,     1,     1,     3,     2,     0,     1,     0,
       3,     3,     3,     3,     3,     0,     1,     0,     1,     1,
       0,     2,     5,     6,     4,     3,     3,     5,     3,     3,
       3,     3,     3,     3,     5,     3,     5,     7,     8,     7,
       0,     2,     2,     2,     4,     0,     2,     2,     1,     3,
       0,     3,     4,     4,     3,     3,     4,     4,     4,     3,
       3,     4,     4,     4,     3,     3,     4,     2,     1,     2,
       0,     1,     4,     4,     2,     5,     5,     3,     3,     3,
       1,     4,     4,     2,     7,     8,     6,     6,    10,     1,
       3,     2,     0,     2,     7,    10
  };


#if YYDEBUG || 1
  // YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
  // First, the terminals, then, starting at \a YYNTOKENS, nonterminals.
  const char*
  const parser::yytname_[] =
  {
  "\"end of file\"", "error", "\"invalid token\"", "\"(\"", "\")\"",
  "\".\"", "\",\"", "\";\"", "\"+\"", "\"-\"", "\"*\"", "\"/\"", "\"~\"",
  "\"&\"", "\"%\"", "\"|\"", "\"||\"", "\"=\"", "\"==\"", "\">\"",
  "\">=\"", "\"<\"", "\"<=\"", "\"!=\"", "\"<>\"", "\"<<\"", "\">>\"",
  "\"->\"", "\"->>\"", "\"ABORT\"", "\"ACTION\"", "\"ALWAYS\"", "\"AND\"",
  "\"AND BETWEEN\"", "\"AS\"", "\"ASC\"", "\"AUTOINCREMENT\"",
  "\"BETWEEN\"", "\"CASCADE\"", "\"CASE\"", "\"CAST\"", "\"CHECK\"",
  "\"COLLATE\"", "\"CONFLICT\"", "\"CONSTRAINT\"", "\"CREATE\"",
  "\"CURRENT_DATE\"", "\"CURRENT_TIME\"", "\"CURRENT_TIMESTAMP\"",
  "\"DEFAULT\"", "\"DEFERRABLE\"", "\"DEFERRED\"", "\"DELETE\"",
  "\"DESC\"", "\"DISTINCT\"", "\"ELSE\"", "\"END\"", "\"ESCAPE\"",
  "\"EXISTS\"", "\"FAIL\"", "\"FALSE\"", "\"FILTER\"", "\"FOLLOWING\"",
  "\"FOREIGN\"", "\"FROM\"", "\"GENERATED\"", "\"GLOB\"", "\"IF\"",
  "\"IGNORE\"", "\"IMMEDIATE\"", "\"IN\"", "\"INDEX\"", "\"INITIALLY\"",
  "\"INSERT\"", "\"IS\"", "\"ISNULL\"", "\"KEY\"", "\"LIKE\"", "\"MATCH\"",
  "\"NO\"", "\"NOT\"", "\"NOTNULL\"", "\"NULL\"", "\"ON\"", "\"OR\"",
  "\"OVER\"", "\"PARTITION\"", "\"PRECEDING\"", "\"PRIMARY\"", "\"RAISE\"",
  "\"RANGE\"", "\"REFERENCES\"", "\"REGEXP\"", "\"REPLACE\"",
  "\"RESTRICT\"", "\"RETURNING\"", "\"ROLLBACK\"", "\"ROWID\"", "\"ROWS\"",
  "\"SELECT\"", "\"SET\"", "\"STORED\"", "\"STRICT\"", "\"TABLE\"",
  "\"TEMP\"", "\"TEMPORARY\"", "\"THEN\"", "\"TRUE\"", "\"UNBOUNDED\"",
  "\"UNIQUE\"", "\"UPDATE\"", "\"USING\"", "\"VIRTUAL\"", "\"WHEN\"",
  "\"WHERE\"", "\"WITHOUT\"", "\"identifier\"", "\"numeric\"",
  "\"string literal\"", "\"quoted literal\"", "\"blob literal\"",
  "\"bind parameter\"", "$accept", "sql", "statement", "literalvalue",
  "id", "allowed_keywords_as_identifier", "tableid", "columnid",
  "signednumber", "signednumber_or_numeric", "typename_namelist",
  "type_name", "unary_expr", "binary_expr", "like_expr", "exprlist_expr",
  "function_name", "function_expr", "isnull_expr", "between_expr",
  "in_expr", "whenthenlist_expr", "case_expr", "raise_expr", "expr",
  "select_stmt", "optional_if_not_exists", "optional_sort_order",
  "optional_unique", "optional_where", "tableid_with_uninteresting_schema",
  "indexed_column", "indexed_column_list", "createindex_stmt",
  "optional_exprlist_with_paren", "createvirtualtable_stmt",
  "optional_temporary", "tableoption", "tableoptions_list",
  "optional_tableoptions_list", "optional_conflictclause",
  "optional_typename", "optional_storage_identifier",
  "optional_always_generated", "columnconstraint", "columnconstraint_list",
  "columndef", "columndef_list", "optional_constraintname",
  "columnid_list", "optional_columnid_with_paren_list", "fk_clause_part",
  "fk_clause_part_list", "optional_fk_clause", "tableconstraint",
  "tableconstraint_list", "optional_tableconstraint_list",
  "createtable_stmt", YY_NULLPTR
  };
#endif


#if YYDEBUG
  const short
  parser::yyrline_[] =
  {
       0,   287,   287,   288,   292,   293,   294,   302,   303,   304,
     305,   306,   307,   308,   309,   310,   314,   315,   320,   321,
     322,   323,   324,   325,   326,   327,   328,   329,   330,   331,
     332,   333,   334,   335,   336,   337,   338,   339,   340,   341,
     342,   343,   344,   345,   346,   347,   348,   349,   350,   351,
     352,   353,   354,   355,   356,   357,   358,   359,   360,   364,
     365,   366,   367,   368,   369,   373,   374,   375,   376,   377,
     378,   379,   383,   384,   388,   389,   393,   394,   398,   399,
     400,   404,   405,   406,   407,   411,   412,   413,   414,   415,
     416,   417,   418,   419,   420,   421,   422,   423,   424,   425,
     426,   427,   428,   429,   430,   431,   432,   433,   434,   435,
     439,   440,   441,   442,   443,   444,   445,   446,   447,   448,
     449,   450,   451,   452,   453,   454,   458,   459,   463,   465,
     466,   467,   468,   469,   470,   474,   475,   476,   477,   481,
     482,   483,   487,   488,   492,   493,   494,   495,   496,   497,
     498,   499,   500,   501,   502,   503,   504,   505,   506,   507,
     511,   512,   516,   517,   518,   519,   523,   524,   525,   526,
     530,   531,   532,   533,   534,   535,   536,   537,   538,   539,
     540,   541,   542,   543,   544,   545,   546,   547,   556,   564,
     565,   569,   570,   571,   579,   580,   584,   585,   589,   590,
     591,   595,   612,   613,   617,   632,   633,   634,   638,   650,
     651,   652,   656,   657,   661,   662,   663,   667,   668,   672,
     673,   674,   675,   676,   677,   681,   682,   686,   687,   688,
     692,   693,   697,   703,   710,   716,   718,   724,   732,   737,
     742,   747,   753,   759,   764,   769,   774,   782,   794,   806,
     829,   830,   847,   851,   852,   856,   857,   858,   862,   863,
     867,   868,   872,   873,   874,   875,   876,   877,   878,   879,
     880,   881,   882,   883,   884,   885,   886,   887,   891,   892,
     896,   897,   898,   899,   900,   901,   902,   903,   904,   905,
     906,   907,   908,   909,   913,   919,   926,   933,   939,   947,
     948,   949,   953,   954,   958,   962
  };

  void
  parser::yy_stack_print_ () const
  {
    *yycdebug_ << "Stack now";
    for (stack_type::const_iterator
           i = yystack_.begin (),
           i_end = yystack_.end ();
         i != i_end; ++i)
      *yycdebug_ << ' ' << int (i->state);
    *yycdebug_ << '\n';
  }

  void
  parser::yy_reduce_print_ (int yyrule) const
  {
    int yylno = yyrline_[yyrule];
    int yynrhs = yyr2_[yyrule];
    // Print the symbols being reduced, and their result.
    *yycdebug_ << "Reducing stack by rule " << yyrule - 1
               << " (line " << yylno << "):\n";
    // The symbols being reduced.
    for (int yyi = 0; yyi < yynrhs; yyi++)
      YY_SYMBOL_PRINT ("   $" << yyi + 1 << " =",
                       yystack_[(yynrhs) - (yyi + 1)]);
  }
#endif // YYDEBUG


#line 10 "sqlite3_parser.yy"
} } //  sqlb::parser 
#line 4962 "sqlite3_parser.cpp"

#line 985 "sqlite3_parser.yy"


void sqlb::parser::parser::error(const location_type& l, const std::string& m)
{
	std::cerr << l << ": " << m << std::endl;
}
