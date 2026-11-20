#include <variant>
#include <string>
#include "snek-ast.hh"
#include "snek-check.hh"
#include "snek-inst.hh"

//
// snek-inst.cc
//
// This gives the `tran` and the `tran_cndn` methods for all the
// supported AST nodes. These methods translate the AST into a sequence
// of IR instructions which are subclasses of class Inst as defined in
// `snek-inst.hh`.
//
// We've added an Expn::tran_prnt since it is useful for Prnt::tran,  
// SGet::tran, and IGet::tran (formally Inpt::tran).
//

//
// These are global variables for the top-level labels used for
// the string constants needed for the translation. They are set
// by `Prgm::translate`.
//
std::string EMPT_STRG_LBL; // Label for ''
std::string SPCE_STRG_LBL; // Label for ' '
std::string EOLN_STRG_LBL; // Label for '\n'
std::string TRUE_STRG_LBL; // Label for 'True'
std::string FLSE_STRG_LBL; // Label for 'False'
std::string NONE_STRG_LBL; // Label for 'None'
std::string INPT_BUFF_LBL; // Label for the 80-character `input` buffer.

//
// These are global variables for the labels used for string operations
// They are also set by `Prgm::translate`.
//
std::string INT_TO_STR_LBL;
std::string STR_TO_INT_LBL;
std::string STR_COMPAR_LBL;
std::string STR_EOLNCP_LBL;
std::string STR_CONCAT_LBL;
std::string STR_REPEAT_LBL;
std::string STR_MALLOC_LBL;
std::string STR_LENGTH_LBL;

//
// Prgm::translate(void)
//
// Translate each of the definitions and the main script of the program
// into their intermediate representation,
//
void Prgm::translate(void) {
    
    // Make the global symbol table shared by all the program's IR.
    //
    glbl_symt_ptr = SymT_ptr { new SymT {} };

    // Create labels for the global string constants needed.
    //
    EMPT_STRG_LBL = glbl_symt_ptr->add_strg(""); 
    SPCE_STRG_LBL = glbl_symt_ptr->add_strg(" "); 
    EOLN_STRG_LBL = glbl_symt_ptr->add_strg("\n"); 
    TRUE_STRG_LBL = glbl_symt_ptr->add_strg("True"); 
    FLSE_STRG_LBL = glbl_symt_ptr->add_strg("False"); 
    NONE_STRG_LBL = glbl_symt_ptr->add_strg("None"); 
    INPT_BUFF_LBL = glbl_symt_ptr->add_strg("12345678901234567890123456789012345678901234567890123456789012345678901234567890"); 

    // Generate code for helpful libraries.
    //
    INT_TO_STR_LBL = "int_to_str";
    STR_TO_INT_LBL = "str_to_int";
    STR_COMPAR_LBL = "str_compar";
    STR_EOLNCP_LBL = "str_eolncp";
    STR_CONCAT_LBL = "str_concat";
    STR_REPEAT_LBL = "str_repeat";
    STR_MALLOC_LBL = "str_malloc";
    STR_LENGTH_LBL = "str_length";
    
    // Translate each definition into IR.
    // 
    for (std::pair<Name,Defn_ptr> dfpr : defs) {
        Defn_ptr defn = dfpr.second;
        defn->symt.set_parent(glbl_symt_ptr); // Set parent to global table.
        defn->tran();
    }
    
    // Translate the main script into IR labelled as `main`
    //
    main_code = Inst_vec {};
    main_symt.set_parent(glbl_symt_ptr);
    std::string def_lbl = main_symt.add_labl("main");
    std::string ext_lbl = main_symt.add_labl("main_done");
    //
    main_code.push_back(Inst_ptr{ new LBL {def_lbl} });
    main_code.push_back(Inst_ptr{ new ENTER {}      });
    main->tran(ext_lbl,main_symt,main_code);   // Note: ext_lbl won't get used.
    main_code.push_back(Inst_ptr{ new LBL {ext_lbl} });
    main_code.push_back(Inst_ptr{ new LEAVE {}      });
}

