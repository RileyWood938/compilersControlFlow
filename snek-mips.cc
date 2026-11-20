#include <iostream>
#include <fstream>
#include "snek-inst.hh"
#include "snek-ast.hh"
#include "snek-check.hh"
#include "snek-util.hh"

#define RETURN_ADDRESS "saved_return_address"
#define FRAME_POINTER  "saved_frame_pointer"

//
// snek-mips.cc
//
// This gives the code for compiling the IR into MIPS32 code, outputting
// it to a provided `std::ostream`. At the top level, it defines
//
//     Prgm::compile
//
// which relies on
//
//     defn_compile
//
// to produce MIPS32 code for every `def` body and for the `main`
// script.
//
// These functions, in turn, rely on `Inst::toMIPS` which is
// implemented for any sub-class of `Inst`.
//

void append_library(std::ostream& os, std::string lib_name) {
    std::ifstream lib_stream { lib_name };
    char c;
    while (lib_stream.get(c)) {
        os.put(c);
    }
}

// compile_defn(os,symt,code)
//
// Generate MIPS32 code into `os`, relying on `symt` to figure out
// frame locations of variables and temporaries. This sets up the
// frame information, marking things in the `symt`, then walks through
// `code` and converts each IR instruction (using `toMIPS`) into
// MIPS32 code.
//
void compile_defn(std::ostream& os, SymT& symt, Inst_vec& code) {
    int num_frmls = symt.get_frmls_size();
    int num_locls = symt.get_locls().size();
    int num_cargs = 4; // Max # of args of any F/PCll within this def.

    // Calculate a double-word aligned frame size.
    int frame_size = 4*(num_locls + num_cargs + 2);
    if (frame_size % 8 != 0) {
        frame_size += 4;
    }
    
    //
    // Frame layout according to calling conventions.
    //
    // See: https://courses.cs.washington.edu/courses/cse410/
    //              09sp/examples/MIPSCallingConventionsSummary.pdf
    //
    
    // Formal parameters sit above the frame.
    for (int i = 0; i < num_frmls; i++) {
        SymInfo_ptr frml = symt.get_frml(i);
        frml->set_frame_offset(i*4);
    }

    int offset = -4;
        
    // Locals sit next.
    for (SymInfo_ptr locl : symt.get_locls()) {
        locl->set_frame_offset(offset);
        offset -= 4;
    }

    // Saved registers sit next.
    SymInfo_ptr ra = symt.add_locl(RETURN_ADDRESS, IntTy{}); // Really, a word.
    SymInfo_ptr fp = symt.add_locl(FRAME_POINTER, IntTy{});  // Really, a word.
    ra->set_frame_offset(offset);
    offset -= 4;
    fp->set_frame_offset(offset);
    offset -= 4;

    symt.set_frame_size(frame_size);

    // Possible arguments to calls sit last.

    for (Inst_ptr inst : code) {
        inst->toMIPS(os,symt);
    }
 }

// Prgm::compile(os)
//
// Generate MIPS32 code into `os`, relying on `compile_defn` to generate
// the machine code for each of the `def`s and the `main` script. It also
// sets up the global information about all the string constants that were
// discovered duting translation to the IR. 
//
// The resulting file (represented by `os`) will contain a SPIM-executable
// .s file.
//
void Prgm::compile(std::ostream& os) {

    // Translate the AST to IR.
    //
    translate();

    // Generate the `.data` section filled with string constants.
    //
    os << "\t.data" << std::endl;
    for (std::pair<Name,std::string> lbl_strg : glbl_symt_ptr->get_strgs()) {
        std::string lbl = lbl_strg.first;
        std::string strg = "\"" + re_escape(lbl_strg.second) + "\"";
        os << lbl << ":" << std::endl;
        os << "\t.asciiz " << strg << std::endl;
    }
    
    // Generate the `.text` section filled with `main` and each `def`'s
    // (labelled) code.
    //
    os << "\t.text" << std::endl;
    os << "\t.globl main" << std::endl;
    compile_defn(os,main_symt,main_code);
    for (std::pair<Name,Defn_ptr> dfpr : defs) {
        Defn_ptr defn = dfpr.second;
        compile_defn(os,defn->symt,defn->code);
    }

    append_library(os,"strlib-clean.s");    
}

