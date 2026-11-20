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





#include "snek-bison.tab.hh"


// Unqualified %code blocks.
#line 26 "snek-bison.yy"


    #include <sstream>
    #include "snek-util.hh"    
    #include "snki.hh"

    #undef yylex
    #define yylex lexer.yylex
    

#line 57 "snek-bison.tab.cc"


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

#line 5 "snek-bison.yy"
namespace Snek {
#line 150 "snek-bison.tab.cc"

  /// Build a parser object.
  Parser::Parser (Lexer  &lexer_yyarg, Driver &main_yyarg)
#if YYDEBUG
    : yydebug_ (false),
      yycdebug_ (&std::cerr),
#else
    :
#endif
      lexer (lexer_yyarg),
      main (main_yyarg)
  {}

  Parser::~Parser ()
  {}

  Parser::syntax_error::~syntax_error () YY_NOEXCEPT YY_NOTHROW
  {}

  /*---------.
  | symbol.  |
  `---------*/

  // basic_symbol.
  template <typename Base>
  Parser::basic_symbol<Base>::basic_symbol (const basic_symbol& that)
    : Base (that)
    , value ()
    , location (that.location)
  {
    switch (this->kind ())
    {
      case symbol_kind::S_nest: // nest
      case symbol_kind::S_blck: // blck
        value.copy< Blck_ptr > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_defn: // defn
        value.copy< Defn_ptr > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_defs: // defs
        value.copy< Defs > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_expn: // expn
        value.copy< Expn_ptr > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_exps: // exps
        value.copy< Expn_vec > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_prgm: // prgm
        value.copy< Prgm_ptr > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_stmt: // stmt
        value.copy< Stmt_ptr > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_stms: // stms
        value.copy< Stmt_vec > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_fmls: // fmls
        value.copy< SymT > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_type: // type
        value.copy< Type > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_NMBR: // NMBR
        value.copy< int > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_NAME: // NAME
      case symbol_kind::S_STRG: // STRG
        value.copy< std::string > (YY_MOVE (that.value));
        break;

      default:
        break;
    }

  }




  template <typename Base>
  Parser::symbol_kind_type
  Parser::basic_symbol<Base>::type_get () const YY_NOEXCEPT
  {
    return this->kind ();
  }


  template <typename Base>
  bool
  Parser::basic_symbol<Base>::empty () const YY_NOEXCEPT
  {
    return this->kind () == symbol_kind::S_YYEMPTY;
  }

  template <typename Base>
  void
  Parser::basic_symbol<Base>::move (basic_symbol& s)
  {
    super_type::move (s);
    switch (this->kind ())
    {
      case symbol_kind::S_nest: // nest
      case symbol_kind::S_blck: // blck
        value.move< Blck_ptr > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_defn: // defn
        value.move< Defn_ptr > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_defs: // defs
        value.move< Defs > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_expn: // expn
        value.move< Expn_ptr > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_exps: // exps
        value.move< Expn_vec > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_prgm: // prgm
        value.move< Prgm_ptr > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_stmt: // stmt
        value.move< Stmt_ptr > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_stms: // stms
        value.move< Stmt_vec > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_fmls: // fmls
        value.move< SymT > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_type: // type
        value.move< Type > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_NMBR: // NMBR
        value.move< int > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_NAME: // NAME
      case symbol_kind::S_STRG: // STRG
        value.move< std::string > (YY_MOVE (s.value));
        break;

      default:
        break;
    }

    location = YY_MOVE (s.location);
  }

  // by_kind.
  Parser::by_kind::by_kind () YY_NOEXCEPT
    : kind_ (symbol_kind::S_YYEMPTY)
  {}

#if 201103L <= YY_CPLUSPLUS
  Parser::by_kind::by_kind (by_kind&& that) YY_NOEXCEPT
    : kind_ (that.kind_)
  {
    that.clear ();
  }
#endif

  Parser::by_kind::by_kind (const by_kind& that) YY_NOEXCEPT
    : kind_ (that.kind_)
  {}

  Parser::by_kind::by_kind (token_kind_type t) YY_NOEXCEPT
    : kind_ (yytranslate_ (t))
  {}



  void
  Parser::by_kind::clear () YY_NOEXCEPT
  {
    kind_ = symbol_kind::S_YYEMPTY;
  }

  void
  Parser::by_kind::move (by_kind& that)
  {
    kind_ = that.kind_;
    that.clear ();
  }

  Parser::symbol_kind_type
  Parser::by_kind::kind () const YY_NOEXCEPT
  {
    return kind_;
  }


  Parser::symbol_kind_type
  Parser::by_kind::type_get () const YY_NOEXCEPT
  {
    return this->kind ();
  }



  // by_state.
  Parser::by_state::by_state () YY_NOEXCEPT
    : state (empty_state)
  {}

  Parser::by_state::by_state (const by_state& that) YY_NOEXCEPT
    : state (that.state)
  {}

  void
  Parser::by_state::clear () YY_NOEXCEPT
  {
    state = empty_state;
  }

  void
  Parser::by_state::move (by_state& that)
  {
    state = that.state;
    that.clear ();
  }

  Parser::by_state::by_state (state_type s) YY_NOEXCEPT
    : state (s)
  {}

  Parser::symbol_kind_type
  Parser::by_state::kind () const YY_NOEXCEPT
  {
    if (state == empty_state)
      return symbol_kind::S_YYEMPTY;
    else
      return YY_CAST (symbol_kind_type, yystos_[+state]);
  }

  Parser::stack_symbol_type::stack_symbol_type ()
  {}