//
// Defn::tran(void)
//
// Translate a definition's body into IR. Label its prologue with
// the function name. Label its epilogue so that `return` statements
// can jump to its code to exit.
//
void Defn::tran(void) {
    std::string defn_lbl = symt.add_labl(name);
    std::string exit_lbl = symt.add_labl(name+"_done");

    // Generate the prologue
    code.push_back(Inst_ptr{ new LBL {defn_lbl} });
    code.push_back(Inst_ptr{ new ENTER {}       });

    // Translate the body.    
    body->tran(exit_lbl,symt,code);

    // Generate the epilogue.
    code.push_back(Inst_ptr{ new LBL {exit_lbl} });
    code.push_back(Inst_ptr{ new LEAVE {}       }); 
}

//
// Blck::tran(exit,symt,code)
//
// Translate the statements of a block of code into IR. Any `return`
// statements should jump to the target `exit`.
//
// The translation modifies `symt` and places new references to
// IR instructions into `code`.
//
void Blck::tran(std::string exit, SymT& symt, Inst_vec& code) {

    // Translate all the statements, first to last.
    for (Stmt_ptr stmt: stmts) {
        stmt->tran(exit,symt,code);
    }
}

// * * * * * 
//
// Stmt::tran(exit,symt,code)
//
// Translate a statement into IR. A `return` statement should
// jump to the target `exit`.
//
// The translation modifies `symt` and places new references to
// IR instructions into `code`.
//

void Ntro::tran([[maybe_unused]]std::string exit,
                SymT& symt, Inst_vec& code) {
    expn->tran(name_info,symt,code);
}

void Asgn::tran([[maybe_unused]]std::string exit,
                SymT& symt, Inst_vec& code) {
    expn->tran(name_info,symt,code);
}

void PlEq::tran([[maybe_unused]]std::string exit,
                SymT& symt, Inst_vec& code) {
    
    if (std::holds_alternative<IntTy>(expn->type)) {
        
        // Translate integer addition update.
        SymInfo_ptr srce = symt.add_temp(expn->type);
        expn->tran(srce,symt,code);
        //
        code.push_back(Inst_ptr{ new BIOP {ADD, name_info, srce, name_info} });
        
    } else if (std::holds_alternative<StrTy>(expn->type)) {

        // string concatenation
        
        SymInfo_ptr srce = symt.add_temp(expn->type);
        expn->tran(srce,symt,code);
        //
        code.push_back(Inst_ptr{ new ARG {0,name_info}    });
        code.push_back(Inst_ptr{ new ARG {1,srce}         });
        code.push_back(Inst_ptr{ new CLL {STR_CONCAT_LBL} });
        code.push_back(Inst_ptr{ new RTV {name_info}      });
    }
}

void MnEq::tran([[maybe_unused]]std::string exit,
                SymT& symt, Inst_vec& code) {

    // Translate integer subtraction update.
    SymInfo_ptr srce = symt.add_temp(expn->type);
    expn->tran(srce,symt,code);
    //
    code.push_back(Inst_ptr{ new BIOP {SUB, name_info, name_info, srce} });
}

void Prnt::tran([[maybe_unused]]std::string exit,
                SymT& symt, Inst_vec& code) {
    bool first = true;
    SymInfo_ptr sepa = symt.add_temp(StrTy {});
    
    for (Expn_ptr e : exps) {
        if (!first) {
            // Separate the last output from the next output by a space.
            code.push_back(Inst_ptr{ new STL {sepa,SPCE_STRG_LBL} });
            code.push_back(Inst_ptr{ new PTS {sepa}               });
        }
        e->tran_prnt(symt,code);
        first = false;
    }
    
    // Output the newline.
    code.push_back(Inst_ptr{ new STL {sepa,EOLN_STRG_LBL} });
    code.push_back(Inst_ptr{ new PTS {sepa}               });        
}

void Pass::tran([[maybe_unused]]std::string exit,
                [[maybe_unused]]SymT& symt, Inst_vec& code) {
    code.push_back(Inst_ptr{ new NOP {} });
}

void PRtn::tran(std::string exit, SymT& symt, Inst_vec& code) {
    
    SymInfo_ptr temp = symt.add_temp(UnitTy {});
    //
    code.push_back(Inst_ptr{ new SET {temp,0} });
    code.push_back(Inst_ptr{ new RTN {temp}   });
    code.push_back(Inst_ptr{ new JMP {exit}   });
}

void FRtn::tran(std::string exit, SymT& symt, Inst_vec& code) {

    SymInfo_ptr temp = symt.add_temp(expn->type);
    //
    expn->tran(temp, symt, code);
    code.push_back(Inst_ptr{ new RTN {temp} });
    code.push_back(Inst_ptr{ new JMP {exit} });
}