//
// Inst::toMIPS(os,symt)
//
// Method for generating MIPS code that performs the work of a
// pseudo-instruction (an object derived from class Inst).
//
// The method outputs a series of MIPS instructions to the output
// stream `os`, using information about frame variables and strings
// held in `symt`. In particular, it loads variables from the stack
// frame at their assigned offset within the frame to set some MIPS
// registers and/or stores register values to the stack frame if they
// are being updated.
// 
// We define this method for each subclass of Inst.
//
void ENTER::toMIPS(std::ostream& os, SymT& symt) const {
    
    // Get frame slots for saved registers.
    SymInfo_ptr ra = symt.lookup_in_scope(RETURN_ADDRESS);
    SymInfo_ptr fp = symt.lookup_in_scope(FRAME_POINTER);

    // Generate the prologue.
    os << "\t" << "sw $ra," << ra->get_frame_offset() << "($sp)" << std::endl;
    os << "\t" << "sw $fp," << fp->get_frame_offset() << "($sp)" << std::endl;
    os << "\t" << "move $fp, $sp" << std::endl;
    os << "\t" << "addi $sp,$sp,-" << symt.get_frame_size() << std::endl;
    for (unsigned int argi = 0; argi < symt.get_frmls_size(); argi++) {
        SymInfo_ptr pram = symt.get_frml(argi);
        int slot = pram->get_frame_offset();
        os << "\t" << "sw $a" << argi << "," << slot << "($fp)" << std::endl;
    }
}
//
void LEAVE::toMIPS(std::ostream& os, SymT& symt) const {
    
    // Get frame slots for saved registers.
    SymInfo_ptr ra = symt.lookup_in_scope(RETURN_ADDRESS);
    SymInfo_ptr fp = symt.lookup_in_scope(FRAME_POINTER);

    // Generate the epilogue.
    os << "\t" << "lw $ra," << ra->get_frame_offset() << "($fp)" << std::endl;
    os << "\t" << "lw $fp," << fp->get_frame_offset() << "($fp)" << std::endl;
    os << "\t" << "addi $sp,$sp," << symt.get_frame_size() << std::endl;
    os << "\t" << "jr $ra" << std::endl;
}
//
void SET::toMIPS(std::ostream& os,
                 [[maybe_unused]]SymT& symt) const {
  os << "\t" << "li $t0," << val << std::endl;
  os << "\t" << "sw $t0," << dst->get_frame_offset() << "($fp)" << std::endl;
}
//
void STL::toMIPS(std::ostream& os,
                 [[maybe_unused]]SymT& symt) const {
    os << "\t" << "la $t0," << lbl << std::endl;
    os << "\t" << "sw $t0," << dst->get_frame_offset() << "($fp)" << std::endl;
}
//
void MOV::toMIPS(std::ostream& os,
                 [[maybe_unused]]SymT& symt) const {
  os << "\t" << "lw $t1," << src->get_frame_offset() << "($fp)" << std::endl;
  os << "\t" << "sw $t1," << dst->get_frame_offset() << "($fp)" << std::endl;
}
//
void RTV::toMIPS(std::ostream& os,
                 [[maybe_unused]]SymT& symt) const {
    os << "\t" << "sw $v0," << dst->get_frame_offset() << "($fp)" << std::endl;
}
// referenced https://asm-editor.specy.app/documentation/mips/syscall
void GTI::toMIPS(std::ostream& os, //RILEY
                 [[maybe_unused]]SymT& symt) const {
    os << "\t" << "li $v0,5" << std::endl;
    os << "\t" << "syscall" << std::endl;
    os << "\t" << "sw $v0," << dst->get_frame_offset() << "($fp)" << std::endl;
}
//
void GTS::toMIPS(std::ostream& os,
                 [[maybe_unused]]SymT& symt) const {
    os << "\t" << "li $v0,8" << std::endl;
    os << "\t" << "lw $a0," << dst->get_frame_offset() << "($fp)" << std::endl;
    os << "\t" << "li $a1,80" << std::endl; // Input buffer is 80 characters long.
    os << "\t" << "syscall" << std::endl;
}
//
void NOP::toMIPS(std::ostream& os,
                 [[maybe_unused]]SymT& symt) const {
    os << "\t" << "nop" << std::endl;
}
//referenced this: https://asm-editor.specy.app/documentation/mips/syscall
void PTI::toMIPS(std::ostream& os, //RILEY
                 [[maybe_unused]]SymT& symt) const {
    os << "\t" << "lw $a0," << src->get_frame_offset() << "($fp)" << std::endl;
    os << "\t" << "li $v0,1" << std::endl;
    os << "\t" << "syscall" << std::endl;
}
//
void PTS::toMIPS(std::ostream& os,
                 [[maybe_unused]]SymT& symt) const {
    os << "\t" << "li $v0,4" << std::endl;
    os << "\t" << "lw $a0," << src->get_frame_offset() << "($fp)" << std::endl;
    os << "\t" << "syscall" << std::endl;
}
//
void ADD::toMIPS(std::ostream& os,
                 [[maybe_unused]]SymT& symt) const {
    os << "\t" << "lw $t1," << src1->get_frame_offset() << "($fp)" << std::endl;
    os << "\t" << "lw $t2," << src2->get_frame_offset() << "($fp)" << std::endl;
    os << "\t" << "add $t0,$t1,$t2" << std::endl;
    os << "\t" << "sw $t0," << dst->get_frame_offset() << "($fp)" << std::endl;
}