  Parser::stack_symbol_type::stack_symbol_type (YY_RVREF (stack_symbol_type) that)
    : super_type (YY_MOVE (that.state), YY_MOVE (that.location))
  {
    switch (that.kind ())
    {
      case symbol_kind::S_nest: // nest
      case symbol_kind::S_blck: // blck
        value.YY_MOVE_OR_COPY< Blck_ptr > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_defn: // defn
        value.YY_MOVE_OR_COPY< Defn_ptr > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_defs: // defs
        value.YY_MOVE_OR_COPY< Defs > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_expn: // expn
        value.YY_MOVE_OR_COPY< Expn_ptr > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_exps: // exps
        value.YY_MOVE_OR_COPY< Expn_vec > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_prgm: // prgm
        value.YY_MOVE_OR_COPY< Prgm_ptr > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_stmt: // stmt
        value.YY_MOVE_OR_COPY< Stmt_ptr > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_stms: // stms
        value.YY_MOVE_OR_COPY< Stmt_vec > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_fmls: // fmls
        value.YY_MOVE_OR_COPY< SymT > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_type: // type
        value.YY_MOVE_OR_COPY< Type > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_NMBR: // NMBR
        value.YY_MOVE_OR_COPY< int > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_NAME: // NAME
      case symbol_kind::S_STRG: // STRG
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

  Parser::stack_symbol_type::stack_symbol_type (state_type s, YY_MOVE_REF (symbol_type) that)
    : super_type (s, YY_MOVE (that.location))
  {
    switch (that.kind ())
    {
      case symbol_kind::S_nest: // nest
      case symbol_kind::S_blck: // blck
        value.move< Blck_ptr > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_defn: // defn
        value.move< Defn_ptr > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_defs: // defs
        value.move< Defs > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_expn: // expn
        value.move< Expn_ptr > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_exps: // exps
        value.move< Expn_vec > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_prgm: // prgm
        value.move< Prgm_ptr > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_stmt: // stmt
        value.move< Stmt_ptr > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_stms: // stms
        value.move< Stmt_vec > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_fmls: // fmls
        value.move< SymT > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_type: // type
        value.move< Type > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_NMBR: // NMBR
        value.move< int > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_NAME: // NAME
      case symbol_kind::S_STRG: // STRG
        value.move< std::string > (YY_MOVE (that.value));
        break;

      default:
        break;
    }

    // that is emptied.
    that.kind_ = symbol_kind::S_YYEMPTY;
  }

#if YY_CPLUSPLUS < 201103L
  Parser::stack_symbol_type&
  Parser::stack_symbol_type::operator= (const stack_symbol_type& that)
  {
    state = that.state;
    switch (that.kind ())
    {
      case symbol_kind::S_nest: // nest
      case symbol_kind::S_blck: // blck
        value.copy< Blck_ptr > (that.value);
        break;

      case symbol_kind::S_defn: // defn
        value.copy< Defn_ptr > (that.value);
        break;

      case symbol_kind::S_defs: // defs
        value.copy< Defs > (that.value);
        break;

      case symbol_kind::S_expn: // expn
        value.copy< Expn_ptr > (that.value);
        break;

      case symbol_kind::S_exps: // exps
        value.copy< Expn_vec > (that.value);
        break;

      case symbol_kind::S_prgm: // prgm
        value.copy< Prgm_ptr > (that.value);
        break;

      case symbol_kind::S_stmt: // stmt
        value.copy< Stmt_ptr > (that.value);
        break;

      case symbol_kind::S_stms: // stms
        value.copy< Stmt_vec > (that.value);
        break;

      case symbol_kind::S_fmls: // fmls
        value.copy< SymT > (that.value);
        break;

      case symbol_kind::S_type: // type
        value.copy< Type > (that.value);
        break;

      case symbol_kind::S_NMBR: // NMBR
        value.copy< int > (that.value);
        break;

      case symbol_kind::S_NAME: // NAME
      case symbol_kind::S_STRG: // STRG
        value.copy< std::string > (that.value);
        break;

      default:
        break;
    }

    location = that.location;
    return *this;
  }

  Parser::stack_symbol_type&
  Parser::stack_symbol_type::operator= (stack_symbol_type& that)
  {
    state = that.state;
    switch (that.kind ())
    {
      case symbol_kind::S_nest: // nest
      case symbol_kind::S_blck: // blck
        value.move< Blck_ptr > (that.value);
        break;

      case symbol_kind::S_defn: // defn
        value.move< Defn_ptr > (that.value);
        break;

      case symbol_kind::S_defs: // defs
        value.move< Defs > (that.value);
        break;

      case symbol_kind::S_expn: // expn
        value.move< Expn_ptr > (that.value);
        break;

      case symbol_kind::S_exps: // exps
        value.move< Expn_vec > (that.value);
        break;

      case symbol_kind::S_prgm: // prgm
        value.move< Prgm_ptr > (that.value);
        break;

      case symbol_kind::S_stmt: // stmt
        value.move< Stmt_ptr > (that.value);
        break;

      case symbol_kind::S_stms: // stms
        value.move< Stmt_vec > (that.value);
        break;

      case symbol_kind::S_fmls: // fmls
        value.move< SymT > (that.value);
        break;

      case symbol_kind::S_type: // type
        value.move< Type > (that.value);
        break;

      case symbol_kind::S_NMBR: // NMBR
        value.move< int > (that.value);
        break;

      case symbol_kind::S_NAME: // NAME
      case symbol_kind::S_STRG: // STRG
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
  Parser::yy_destroy_ (const char* yymsg, basic_symbol<Base>& yysym) const
  {
    if (yymsg)
      YY_SYMBOL_PRINT (yymsg, yysym);
  }

#if YYDEBUG
  template <typename Base>
  void
  Parser::yy_print_ (std::ostream& yyo, const basic_symbol<Base>& yysym) const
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
  Parser::yypush_ (const char* m, YY_MOVE_REF (stack_symbol_type) sym)
  {
    if (m)
      YY_SYMBOL_PRINT (m, sym);
    yystack_.push (YY_MOVE (sym));
  }

  void
  Parser::yypush_ (const char* m, state_type s, YY_MOVE_REF (symbol_type) sym)
  {
#if 201103L <= YY_CPLUSPLUS
    yypush_ (m, stack_symbol_type (s, std::move (sym)));
#else
    stack_symbol_type ss (s, sym);
    yypush_ (m, ss);
#endif
  }

  void
  Parser::yypop_ (int n) YY_NOEXCEPT
  {
    yystack_.pop (n);
  }

#if YYDEBUG
  std::ostream&
  Parser::debug_stream () const
  {
    return *yycdebug_;
  }

  void
  Parser::set_debug_stream (std::ostream& o)
  {
    yycdebug_ = &o;
  }


  Parser::debug_level_type
  Parser::debug_level () const
  {
    return yydebug_;
  }

  void
  Parser::set_debug_level (debug_level_type l)
  {
    yydebug_ = l;
  }
#endif // YYDEBUG

  Parser::state_type
  Parser::yy_lr_goto_state_ (state_type yystate, int yysym)
  {
    int yyr = yypgoto_[yysym - YYNTOKENS] + yystate;
    if (0 <= yyr && yyr <= yylast_ && yycheck_[yyr] == yystate)
      return yytable_[yyr];
    else
      return yydefgoto_[yysym - YYNTOKENS];
  }

  bool
  Parser::yy_pact_value_is_default_ (int yyvalue) YY_NOEXCEPT
  {
    return yyvalue == yypact_ninf_;
  }

  bool
  Parser::yy_table_value_is_error_ (int yyvalue) YY_NOEXCEPT
  {
    return yyvalue == yytable_ninf_;
  }

  int
  Parser::operator() ()
  {
    return parse ();
  }

  int
  Parser::parse ()
  {
    int yyn;
    /// Length of the RHS of the rule being reduced.
    int yylen = 0;

    // Error handling.
    int yynerrs_ YY_ATTRIBUTE_UNUSED = 0;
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
            yyla.kind_ = yytranslate_ (yylex (&yyla.value, &yyla.location));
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
      case symbol_kind::S_nest: // nest
      case symbol_kind::S_blck: // blck
        yylhs.value.emplace< Blck_ptr > ();
        break;

      case symbol_kind::S_defn: // defn
        yylhs.value.emplace< Defn_ptr > ();
        break;

      case symbol_kind::S_defs: // defs
        yylhs.value.emplace< Defs > ();
        break;

      case symbol_kind::S_expn: // expn
        yylhs.value.emplace< Expn_ptr > ();
        break;

      case symbol_kind::S_exps: // exps
        yylhs.value.emplace< Expn_vec > ();
        break;

      case symbol_kind::S_prgm: // prgm
        yylhs.value.emplace< Prgm_ptr > ();
        break;

      case symbol_kind::S_stmt: // stmt
        yylhs.value.emplace< Stmt_ptr > ();
        break;

      case symbol_kind::S_stms: // stms
        yylhs.value.emplace< Stmt_vec > ();
        break;

      case symbol_kind::S_fmls: // fmls
        yylhs.value.emplace< SymT > ();
        break;

      case symbol_kind::S_type: // type
        yylhs.value.emplace< Type > ();
        break;

      case symbol_kind::S_NMBR: // NMBR
        yylhs.value.emplace< int > ();
        break;

      case symbol_kind::S_NAME: // NAME
      case symbol_kind::S_STRG: // STRG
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
  case 2: // main: prgm
#line 112 "snek-bison.yy"
       {
      main.set(yystack_[0].value.as < Prgm_ptr > ());
  }
#line 992 "snek-bison.tab.cc"
    break;

  case 3: // prgm: blck
#line 118 "snek-bison.yy"
     {
                      // Hack:
      (void)yynerrs_; // This is to get rid of the "variable set but not used"
                      // warning from the compiler.
      Defs ds { };
      Blck_ptr b = yystack_[0].value.as < Blck_ptr > (); 
      yylhs.value.as < Prgm_ptr > () = Prgm_ptr { new Prgm {ds, b, b->where()} };
  }
#line 1005 "snek-bison.tab.cc"
    break;

  case 4: // prgm: defs blck
#line 126 "snek-bison.yy"
            {
                      // Hack:
      (void)yynerrs_; // This is to get rid of the "variable set but not used"
                      // warning from the compiler.
      Defs     ds = yystack_[1].value.as < Defs > ();
      Blck_ptr b  = yystack_[0].value.as < Blck_ptr > (); 
      yylhs.value.as < Prgm_ptr > () = Prgm_ptr { new Prgm {ds, b, b->where()} };
  }
#line 1018 "snek-bison.tab.cc"
    break;

  case 5: // defs: defn
#line 136 "snek-bison.yy"
           {
      Defs ds { };
      Defn_ptr d = yystack_[0].value.as < Defn_ptr > ();
      ds[d->name] = d;
      yylhs.value.as < Defs > () = ds;
  }
#line 1029 "snek-bison.tab.cc"
    break;

  case 6: // defs: defs defn
#line 142 "snek-bison.yy"
            {
      Defs ds = yystack_[1].value.as < Defs > ();
      Defn_ptr d = yystack_[0].value.as < Defn_ptr > ();
      ds[d->name] = d;
      yylhs.value.as < Defs > () = ds;
  }
#line 1040 "snek-bison.tab.cc"
    break;

  case 7: // defn: "def" NAME "(" ")" "->" type ":" EOLN nest
#line 151 "snek-bison.yy"
                                               {
    SymT ps { };
    yylhs.value.as < Defn_ptr > () = Defn_ptr { new Defn {yystack_[7].value.as < std::string > (), ps, yystack_[3].value.as < Type > (), yystack_[0].value.as < Blck_ptr > (), lexer.locate(yystack_[8].location)} };
  }
#line 1049 "snek-bison.tab.cc"
    break;

  case 8: // defn: "def" NAME "(" ")" ":" EOLN nest
#line 155 "snek-bison.yy"
                                     {
    SymT ps { };
    yylhs.value.as < Defn_ptr > () = Defn_ptr { new Defn {yystack_[5].value.as < std::string > (), ps, UnitTy {}, yystack_[0].value.as < Blck_ptr > (), lexer.locate(yystack_[6].location)} };
  }
#line 1058 "snek-bison.tab.cc"
    break;

  case 9: // defn: "def" NAME "(" fmls ")" "->" type ":" EOLN nest
#line 159 "snek-bison.yy"
                                                    {
    yylhs.value.as < Defn_ptr > () = Defn_ptr { new Defn {yystack_[8].value.as < std::string > (), yystack_[6].value.as < SymT > (), yystack_[3].value.as < Type > (), yystack_[0].value.as < Blck_ptr > (), lexer.locate(yystack_[9].location)} };
  }
#line 1066 "snek-bison.tab.cc"
    break;

  case 10: // defn: "def" NAME "(" fmls ")" ":" EOLN nest
#line 162 "snek-bison.yy"
                                          {
    yylhs.value.as < Defn_ptr > () = Defn_ptr { new Defn {yystack_[6].value.as < std::string > (), yystack_[4].value.as < SymT > (), UnitTy {}, yystack_[0].value.as < Blck_ptr > (), lexer.locate(yystack_[7].location)} };
  }
#line 1074 "snek-bison.tab.cc"
    break;

  case 11: // fmls: NAME ":" type
#line 168 "snek-bison.yy"
                 {
    SymT ps { };
    ps.add_frml(yystack_[2].value.as < std::string > (),yystack_[0].value.as < Type > ());
    yylhs.value.as < SymT > () = ps;
  }
#line 1084 "snek-bison.tab.cc"
    break;

  case 12: // fmls: fmls "," NAME ":" type
#line 173 "snek-bison.yy"
                           {
    SymT ps = yystack_[4].value.as < SymT > ();
    ps.add_frml(yystack_[2].value.as < std::string > (),yystack_[0].value.as < Type > ());
    yylhs.value.as < SymT > () = ps;
  }
#line 1094 "snek-bison.tab.cc"
    break;

  case 13: // type: "int"
#line 181 "snek-bison.yy"
       {
    yylhs.value.as < Type > () = IntTy {};
  }
#line 1102 "snek-bison.tab.cc"
    break;

  case 14: // type: "str"
#line 184 "snek-bison.yy"
       {
    yylhs.value.as < Type > () = StrTy {};
  }
#line 1110 "snek-bison.tab.cc"
    break;

  case 15: // type: "bool"
#line 187 "snek-bison.yy"
       {
    yylhs.value.as < Type > () = BoolTy {};
  }
#line 1118 "snek-bison.tab.cc"
    break;

  case 16: // type: "unit"
#line 190 "snek-bison.yy"
       {
    yylhs.value.as < Type > () = UnitTy {};
  }
#line 1126 "snek-bison.tab.cc"
    break;

  case 17: // nest: INDT blck DEDT
#line 196 "snek-bison.yy"
                 {
    yylhs.value.as < Blck_ptr > () = yystack_[1].value.as < Blck_ptr > ();
  }
#line 1134 "snek-bison.tab.cc"
    break;

  case 18: // blck: stms
#line 202 "snek-bison.yy"
       {
      Stmt_vec ss = yystack_[0].value.as < Stmt_vec > ();
      yylhs.value.as < Blck_ptr > () = Blck_ptr { new Blck {ss, ss[0]->where()} };
  }
#line 1143 "snek-bison.tab.cc"
    break;

  case 19: // stms: stms stmt
#line 209 "snek-bison.yy"
            {
      Stmt_vec ss = yystack_[1].value.as < Stmt_vec > ();
      ss.push_back(yystack_[0].value.as < Stmt_ptr > ());
      yylhs.value.as < Stmt_vec > () = ss;
  }
#line 1153 "snek-bison.tab.cc"
    break;

  case 20: // stms: stmt
#line 214 "snek-bison.yy"
       {
      Stmt_vec ss { };
      ss.push_back(yystack_[0].value.as < Stmt_ptr > ());
      yylhs.value.as < Stmt_vec > () = ss;
  }
#line 1163 "snek-bison.tab.cc"
    break;

  case 21: // stmt: NAME "=" expn EOLN
#line 222 "snek-bison.yy"
                      {
      yylhs.value.as < Stmt_ptr > () = std::shared_ptr<Asgn> { new Asgn {yystack_[3].value.as < std::string > (),yystack_[1].value.as < Expn_ptr > (),lexer.locate(yystack_[2].location)} };
  }
#line 1171 "snek-bison.tab.cc"
    break;

  case 22: // stmt: NAME ":" type "=" expn EOLN
#line 225 "snek-bison.yy"
                                {
      yylhs.value.as < Stmt_ptr > () = std::shared_ptr<Ntro> { new Ntro {yystack_[5].value.as < std::string > (),yystack_[3].value.as < Type > (),yystack_[1].value.as < Expn_ptr > (),lexer.locate(yystack_[2].location)} };
  }
#line 1179 "snek-bison.tab.cc"
    break;

  case 23: // stmt: NAME "+=" expn EOLN
#line 228 "snek-bison.yy"
                      {
      yylhs.value.as < Stmt_ptr > () = std::shared_ptr<PlEq> { new PlEq {yystack_[3].value.as < std::string > (),yystack_[1].value.as < Expn_ptr > (),lexer.locate(yystack_[2].location)} };
  }
#line 1187 "snek-bison.tab.cc"
    break;

  case 24: // stmt: NAME "-=" expn EOLN
#line 231 "snek-bison.yy"
                      {
      yylhs.value.as < Stmt_ptr > () = std::shared_ptr<MnEq> { new MnEq {yystack_[3].value.as < std::string > (),yystack_[1].value.as < Expn_ptr > (),lexer.locate(yystack_[2].location)} };
  }
#line 1195 "snek-bison.tab.cc"
    break;

  case 25: // stmt: "pass" EOLN
#line 234 "snek-bison.yy"
            {
      yylhs.value.as < Stmt_ptr > () = std::shared_ptr<Pass> { new Pass {lexer.locate(yystack_[1].location)} };
  }
#line 1203 "snek-bison.tab.cc"
    break;

  case 26: // stmt: "print" "(" exps ")" EOLN
#line 237 "snek-bison.yy"
                           {
      yylhs.value.as < Stmt_ptr > () = std::shared_ptr<Prnt> { new Prnt {yystack_[2].value.as < Expn_vec > (),lexer.locate(yystack_[4].location)} };
  }
#line 1211 "snek-bison.tab.cc"
    break;

  case 27: // stmt: "if" expn ":" EOLN nest "else" ":" EOLN nest
#line 240 "snek-bison.yy"
                                               {
      yylhs.value.as < Stmt_ptr > () = std::shared_ptr<IfEl> { new IfEl {yystack_[7].value.as < Expn_ptr > (),yystack_[4].value.as < Blck_ptr > (),yystack_[0].value.as < Blck_ptr > (),lexer.locate(yystack_[8].location)} };
  }
#line 1219 "snek-bison.tab.cc"
    break;

  case 28: // stmt: "while" expn ":" EOLN nest
#line 243 "snek-bison.yy"
                           {
      yylhs.value.as < Stmt_ptr > () = std::shared_ptr<Whle> { new Whle {yystack_[3].value.as < Expn_ptr > (),yystack_[0].value.as < Blck_ptr > (),lexer.locate(yystack_[4].location)} };
  }
#line 1227 "snek-bison.tab.cc"
    break;

  case 29: // stmt: NAME "(" exps ")" EOLN
#line 246 "snek-bison.yy"
                           {
      yylhs.value.as < Stmt_ptr > () = std::shared_ptr<PCll> { new PCll {yystack_[4].value.as < std::string > (),yystack_[2].value.as < Expn_vec > (),lexer.locate(yystack_[4].location)} };
  }
#line 1235 "snek-bison.tab.cc"
    break;

  case 30: // stmt: "return" expn EOLN
#line 249 "snek-bison.yy"
                 {
      yylhs.value.as < Stmt_ptr > () = std::shared_ptr<FRtn> { new FRtn {yystack_[1].value.as < Expn_ptr > (),lexer.locate(yystack_[2].location)} };
  }
#line 1243 "snek-bison.tab.cc"
    break;

  case 31: // stmt: "return" EOLN
#line 252 "snek-bison.yy"
            {
      yylhs.value.as < Stmt_ptr > () = std::shared_ptr<PRtn> { new PRtn {lexer.locate(yystack_[1].location)} };
  }
#line 1251 "snek-bison.tab.cc"
    break;

  case 32: // expn: expn "+" expn
#line 258 "snek-bison.yy"
                 {
      yylhs.value.as < Expn_ptr > () = std::shared_ptr<Plus> { new Plus {yystack_[2].value.as < Expn_ptr > (),yystack_[0].value.as < Expn_ptr > (),lexer.locate(yystack_[1].location)} };
  }
#line 1259 "snek-bison.tab.cc"
    break;

  case 33: // expn: expn "-" expn
#line 261 "snek-bison.yy"
                 {
      yylhs.value.as < Expn_ptr > () = std::shared_ptr<Mnus> { new Mnus {yystack_[2].value.as < Expn_ptr > (),yystack_[0].value.as < Expn_ptr > (),lexer.locate(yystack_[1].location)} };
  }
#line 1267 "snek-bison.tab.cc"
    break;

  case 34: // expn: expn "*" expn
#line 264 "snek-bison.yy"
                 {
      yylhs.value.as < Expn_ptr > () = std::shared_ptr<Tmes> { new Tmes {yystack_[2].value.as < Expn_ptr > (),yystack_[0].value.as < Expn_ptr > (),lexer.locate(yystack_[1].location)} };
  }
#line 1275 "snek-bison.tab.cc"
    break;

  case 35: // expn: expn "//" expn
#line 267 "snek-bison.yy"
                 {
      yylhs.value.as < Expn_ptr > () = std::shared_ptr<IDiv> { new IDiv {yystack_[2].value.as < Expn_ptr > (),yystack_[0].value.as < Expn_ptr > (),lexer.locate(yystack_[1].location)} };
  }
#line 1283 "snek-bison.tab.cc"
    break;

  case 36: // expn: expn "%" expn
#line 270 "snek-bison.yy"
                 {
      yylhs.value.as < Expn_ptr > () = std::shared_ptr<IMod> { new IMod {yystack_[2].value.as < Expn_ptr > (),yystack_[0].value.as < Expn_ptr > (),lexer.locate(yystack_[1].location)} };
  }
#line 1291 "snek-bison.tab.cc"
    break;

  case 37: // expn: expn "or" expn
#line 273 "snek-bison.yy"
                 {
      yylhs.value.as < Expn_ptr > () = std::shared_ptr<Disj> { new Disj {yystack_[2].value.as < Expn_ptr > (),yystack_[0].value.as < Expn_ptr > (),lexer.locate(yystack_[1].location)} };
  }
#line 1299 "snek-bison.tab.cc"
    break;

  case 38: // expn: expn "and" expn
#line 276 "snek-bison.yy"
                 {
      yylhs.value.as < Expn_ptr > () = std::shared_ptr<Conj> { new Conj {yystack_[2].value.as < Expn_ptr > (),yystack_[0].value.as < Expn_ptr > (),lexer.locate(yystack_[1].location)} };
  }
#line 1307 "snek-bison.tab.cc"
    break;

  case 39: // expn: expn "<" expn
#line 279 "snek-bison.yy"
                 {
      yylhs.value.as < Expn_ptr > () = std::shared_ptr<Less> { new Less {yystack_[2].value.as < Expn_ptr > (),yystack_[0].value.as < Expn_ptr > (),lexer.locate(yystack_[1].location)} };
  }
#line 1315 "snek-bison.tab.cc"
    break;

  case 40: // expn: expn "<=" expn
#line 282 "snek-bison.yy"
                 {
      yylhs.value.as < Expn_ptr > () = std::shared_ptr<LsEq> { new LsEq {yystack_[2].value.as < Expn_ptr > (),yystack_[0].value.as < Expn_ptr > (),lexer.locate(yystack_[1].location)} };
  }
#line 1323 "snek-bison.tab.cc"
    break;

  case 41: // expn: expn "==" expn
#line 285 "snek-bison.yy"
                 {
      yylhs.value.as < Expn_ptr > () = std::shared_ptr<Equl> { new Equl {yystack_[2].value.as < Expn_ptr > (),yystack_[0].value.as < Expn_ptr > (),lexer.locate(yystack_[1].location)} };
  }
#line 1331 "snek-bison.tab.cc"
    break;

  case 42: // expn: "input" "(" expn ")"
#line 288 "snek-bison.yy"
                      {
      yylhs.value.as < Expn_ptr > () = std::shared_ptr<SGet> { new SGet {yystack_[1].value.as < Expn_ptr > (),lexer.locate(yystack_[3].location)} };
  }
#line 1339 "snek-bison.tab.cc"
    break;

  case 43: // expn: "int" "(" "input" "(" expn ")" ")"
#line 291 "snek-bison.yy"
                                     {
      yylhs.value.as < Expn_ptr > () = std::shared_ptr<IGet> { new IGet {yystack_[2].value.as < Expn_ptr > (),lexer.locate(yystack_[6].location)} };
  }
#line 1347 "snek-bison.tab.cc"
    break;

  case 44: // expn: "int" "(" expn ")"
#line 294 "snek-bison.yy"
                      {
      yylhs.value.as < Expn_ptr > () = std::shared_ptr<IntC> { new IntC {yystack_[1].value.as < Expn_ptr > (),lexer.locate(yystack_[3].location)} };
  }
#line 1355 "snek-bison.tab.cc"
    break;

  case 45: // expn: "str" "(" expn ")"
#line 297 "snek-bison.yy"
                      {
      yylhs.value.as < Expn_ptr > () = std::shared_ptr<StrC> { new StrC {yystack_[1].value.as < Expn_ptr > (),lexer.locate(yystack_[3].location)} };
  }
#line 1363 "snek-bison.tab.cc"
    break;

  case 46: // expn: "len" "(" expn ")"
#line 300 "snek-bison.yy"
                      {
      yylhs.value.as < Expn_ptr > () = std::shared_ptr<SLen> { new SLen {yystack_[1].value.as < Expn_ptr > (),lexer.locate(yystack_[3].location)} };
  }
#line 1371 "snek-bison.tab.cc"
    break;

  case 47: // expn: "not" expn
#line 303 "snek-bison.yy"
            {
      yylhs.value.as < Expn_ptr > () = std::shared_ptr<LNeg> { new LNeg {yystack_[0].value.as < Expn_ptr > (),lexer.locate(yystack_[1].location)} };
  }
#line 1379 "snek-bison.tab.cc"
    break;

  case 48: // expn: "-" expn
#line 306 "snek-bison.yy"
                       {
      yylhs.value.as < Expn_ptr > () = std::shared_ptr<INeg> { new INeg {yystack_[0].value.as < Expn_ptr > (),lexer.locate(yystack_[1].location)} };
  }
#line 1387 "snek-bison.tab.cc"
    break;

  case 49: // expn: NAME "(" exps ")"
#line 309 "snek-bison.yy"
                      {
      yylhs.value.as < Expn_ptr > () = std::shared_ptr<FCll> { new FCll {yystack_[3].value.as < std::string > (),yystack_[1].value.as < Expn_vec > (),lexer.locate(yystack_[3].location)} };
  }
#line 1395 "snek-bison.tab.cc"
    break;

  case 50: // expn: NAME
#line 312 "snek-bison.yy"
       {
      yylhs.value.as < Expn_ptr > () = std::shared_ptr<Lkup> { new Lkup {yystack_[0].value.as < std::string > (),lexer.locate(yystack_[0].location)} };
  }
#line 1403 "snek-bison.tab.cc"
    break;

  case 51: // expn: NMBR
#line 315 "snek-bison.yy"
       {
      yylhs.value.as < Expn_ptr > () = std::shared_ptr<Ltrl> { new Ltrl {Valu {yystack_[0].value.as < int > ()},lexer.locate(yystack_[0].location)} };
  }
#line 1411 "snek-bison.tab.cc"
    break;

  case 52: // expn: STRG
#line 318 "snek-bison.yy"
       {
      yylhs.value.as < Expn_ptr > () = std::shared_ptr<Ltrl> { new Ltrl {Valu {de_escape(yystack_[0].value.as < std::string > ())},lexer.locate(yystack_[0].location)} };
  }
#line 1419 "snek-bison.tab.cc"
    break;

  case 53: // expn: "True"
#line 321 "snek-bison.yy"
       {
      yylhs.value.as < Expn_ptr > () = std::shared_ptr<Ltrl> { new Ltrl {Valu {true},lexer.locate(yystack_[0].location)} };
  }
#line 1427 "snek-bison.tab.cc"
    break;

  case 54: // expn: "False"
#line 324 "snek-bison.yy"
       {
      yylhs.value.as < Expn_ptr > () = std::shared_ptr<Ltrl> { new Ltrl {Valu {false},lexer.locate(yystack_[0].location)} };
  }
#line 1435 "snek-bison.tab.cc"
    break;

  case 55: // expn: "None"
#line 327 "snek-bison.yy"
       {
      yylhs.value.as < Expn_ptr > () = std::shared_ptr<Ltrl> { new Ltrl {Valu {None},lexer.locate(yystack_[0].location)} };
  }
#line 1443 "snek-bison.tab.cc"
    break;

  case 56: // expn: "(" expn ")"
#line 330 "snek-bison.yy"
                 {
      yylhs.value.as < Expn_ptr > () = yystack_[1].value.as < Expn_ptr > ();
  }
#line 1451 "snek-bison.tab.cc"
    break;

  case 57: // exps: %empty
#line 336 "snek-bison.yy"
         {
    Expn_vec ps { };
    yylhs.value.as < Expn_vec > () = ps;
  }
#line 1460 "snek-bison.tab.cc"
    break;

  case 58: // exps: expn
#line 341 "snek-bison.yy"
       {
    Expn_vec ps { };
    ps.push_back(yystack_[0].value.as < Expn_ptr > ());
    yylhs.value.as < Expn_vec > () = ps;
  }
#line 1470 "snek-bison.tab.cc"
    break;

  case 59: // exps: exps "," expn
#line 346 "snek-bison.yy"
                 {
    Expn_vec ps = yystack_[2].value.as < Expn_vec > ();
    ps.push_back(yystack_[0].value.as < Expn_ptr > ());
    yylhs.value.as < Expn_vec > () = ps;
  }
#line 1480 "snek-bison.tab.cc"
    break;


#line 1484 "snek-bison.tab.cc"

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
  Parser::error (const syntax_error& yyexc)
  {
    error (yyexc.location, yyexc.what ());
  }

  /* Return YYSTR after stripping away unnecessary quotes and
     backslashes, so that it's suitable for yyerror.  The heuristic is
     that double-quoting is unnecessary unless the string contains an
     apostrophe, a comma, or backslash (other than backslash-backslash).
     YYSTR is taken from yytname.  */
  std::string
  Parser::yytnamerr_ (const char *yystr)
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
  Parser::symbol_name (symbol_kind_type yysymbol)
  {
    return yytnamerr_ (yytname_[yysymbol]);
  }



  // Parser::context.
  Parser::context::context (const Parser& yyparser, const symbol_type& yyla)
    : yyparser_ (yyparser)
    , yyla_ (yyla)
  {}

  int
  Parser::context::expected_tokens (symbol_kind_type yyarg[], int yyargn) const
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
  Parser::yy_syntax_error_arguments_ (const context& yyctx,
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
  Parser::yysyntax_error_ (const context& yyctx) const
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


  const signed char Parser::yypact_ninf_ = -76;

  const signed char Parser::yytable_ninf_ = -1;

  const short
  Parser::yypact_[] =
  {
      -2,   -31,    36,   -18,    96,    96,    65,     2,    48,   -76,
      -2,   -76,   -76,     5,   -76,    17,   -76,    96,    33,    40,
      51,    56,    96,    96,    96,   -76,   -76,   -76,   -76,    57,
     -76,   212,   227,   -76,   149,    96,    96,    96,    96,    12,
     -76,   -76,   -76,   -76,    -8,   320,     7,    96,    96,   127,
      96,   -76,   342,   242,    96,    96,    96,    96,    96,    96,
      96,    96,    96,    96,    96,    88,    89,   -76,   160,   175,
     186,    28,   -76,   -76,   -76,   -76,    74,     0,    60,    41,
      94,    96,   255,   268,    66,   281,   294,   -76,    46,    45,
      45,   -76,   -76,   -76,   342,   331,   353,   353,   353,    98,
      98,   -76,   -76,   -76,    97,    96,   112,    12,    12,    50,
      75,   -76,   320,   -76,   -76,    96,   -76,   -76,   -76,     5,
     106,   -76,   -76,   201,    98,    82,   -76,   117,    12,    85,
     307,   118,    86,   -76,   -76,   121,    98,    90,    12,    93,
     -76,   125,    98,   -76,   128,   -76,   -76,    98,   -76,    98,
     -76,   -76
  };

  const signed char
  Parser::yydefact_[] =
  {
       0,     0,     0,     0,     0,     0,     0,     0,     0,     2,
       0,     5,     3,    18,    20,     0,    25,    57,     0,     0,
       0,     0,     0,     0,     0,    55,    53,    54,    51,    50,
      52,     0,     0,    31,     0,     0,     0,     0,    57,     0,
       1,     6,     4,    19,     0,    58,     0,     0,     0,     0,
       0,    48,    47,     0,    57,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    30,     0,     0,
       0,     0,    15,    16,    13,    14,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    56,     0,    32,
      33,    34,    35,    36,    38,    37,    39,    40,    41,     0,
       0,    21,    23,    24,     0,     0,     0,     0,     0,     0,
       0,    26,    59,    42,    46,     0,    44,    45,    49,     0,
       0,    28,    29,     0,     0,     0,    11,     0,     0,     0,
       0,     0,     0,    22,     8,     0,     0,     0,     0,    42,
      17,     0,     0,    10,     0,    12,    43,     0,     7,     0,
      27,     9
  };

  const signed char
  Parser::yypgoto_[] =
  {
     -76,   -76,   -76,   -76,   120,   -76,   -43,   -75,    -7,   -76,
     119,    -4,   -30
  };

  const signed char
  Parser::yydefgoto_[] =
  {
       0,     8,     9,    10,    11,    79,    76,   120,    12,    13,
      14,    45,    46
  };

  const short
  Parser::yytable_[] =
  {
      31,    32,    34,    42,     1,     2,     3,     4,    71,     5,
       6,    15,     2,     3,     4,    17,     5,     6,    51,    52,
      53,    35,    36,    37,    88,   121,    77,    72,    73,    74,
      75,    68,    69,    70,    78,    38,   106,   107,    39,    16,
       7,    80,    81,    82,    83,    85,    86,     7,    40,   134,
      44,    89,    90,    91,    92,    93,    94,    95,    96,    97,
      98,   143,   104,    81,   125,   126,    47,   148,    33,    57,
      58,    59,   150,    48,   151,   109,   110,   112,    18,    19,
     118,    81,    20,    21,    49,   137,   127,   128,    22,    50,
      54,    99,   100,   105,    23,   145,   108,   111,    24,   115,
     122,   123,   119,    25,    26,    27,    28,    29,    30,    18,
      19,   130,   131,    20,    21,   124,   132,   129,   135,    22,
     136,   138,   141,   140,   142,    23,   144,   146,   147,    24,
      41,   149,    43,     0,    25,    26,    27,    28,    29,    30,
      84,    19,     0,     0,    20,    21,     0,     0,     0,     0,
      22,     0,    67,     0,     0,     0,    23,     0,     0,     0,
      24,     0,     0,   101,     0,    25,    26,    27,    28,    29,
      30,    55,    56,    57,    58,    59,    60,    61,   102,    62,
      63,    64,    55,    56,    57,    58,    59,    60,    61,   103,
      62,    63,    64,     0,     0,     0,     0,    55,    56,    57,
      58,    59,    60,    61,   133,    62,    63,    64,    55,    56,
      57,    58,    59,    60,    61,     0,    62,    63,    64,     0,
       0,     0,     0,    55,    56,    57,    58,    59,    60,    61,
       0,    62,    63,    64,    55,    56,    57,    58,    59,    60,
      61,     0,    62,    63,    64,     0,     0,     0,    65,    55,
      56,    57,    58,    59,    60,    61,     0,    62,    63,    64,
       0,     0,     0,    66,    55,    56,    57,    58,    59,    60,
      61,     0,    62,    63,    64,     0,    87,    55,    56,    57,
      58,    59,    60,    61,     0,    62,    63,    64,     0,   113,
      55,    56,    57,    58,    59,    60,    61,     0,    62,    63,
      64,     0,   114,    55,    56,    57,    58,    59,    60,    61,
       0,    62,    63,    64,     0,   116,    55,    56,    57,    58,
      59,    60,    61,     0,    62,    63,    64,     0,   117,    55,
      56,    57,    58,    59,    60,    61,     0,    62,    63,    64,
       0,   139,    55,    56,    57,    58,    59,    60,    61,     0,
      62,    63,    64,    55,    56,    57,    58,    59,    60,     0,
       0,    62,    63,    64,    55,    56,    57,    58,    59,     0,
       0,     0,    62,    63,    64,    55,    56,    57,    58,    59,
       0,     0,     0,    -1,    -1,    -1
  };

  const short
  Parser::yycheck_[] =
  {
       4,     5,     6,    10,     6,     7,     8,     9,    38,    11,
      12,    42,     7,     8,     9,    33,    11,    12,    22,    23,
      24,    19,    20,    21,    54,   100,    34,    15,    16,    17,
      18,    35,    36,    37,    42,    33,    36,    37,    36,     3,
      42,    34,    35,    47,    48,    49,    50,    42,     0,   124,
      33,    55,    56,    57,    58,    59,    60,    61,    62,    63,
      64,   136,    34,    35,   107,   108,    33,   142,     3,    24,
      25,    26,   147,    33,   149,    34,    35,    81,    13,    14,
      34,    35,    17,    18,    33,   128,    36,    37,    23,    33,
      33,     3,     3,    19,    29,   138,    36,     3,    33,    33,
       3,   105,     4,    38,    39,    40,    41,    42,    43,    13,
      14,   115,   119,    17,    18,     3,    10,    42,    36,    23,
       3,    36,    36,     5,     3,    29,    36,    34,     3,    33,
      10,     3,    13,    -1,    38,    39,    40,    41,    42,    43,
      13,    14,    -1,    -1,    17,    18,    -1,    -1,    -1,    -1,
      23,    -1,     3,    -1,    -1,    -1,    29,    -1,    -1,    -1,
      33,    -1,    -1,     3,    -1,    38,    39,    40,    41,    42,
      43,    22,    23,    24,    25,    26,    27,    28,     3,    30,
      31,    32,    22,    23,    24,    25,    26,    27,    28,     3,
      30,    31,    32,    -1,    -1,    -1,    -1,    22,    23,    24,
      25,    26,    27,    28,     3,    30,    31,    32,    22,    23,
      24,    25,    26,    27,    28,    -1,    30,    31,    32,    -1,
      -1,    -1,    -1,    22,    23,    24,    25,    26,    27,    28,
      -1,    30,    31,    32,    22,    23,    24,    25,    26,    27,
      28,    -1,    30,    31,    32,    -1,    -1,    -1,    36,    22,
      23,    24,    25,    26,    27,    28,    -1,    30,    31,    32,
      -1,    -1,    -1,    36,    22,    23,    24,    25,    26,    27,
      28,    -1,    30,    31,    32,    -1,    34,    22,    23,    24,
      25,    26,    27,    28,    -1,    30,    31,    32,    -1,    34,
      22,    23,    24,    25,    26,    27,    28,    -1,    30,    31,
      32,    -1,    34,    22,    23,    24,    25,    26,    27,    28,
      -1,    30,    31,    32,    -1,    34,    22,    23,    24,    25,
      26,    27,    28,    -1,    30,    31,    32,    -1,    34,    22,
      23,    24,    25,    26,    27,    28,    -1,    30,    31,    32,
      -1,    34,    22,    23,    24,    25,    26,    27,    28,    -1,
      30,    31,    32,    22,    23,    24,    25,    26,    27,    -1,
      -1,    30,    31,    32,    22,    23,    24,    25,    26,    -1,
      -1,    -1,    30,    31,    32,    22,    23,    24,    25,    26,
      -1,    -1,    -1,    30,    31,    32
  };

  const signed char
  Parser::yystos_[] =
  {
       0,     6,     7,     8,     9,    11,    12,    42,    46,    47,
      48,    49,    53,    54,    55,    42,     3,    33,    13,    14,
      17,    18,    23,    29,    33,    38,    39,    40,    41,    42,
      43,    56,    56,     3,    56,    19,    20,    21,    33,    36,
       0,    49,    53,    55,    33,    56,    57,    33,    33,    33,
      33,    56,    56,    56,    33,    22,    23,    24,    25,    26,
      27,    28,    30,    31,    32,    36,    36,     3,    56,    56,
      56,    57,    15,    16,    17,    18,    51,    34,    42,    50,
      34,    35,    56,    56,    13,    56,    56,    34,    57,    56,
      56,    56,    56,    56,    56,    56,    56,    56,    56,     3,
       3,     3,     3,     3,    34,    19,    36,    37,    36,    34,
      35,     3,    56,    34,    34,    33,    34,    34,    34,     4,
      52,    52,     3,    56,     3,    51,    51,    36,    37,    42,
      56,    53,    10,     3,    52,    36,     3,    51,    36,    34,
       5,    36,     3,    52,    36,    51,    34,     3,    52,     3,
      52,    52
  };

  const signed char
  Parser::yyr1_[] =
  {
       0,    45,    46,    47,    47,    48,    48,    49,    49,    49,
      49,    50,    50,    51,    51,    51,    51,    52,    53,    54,
      54,    55,    55,    55,    55,    55,    55,    55,    55,    55,
      55,    55,    56,    56,    56,    56,    56,    56,    56,    56,
      56,    56,    56,    56,    56,    56,    56,    56,    56,    56,
      56,    56,    56,    56,    56,    56,    56,    57,    57,    57
  };

  const signed char
  Parser::yyr2_[] =
  {
       0,     2,     1,     1,     2,     1,     2,     9,     7,    10,
       8,     3,     5,     1,     1,     1,     1,     3,     1,     2,
       1,     4,     6,     4,     4,     2,     5,     9,     5,     5,
       3,     2,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     4,     7,     4,     4,     4,     2,     2,     4,
       1,     1,     1,     1,     1,     1,     3,     0,     1,     3
  };


#if YYDEBUG || 1
  // YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
  // First, the terminals, then, starting at \a YYNTOKENS, nonterminals.
  const char*
  const Parser::yytname_[] =
  {
  "EOFL", "error", "\"invalid token\"", "EOLN", "INDT", "DEDT", "\"def\"",
  "\"pass\"", "\"print\"", "\"if\"", "\"else\"", "\"while\"", "\"return\"",
  "\"input\"", "\"len\"", "\"bool\"", "\"unit\"", "\"int\"", "\"str\"",
  "\"=\"", "\"+=\"", "\"-=\"", "\"+\"", "\"-\"", "\"*\"", "\"//\"",
  "\"%\"", "\"and\"", "\"or\"", "\"not\"", "\"<\"", "\"<=\"", "\"==\"",
  "\"(\"", "\")\"", "\",\"", "\":\"", "\"->\"", "\"None\"", "\"True\"",
  "\"False\"", "NMBR", "NAME", "STRG", "INEG", "$accept", "main", "prgm",
  "defs", "defn", "fmls", "type", "nest", "blck", "stms", "stmt", "expn",
  "exps", YY_NULLPTR
  };
#endif


#if YYDEBUG
  const short
  Parser::yyrline_[] =
  {
       0,   112,   112,   118,   126,   136,   142,   151,   155,   159,
     162,   168,   173,   181,   184,   187,   190,   196,   202,   209,
     214,   222,   225,   228,   231,   234,   237,   240,   243,   246,
     249,   252,   258,   261,   264,   267,   270,   273,   276,   279,
     282,   285,   288,   291,   294,   297,   300,   303,   306,   309,
     312,   315,   318,   321,   324,   327,   330,   336,   341,   346
  };

  void
  Parser::yy_stack_print_ () const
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
  Parser::yy_reduce_print_ (int yyrule) const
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

  Parser::symbol_kind_type
  Parser::yytranslate_ (int t) YY_NOEXCEPT
  {
    // YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to
    // TOKEN-NUM as returned by yylex.
    static
    const signed char
    translate_table[] =
    {
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44
    };
    // Last valid token kind.
    const int code_max = 299;

    if (t <= 0)
      return symbol_kind::S_YYEOF;
    else if (t <= code_max)
      return static_cast <symbol_kind_type> (translate_table[t]);
    else
      return symbol_kind::S_YYUNDEF;
  }

#line 5 "snek-bison.yy"
} // Snek
#line 2139 "snek-bison.tab.cc"

#line 353 "snek-bison.yy"

       
void Snek::Parser::error(const location_type &loc, const std::string &msg) {
    throw SnekError { lexer.locate(loc), msg };
}