void IfEl::tran([[maybe_unused]]std::string exit,
                SymT& symt, Inst_vec& code) {
    
    std::string then_lbl = symt.add_labl();    
    std::string else_lbl = symt.add_labl();
    std::string done_lbl = symt.add_labl();

    // You need to use Expn::tran_cndn and Blck::tran to
    // generate the IR for loops, stitching them together
    // with LBL and JMP instructions.
    //
    // I've requested some unique label strings above. You can
    // use these in your translation, or make different ones.

    cndn->tran_cndn(then_lbl, else_lbl, symt, code);
    code.push_back(Inst_ptr { new LBL {then_lbl} });
    then_blck->tran(exit, symt, code);
    code.push_back(Inst_ptr {new JMP {done_lbl}});
    code.push_back(Inst_ptr { new LBL {else_lbl} });
    else_blck->tran(exit, symt, code);
    code.push_back(Inst_ptr { new LBL {done_lbl} });

}

void Whle::tran([[maybe_unused]]std::string exit,
                SymT& symt, Inst_vec& code) {
    
    // You need to use Expn::tran_cndn and Blck::tran to
    // generate the IR for loops, stitching them together
    // with LBL and JMP instructions.

    std::string body_lbl = symt.add_labl();    
    std::string done_lbl = symt.add_labl();    
    std::string cndn_lbl = symt.add_labl();    
    
    code.push_back(Inst_ptr { new JMP {cndn_lbl} });
    code.push_back(Inst_ptr { new LBL {body_lbl} });
    blck->tran(exit, symt, code);
    code.push_back(Inst_ptr { new LBL {cndn_lbl} });
    cndn->tran_cndn(body_lbl, done_lbl, symt, code);
    code.push_back(Inst_ptr {new LBL {done_lbl}});
}

// * * * * *
//
// Expn::tran
// Expn::tran_cndn support.
//
// First we have some helper functions for tran and tran_cndn.
//

// * * * * * 
//
// Expn::tran(dest,symt,code)
//
// Translate an expression of into IR in such a way that the resulting
// value gets placed into `dest`.
//
// The translation modifies `symt` and places new references to
// IR instructions into `code`.
//

void Plus::tran(SymInfo_ptr dest, SymT& symt, Inst_vec& code) {
    
    if (std::holds_alternative<IntTy>(type)) {
        
    SymInfo_ptr srce1 = symt.add_temp(left->type);
     SymInfo_ptr srce2 = symt.add_temp(rght->type);
     //
     left->tran(srce1,symt,code);
     rght->tran(srce2,symt,code);
     code.push_back(Inst_ptr{ new BIOP {ADD, dest, srce1, srce2} });
        
    } else if (std::holds_alternative<StrTy>(type)) {
        
        SymInfo_ptr srce1 = symt.add_temp(left->type);
        SymInfo_ptr srce2 = symt.add_temp(rght->type);
        //
        left->tran(srce1,symt,code);
        rght->tran(srce2,symt,code);
        code.push_back(Inst_ptr{ new ARG {0,srce1}        });
        code.push_back(Inst_ptr{ new ARG {1,srce2}        });
        code.push_back(Inst_ptr{ new CLL {STR_CONCAT_LBL} });
        code.push_back(Inst_ptr{ new RTV {dest}           });
    }
}

void Mnus::tran(SymInfo_ptr dest, SymT& symt, Inst_vec& code) {
     SymInfo_ptr srce1 = symt.add_temp(left->type);
     SymInfo_ptr srce2 = symt.add_temp(rght->type);
     //
     left->tran(srce1,symt,code);
     rght->tran(srce2,symt,code);
     code.push_back(Inst_ptr{ new BIOP {SUB, dest, srce1, srce2} });
}