void BIOP::toMIPS(std::ostream& os, //RILEY
                 [[maybe_unused]]SymT& symt) const {
    os << "\t" << "lw $t1," << src1->get_frame_offset() << "($fp)" << std::endl;
    os << "\t" << "lw $t2," << src2->get_frame_offset() << "($fp)" << std::endl;
//
    switch (op)
    {
case ADD:
   os << "\t" << "add $t0,$t1,$t2" << std::endl;
   break;
case MUL:
   os << "\t" << "mult $t1,$t2" << std::endl;
   os << "\t" << "mflo $t0" << std::endl;
      break;
case SUB:
   os << "\t" << "sub $t0,$t1,$t2" << std::endl;
      break;
case DIV:
   os << "\t" << "div $t1,$t2" << std::endl;
   os << "\t" << "mflo $t0" << std::endl;
      break;
case MOD:
   os << "\t" << "div $t1,$t2" << std::endl;
   os << "\t" << "mfhi $t0" << std::endl;
      break;
case EQ:
    os << "\t" << "seq $t0,$t1,$t2" << std::endl;
   //trying to do this with stl and nor got me in a big mess because it's bitwise and not logical. Thanks to Vivek for helping me out with that nasty bug.
      break;
case LT:
   os << "\t" << "slt $t0,$t1,$t2" << std::endl;
      break;
case LEQ:
      os<< "\t" << "sle $t0,$t1,$t2" << std::endl;
      //os << "\t" << "slt $t0,$t2,$t1" << std::endl;
      //os << "\t" << "nor $t0,$t0,$t0" << std::endl;
      break;
case DISJ: 
   os << "\t" << "or $t0,$t1,$t2" << std::endl;
      break;
case CONJ:
   os << "\t" << "and $t0,$t1,$t2" << std::endl;
  break;
    }
//
    os << "\t" << "sw $t0," << dst->get_frame_offset() << "($fp)" << std::endl;
}

void UNOP::toMIPS(std::ostream& os, //RILEY
                 [[maybe_unused]]SymT& symt) const {
    os << "\t" << "lw $t1," << src->get_frame_offset() << "($fp)" << std::endl;
//
    switch (op)
    {
case LNEG:
   os << "\t" << "seq $t0,$t1,$zero" << std::endl;
  //os << "\t" << "nor $t0,$t1,$t1" << std::endl;
   break;
case INEG:
   os << "\t" << "sub $t0,$zero,$t1" << std::endl;
      break;
    }
//
    os << "\t" << "sw $t0," << dst->get_frame_offset() << "($fp)" << std::endl;
}
//
void RTN::toMIPS(std::ostream& os,
                 [[maybe_unused]]SymT& symt) const {
    os << "\t" << "lw $v0," << src->get_frame_offset() << "($fp)" << std::endl;
}
//
void BRA::toMIPS(std::ostream& os,
                 [[maybe_unused]]SymT& symt) const {
    os << "\t" << "lw $t1," << src1->get_frame_offset() << "($fp)" << std::endl;
    os << "\t" << "lw $t2," << src2->get_frame_offset() << "($fp)" << std::endl;
    os << "\t" << "b" << cndn << " $t1,$t2," << lblt << std::endl;
    os << "\t" << "j " << lblf << std::endl;
}
//
void BRZ::toMIPS(std::ostream& os,
                 [[maybe_unused]]SymT& symt) const {
    os << "\t" << "lw $t1," << src->get_frame_offset() << "($fp)" << std::endl;
    os << "\t" << "b" << cndn << " $t1,$zero," << lblt << std::endl;
    os << "\t" << "j " << lblf << std::endl;
}
//
void JMP::toMIPS(std::ostream& os,
                 [[maybe_unused]]SymT& symt) const {
    os << "\t" << "j " << lbl << std::endl;
}
//
void CLL::toMIPS(std::ostream& os,
                 [[maybe_unused]]SymT& symt) const {
    os << "\t" << "jal " << lbl << std::endl; //RILEY
}
//
void LBL::toMIPS(std::ostream& os,
                 [[maybe_unused]]SymT& symt) const {
    os << lbl << ":" << std::endl;
}
//
void CMT::toMIPS(std::ostream& os,
                 [[maybe_unused]]SymT& symt) const {
    os << "\t\t\t\t#" << msg << std::endl;
}
//
void ARG::toMIPS(std::ostream& os,
                 [[maybe_unused]]SymT& symt) const {
    os << "\t" << "lw $a" << idx << "," << src->get_frame_offset() << "($fp)" << std::endl; //RILEY
}