void Tmes::tran(SymInfo_ptr dest, SymT& symt, Inst_vec& code) {
    
    if (std::holds_alternative<IntTy>(type)) {
        SymInfo_ptr srce1 = symt.add_temp(left->type);
        SymInfo_ptr srce2 = symt.add_temp(rght->type);
        //
        left->tran(srce1,symt,code);
        rght->tran(srce2,symt,code);
        code.push_back(Inst_ptr{ new BIOP {MUL, dest, srce1, srce2} });
        
    } else if (std::holds_alternative<StrTy>(type)) {

        SymInfo_ptr srce1 = symt.add_temp(left->type);
        SymInfo_ptr srce2 = symt.add_temp(rght->type);
        //
        left->tran(srce1,symt,code);
        rght->tran(srce2,symt,code);
        if (std::holds_alternative<IntTy>(left->type)) {
            code.push_back(Inst_ptr{ new ARG {0,srce1} });
            code.push_back(Inst_ptr{ new ARG {1,srce2} });
        } else {
            code.push_back(Inst_ptr{ new ARG {1,srce1} });
            code.push_back(Inst_ptr{ new ARG {0,srce2} });
        }
        code.push_back(Inst_ptr{ new CLL {STR_REPEAT_LBL} });
        code.push_back(Inst_ptr{ new RTV {dest}           });
        
    }
}

void IDiv::tran(SymInfo_ptr dest, SymT& symt, Inst_vec& code) {
SymInfo_ptr srce1 = symt.add_temp(left->type);
     SymInfo_ptr srce2 = symt.add_temp(rght->type);
     //
     left->tran(srce1,symt,code);
     rght->tran(srce2,symt,code);
     code.push_back(Inst_ptr{ new BIOP {DIV, dest, srce1, srce2} });}

void IMod::tran(SymInfo_ptr dest, SymT& symt, Inst_vec& code) {
   SymInfo_ptr srce1 = symt.add_temp(left->type);
     SymInfo_ptr srce2 = symt.add_temp(rght->type);
     //
     left->tran(srce1,symt,code);
     rght->tran(srce2,symt,code);
     code.push_back(Inst_ptr{ new BIOP {MOD, dest, srce1, srce2} });}

void INeg::tran(SymInfo_ptr dest, SymT& symt, Inst_vec& code) {
     SymInfo_ptr srce = symt.add_temp(expn->type);
     //
     expn->tran(srce,symt,code);
     code.push_back(Inst_ptr{ new UNOP {INEG, dest, srce} });
}

void Less::tran(SymInfo_ptr dest, SymT& symt, Inst_vec& code) {
    SymInfo_ptr srce1 = symt.add_temp(left->type);
     SymInfo_ptr srce2 = symt.add_temp(rght->type);
     //
     left->tran(srce1,symt,code);
     rght->tran(srce2,symt,code);
     code.push_back(Inst_ptr{ new BIOP {LT, dest, srce1, srce2} });}

void LsEq::tran(SymInfo_ptr dest, SymT& symt, Inst_vec& code) {
    SymInfo_ptr srce1 = symt.add_temp(left->type);
     SymInfo_ptr srce2 = symt.add_temp(rght->type);
     //
     left->tran(srce1,symt,code);
     rght->tran(srce2,symt,code);
     code.push_back(Inst_ptr{ new BIOP {LEQ, dest, srce1, srce2} });
}

void Equl::tran(SymInfo_ptr dest, SymT& symt, Inst_vec& code) {
    if (std::holds_alternative<StrTy>(left->type) && std::holds_alternative<StrTy>(rght->type)  ) {
        SymInfo_ptr srce1 = symt.add_temp(left->type);
        SymInfo_ptr srce2 = symt.add_temp(rght->type);
        left->tran(srce1,symt,code);
        rght->tran(srce2,symt,code);
        code.push_back(Inst_ptr{ new ARG {1,srce1} });
        code.push_back(Inst_ptr{ new ARG {0,srce2} });
        code.push_back(Inst_ptr{ new CLL {STR_COMPAR_LBL} });
        code.push_back(Inst_ptr{ new RTV {dest}           });
        code.push_back(Inst_ptr{ new UNOP {LNEG, dest, dest} });
 
    } else if (std::holds_alternative<IntTy>(left->type)) {
     SymInfo_ptr srce1 = symt.add_temp(IntTy {});
     SymInfo_ptr srce2 = symt.add_temp(IntTy {});
     //
     left->tran(srce1,symt,code);
     rght->tran(srce2,symt,code);
     code.push_back(Inst_ptr{ new BIOP {EQ, dest, srce1, srce2} });
    } 
    else {
    throw std::runtime_error("didn't match any EQ case");
}
}


void Conj::tran(SymInfo_ptr dest, SymT& symt, Inst_vec& code) {
    std::string true_lbl = symt.add_labl();
    std::string end_lbl = symt.add_labl();
    std::string false_lbl = symt.add_labl();
    //
    SymInfo_ptr srce1 = symt.add_temp(left->type);
    SymInfo_ptr srce2 = symt.add_temp(rght->type);
     //
     left->tran(srce1,symt,code);
     code.push_back(Inst_ptr{ new BRZ { "eq", srce1, true_lbl, false_lbl } });
     code.push_back(Inst_ptr{ new LBL { false_lbl } });
     rght->tran(srce2,symt,code);
     code.push_back(Inst_ptr{ new BIOP{CONJ, dest, srce1, srce2} });
     code.push_back(Inst_ptr{ new JMP {end_lbl} });
     code.push_back(Inst_ptr{ new LBL { true_lbl } });
     code.push_back(Inst_ptr{ new MOV {dest, srce1} });
     code.push_back(Inst_ptr{ new LBL {end_lbl} });
}

void Disj::tran(SymInfo_ptr dest, SymT& symt, Inst_vec& code) {
    std::string true_lbl = symt.add_labl();
    std::string end_lbl = symt.add_labl();
    std::string false_lbl = symt.add_labl();
    //
    SymInfo_ptr srce1 = symt.add_temp(left->type);
     SymInfo_ptr srce2 = symt.add_temp(rght->type);
     //
     left->tran(srce1,symt,code);
     code.push_back(Inst_ptr{ new BRZ { "eq", srce1, true_lbl, false_lbl } });
     code.push_back(Inst_ptr{ new LBL { true_lbl } });
     rght->tran(srce2,symt,code);
     code.push_back(Inst_ptr{ new BIOP{DISJ, dest, srce1, srce2} });
     code.push_back(Inst_ptr{ new JMP {end_lbl} });
     code.push_back(Inst_ptr{ new LBL {false_lbl } });
     code.push_back(Inst_ptr{ new MOV {dest, srce1} });
     code.push_back(Inst_ptr{ new LBL {end_lbl} });
}

void LNeg::tran(SymInfo_ptr dest, SymT& symt, Inst_vec& code) {
    SymInfo_ptr srce = symt.add_temp(expn->type);
     //
     expn->tran(srce,symt,code);
     code.push_back(Inst_ptr{ new UNOP {LNEG, dest, srce} });
}

void IntC::tran(SymInfo_ptr dest, SymT& symt, Inst_vec& code) {
    
    if (std::holds_alternative<IntTy>(expn->type)) {
        
        // Unneeded conversion.
        expn->tran(dest,symt,code);
        
    } else if (std::holds_alternative<StrTy>(expn->type)) {
        
       SymInfo_ptr srce = symt.add_temp(expn->type);
        //
        expn->tran(srce,symt,code);
        code.push_back(Inst_ptr{ new ARG {0,srce}          });
        code.push_back(Inst_ptr{ new CLL {STR_TO_INT_LBL} });
        code.push_back(Inst_ptr{ new RTV {dest}            });

    } else if (std::holds_alternative<BoolTy>(expn->type)) {
        
        // Unneeded conversion since we define True as 1 and False as 0.
        expn->tran(dest,symt,code);

    } else if (std::holds_alternative<UnitTy>(expn->type)) {

        // Unneeded conversion since we define None as 0.
        expn->tran(dest,symt,code);
        
    }
        
    
}

void StrC::tran(SymInfo_ptr dest, SymT& symt, Inst_vec& code) {
    
    if (std::holds_alternative<IntTy>(expn->type)) {
        
        SymInfo_ptr srce = symt.add_temp(expn->type);
        //
        expn->tran(srce,symt,code);
        code.push_back(Inst_ptr{ new ARG {0,srce}          });
        code.push_back(Inst_ptr{ new CLL {INT_TO_STR_LBL} });
        code.push_back(Inst_ptr{ new RTV {dest}            });

    } else if (std::holds_alternative<StrTy>(expn->type)) {

        // No actual conversion needed.
        expn->tran(dest,symt,code);

    } else if (std::holds_alternative<BoolTy>(expn->type)) {
        
        std::string true_lbl = symt.add_labl();
        std::string flse_lbl = symt.add_labl();
        std::string done_lbl = symt.add_labl();
        //
        expn->tran_cndn(true_lbl, flse_lbl, symt, code);
        code.push_back(Inst_ptr{ new LBL {true_lbl}           });
        code.push_back(Inst_ptr{ new STL {dest,TRUE_STRG_LBL} });
        code.push_back(Inst_ptr{ new JMP {done_lbl}           });
        code.push_back(Inst_ptr{ new LBL {true_lbl}           });
        code.push_back(Inst_ptr{ new STL {dest,FLSE_STRG_LBL} });
        code.push_back(Inst_ptr{ new JMP {done_lbl}           });
        code.push_back(Inst_ptr{ new LBL {done_lbl}           });
            
    } else if (std::holds_alternative<UnitTy>(expn->type)) {

        SymInfo_ptr temp = symt.add_temp(expn->type);
        expn->tran(temp,symt,code);
        code.push_back(Inst_ptr{ new STL {dest,NONE_STRG_LBL} });
        
    }
    
}

void SLen::tran(SymInfo_ptr dest, SymT& symt, Inst_vec& code) {
            
    SymInfo_ptr srce = symt.add_temp(expn->type);
    //
    expn->tran(srce,symt,code);
    code.push_back(Inst_ptr{ new ARG {0,srce}          });
    code.push_back(Inst_ptr{ new CLL {STR_LENGTH_LBL} });
    code.push_back(Inst_ptr{ new RTV {dest}            });
    
}

void Ltrl::tran(SymInfo_ptr dest, SymT& symt, Inst_vec& code) {
    if (std::holds_alternative<int>(valu)) {
        
        int ival = std::get<int>(valu);
        //
        code.push_back(Inst_ptr{ new SET {dest,ival} });
        
    } else if (std::holds_alternative<std::string>(valu)) {

        std::string sval = std::get<std::string>(valu);
        std::string strg_lbl = symt.add_strg(sval);
        //
        code.push_back(Inst_ptr{ new STL {dest,strg_lbl} });
        
    } else if (std::holds_alternative<bool>(valu)) {
        
        bool bval = std::get<bool>(valu);
        //
        if (bval) {
            code.push_back(Inst_ptr{ new SET {dest,1} });
        } else {
            code.push_back(Inst_ptr{ new SET {dest,0} });
        }
        
    } else if (std::holds_alternative<unit>(valu)) {
        
        code.push_back(Inst_ptr{ new SET {dest,0} });
        
    }
}

void Lkup::tran(SymInfo_ptr dest, [[maybe_unused]]SymT& symt, Inst_vec& code) {
    code.push_back(Inst_ptr{ new MOV {dest,name_info} });
}

void SGet::tran(SymInfo_ptr dest, SymT& symt, Inst_vec& code) {
    SymInfo_ptr temp = symt.add_temp(StrTy {});
    //
    // Print the prompt.
    prpt->tran_prnt(symt, code);
    //
    // Read user entry into the (shared) input buffer.
    code.push_back(Inst_ptr{ new STL {temp,INPT_BUFF_LBL} });
    code.push_back(Inst_ptr{ new GTS {temp}               });
    //
    // Need to invent a new string that is a copy of what was entered.
    code.push_back(Inst_ptr{ new ARG {0,temp}             });    
    code.push_back(Inst_ptr{ new CLL {STR_EOLNCP_LBL}     });
    code.push_back(Inst_ptr{ new RTV {dest}               });
}

void IGet::tran(SymInfo_ptr dest, SymT& symt, Inst_vec& code) {

    prpt->tran_prnt(symt, code);
    code.push_back(Inst_ptr{ new STL {dest,INPT_BUFF_LBL} });
    code.push_back(Inst_ptr{ new GTI {dest}               });
}

//
// FCll::tran
// PCll::tran
//
// Even though one is an Expn and the other is a Stmt, we put them
// both here. They are so so similar.
//

void FCll::tran(SymInfo_ptr dest, SymT& symt, Inst_vec& code) {

    std::vector<SymInfo_ptr> temps = {};
    for(int i = 0; i<params.size(); i++){
      SymInfo_ptr temp = symt.add_temp(params[i]->type);
      temps.push_back(temp);
      params[i]->tran(temp, symt, code);
    }
    for(int i = 0; i<params.size(); i++){
      code.push_back(Inst_ptr{ new ARG {i, temps[i] }});
    }

    code.push_back(Inst_ptr{ new CLL {name }});
    
    code.push_back(Inst_ptr{ new RTV {dest} });
}

void PCll::tran([[maybe_unused]]std::string exit,
                SymT& symt, Inst_vec& code) {

    std::vector<SymInfo_ptr> temps = {};
    for(int i = 0; i<params.size(); i++){
      SymInfo_ptr temp = symt.add_temp(params[i]->type);
      temps.push_back(temp);
      params[i]->tran(temp, symt, code);
    }
    for(int i = 0; i<params.size(); i++){
      code.push_back(Inst_ptr{ new ARG {i, temps[i] }});
    }

    code.push_back(Inst_ptr{ new CLL {name }});
    
}

// For some `Expn` subclasses we also define:
//
//    Expn::tran_cndn(true_lbl,else_lbl,symt,code)
//
// This translates a boolean condition expressiom into IR such
// that it jumps to `then_lbl` when the expression is `True`,
// and jumps to `else_lbl` when the expression is `False`.
//
// We need only define this for expressions that yield a boolean
// value.

// Here is a default one, used if not overridden by the specific ones below.
void Expn::tran_cndn(std::string true_lbl, std::string flse_lbl,
                     SymT& symt, Inst_vec& code) {

    if (std::holds_alternative<BoolTy>(type)) {
        
        SymInfo_ptr temp = symt.add_temp(BoolTy {});
        //
        tran(temp,symt,code);
        code.push_back(Inst_ptr{new BRZ {"ne",temp,true_lbl,flse_lbl}});
        
    }

}                     

// * * * * *
// These are bogus methods just to make C++ STFU.
// (If someone knows the magic sauce to have C++ know that these can just use
//  their abstract superclass's tran_cndn, that would be awesome.)
//

void Plus::tran_cndn(std::string true_lbl, std::string flse_lbl, SymT& symt, Inst_vec& code) {
    (void)true_lbl;
    (void)flse_lbl;
    (void)symt;
    (void)code;
}
void Mnus::tran_cndn(std::string true_lbl, std::string flse_lbl, SymT& symt, Inst_vec& code) {
    (void)true_lbl;
    (void)flse_lbl;
    (void)symt;
    (void)code;
}
void Tmes::tran_cndn(std::string true_lbl, std::string flse_lbl, SymT& symt, Inst_vec& code) {
    (void)true_lbl;
    (void)flse_lbl;
    (void)symt;
    (void)code;
}
void IDiv::tran_cndn(std::string true_lbl, std::string flse_lbl, SymT& symt, Inst_vec& code) {
    (void)true_lbl;
    (void)flse_lbl;
    (void)symt;
    (void)code;
}
void IMod::tran_cndn(std::string true_lbl, std::string flse_lbl, SymT& symt, Inst_vec& code) {
    (void)true_lbl;
    (void)flse_lbl;
    (void)symt;
    (void)code;
}

// * * * * *

void Conj::tran_cndn(std::string true_lbl, std::string flse_lbl,
                     SymT& symt, Inst_vec& code) {

    SymInfo_ptr dest = symt.add_temp(left->type);
    std::string continue_lbl = symt.add_labl();
    
     SymInfo_ptr srce1 = symt.add_temp(left->type);
     left->tran(srce1,symt,code);
     code.push_back(Inst_ptr{ new BRZ {"eq", srce1, flse_lbl, continue_lbl} });
     code.push_back(Inst_ptr{ new LBL {continue_lbl} });
     SymInfo_ptr srce2 = symt.add_temp(rght->type);
     rght->tran(srce2,symt,code);
     code.push_back(Inst_ptr{ new BIOP{CONJ, dest, srce1, srce2} });
     code.push_back(Inst_ptr{ new BRZ {"eq", dest, flse_lbl, true_lbl} });

}

void Disj::tran_cndn(std::string true_lbl, std::string flse_lbl,
                     SymT& symt, Inst_vec& code) {

    SymInfo_ptr dest = symt.add_temp(left->type);
    std::string continue_lbl = symt.add_labl();
    
     SymInfo_ptr srce1 = symt.add_temp(left->type);
     left->tran(srce1,symt,code);
     code.push_back(Inst_ptr{ new BRZ {"eq", srce1, continue_lbl, true_lbl} });
     code.push_back(Inst_ptr{ new LBL {continue_lbl} });
     SymInfo_ptr srce2 = symt.add_temp(rght->type);
     rght->tran(srce2,symt,code);
     code.push_back(Inst_ptr{ new BIOP{DISJ, dest, srce1, srce2} });
     code.push_back(Inst_ptr{ new BRZ {"eq", dest, flse_lbl, true_lbl} });
}

void LNeg::tran_cndn(std::string true_lbl, std::string flse_lbl,
                     SymT& symt, Inst_vec& code) {
     expn->tran_cndn(flse_lbl, true_lbl, symt, code);
}

void Less::tran_cndn(std::string true_lbl, std::string flse_lbl,
                      SymT& symt, Inst_vec& code) {
     SymInfo_ptr srce1 = symt.add_temp(left->type);
     SymInfo_ptr srce2 = symt.add_temp(rght->type);
     //
     left->tran(srce1,symt,code);
     rght->tran(srce2,symt,code);
     code.push_back(Inst_ptr{ new BRA {"lt", srce1, srce2, true_lbl, flse_lbl} });
}

void LsEq::tran_cndn(std::string true_lbl, std::string flse_lbl,
                      SymT& symt, Inst_vec& code) {
     SymInfo_ptr srce1 = symt.add_temp(left->type);
     SymInfo_ptr srce2 = symt.add_temp(rght->type);
     //
     left->tran(srce1,symt,code);
     rght->tran(srce2,symt,code);
     code.push_back(Inst_ptr{ new BRA {"le", srce1, srce2, true_lbl, flse_lbl} });
}

void Equl::tran_cndn(std::string true_lbl, std::string flse_lbl,
                      SymT& symt, Inst_vec& code) {
    SymInfo_ptr srce1 = symt.add_temp(left->type);
     SymInfo_ptr srce2 = symt.add_temp(rght->type);
     //
     left->tran(srce1,symt,code);
     rght->tran(srce2,symt,code);
     code.push_back(Inst_ptr{ new BRA {"eq", srce1, srce2, true_lbl, flse_lbl} });
}

void Lkup::tran_cndn(std::string true_lbl, std::string flse_lbl,
                      [[maybe_unused]]SymT& symt, Inst_vec& code) { 
    SymInfo_ptr srce = symt.add_temp(name_info->type);
    code.push_back(Inst_ptr{ new MOV {srce, name_info} });
    code.push_back(Inst_ptr{ new BRZ {"eq", srce, flse_lbl, true_lbl} });
}

void Ltrl::tran_cndn(std::string true_lbl, std::string flse_lbl,
                      [[maybe_unused]]SymT& symt, Inst_vec& code) { 
    bool bval = std::get<bool>(valu);
    if (bval) {
        code.push_back(Inst_ptr{new JMP {true_lbl}});
    } else {
        code.push_back(Inst_ptr{new JMP {flse_lbl}});
    }
}

//
// Expn::tran_prnt(symt,code)
//
// Generates IR code for printing the value of an expression.
// This is used by Prnt::tran, SGet::tran, and IGet::tran.
//
void Expn::tran_prnt(SymT& symt, Inst_vec& code) {
    
    if (std::holds_alternative<IntTy>(type)) {
        
        SymInfo_ptr temp = symt.add_temp(IntTy {});
        
        tran(temp, symt, code);
        code.push_back(Inst_ptr{ new PTI {temp} });
        
    } else {

        SymInfo_ptr temp = symt.add_temp(StrTy {});
        //
        if (std::holds_alternative<StrTy>(type)) {
            
            tran(temp, symt, code);
            
        } else if (std::holds_alternative<BoolTy>(type)) {
            
            std::string true_lbl = symt.add_labl();
            std::string flse_lbl = symt.add_labl();
            std::string done_lbl = symt.add_labl();
            //
            tran_cndn(true_lbl, flse_lbl, symt, code);
            code.push_back(Inst_ptr{ new LBL {true_lbl}           });
            code.push_back(Inst_ptr{ new STL {temp,TRUE_STRG_LBL} });
            code.push_back(Inst_ptr{ new JMP {done_lbl}           });
            code.push_back(Inst_ptr{ new LBL {flse_lbl}           });
            code.push_back(Inst_ptr{ new STL {temp,FLSE_STRG_LBL} });
            code.push_back(Inst_ptr{ new JMP {done_lbl}           });
            code.push_back(Inst_ptr{ new LBL {done_lbl}           });
            
        } else if (std::holds_alternative<UnitTy>(type)) {
            
            tran(temp,symt,code);
            code.push_back(Inst_ptr{ new STL {temp,NONE_STRG_LBL} });
            
        }
        //
        code.push_back(Inst_ptr{ new PTS {temp} });
    }
}
