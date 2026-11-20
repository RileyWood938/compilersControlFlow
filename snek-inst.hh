#ifndef _SNEK_INST_HH
#define _SNEK_INST_HH

//
// Objects used for compilation and assembly of a Snek program
// to a MIPS program.
//
// It defines subclasses of Inst. These are pseudo-instructions

// during its staged conversion to a MIPS program.
//

#include <vector>
#include <utility>
#include <string>
#include <memory>
#include "snek-check.hh"

class Inst;
typedef std::shared_ptr<Inst> Inst_ptr;
typedef std::vector<Inst_ptr> Inst_vec;

enum InstType
{
 Lbl, Cll, Jmp, Bra, Brz, Rtn, Other
};

enum Biops
{
  ADD, SUB, MUL, DIV, MOD, EQ, LT, LEQ, DISJ, CONJ
};

enum Unops
{
  LNEG, INEG
};


//
//
// ************************************************************
//
// class Inst
//
// A sequence of pseudo-instructions forms the intermediate
// representation for the staged conversion of a program's code
// to its assembled MIPS code.
//
// Pseudo-instructions are, for the most part, very nearly the same as
// MIPS machine instructions except, rather than operating on MIPS
// registers, the can operate on arbirary "temporary" variables. And
// so their work isn't directly tied to a specific processor.  Below
// this class definition are derived subclasses for the variety of
// pseudo-instructions, like ADD, SET, BLT, JMP, etc. that directly
// correspond to machine instructions. Others like ENTER, LEAVE, RTN,
// ARG, CLL, RTV are used for managing calls amongst the components of
// an assembled program. There are also LBL instructions for labelling
// code sections for JMP, BLT, CLL, etc.
//
// We've also included pseudo-instructions like GTS, PTI, PTS, CAT, REP,
// and others that will require system calls (for input/output) or for
// working with strings.
//
// Note that the constructors of Inst subclasses do little work other
// than fill in the struct's info from the parameters.
//
// Methods of Inst:
// ----------------
//
// * toMIPS - This converts the pseudo-instruction into a sequence of
//            MIPS instructions, outputting them to the give output
//            stream. This is performed in PASS 3 of compilation.
//
// This method takes a SymT object which contains information for
// assembling each function component of the program, namely the stack
// frame locations of each variable and temporary. It also tracks
// whole-program information like string constants.
//

class Inst {
public:
    virtual void toMIPS(std::ostream& os,  SymT& symt) const = 0;
    virtual ~Inst() = default;
    InstType getType() {return Type;};
  protected:
    InstType Type = Other;
};

typedef std::shared_ptr<Inst> Inst_ptr;
typedef std::vector<Inst_ptr> Inst_vec;

//
// Basic pseudo-instructions.
//
//   SET d,v     - sets a temporary to an integer value.
//   STL d,l     - sets a temporary to the address of a label.
//   MOV d,s     - copies one temporary's value to another's.
//   XXX d,s1,s2 - applies op XXX to temps, result into another.
//                 where XXX is ADD, SUB, MUL, DIV, MOD
//   NEG d,s     - conegates a temporary into another.
//   NOP         - does nothing; "no operation"
//
class SET : public Inst {
public:
    SymInfo_ptr dst;
    int val;
    SET(SymInfo_ptr d, int v) : dst {d}, val {v} { }
    void toMIPS(std::ostream& os, SymT& symt) const;
};

class STL : public Inst {
public:
    SymInfo_ptr dst;
    std::string lbl;
    STL(SymInfo_ptr d, std::string l) : dst {d}, lbl {l} { }
    void toMIPS(std::ostream& os, SymT& symt) const;
};

class MOV : public Inst {
public:
    SymInfo_ptr dst;
    SymInfo_ptr src;
    MOV(SymInfo_ptr d, SymInfo_ptr s) : dst {d}, src {s} {}
    void toMIPS(std::ostream& os, SymT& symt) const;
};

class ADD : public Inst {
public:
    SymInfo_ptr dst;
    SymInfo_ptr src1;
    SymInfo_ptr src2;
    ADD(SymInfo_ptr d, SymInfo_ptr s1, SymInfo_ptr s2) : dst {d}, src1 {s1}, src2 {s2} {}
    void toMIPS(std::ostream& os, SymT& symt) const;
};

class BIOP : public Inst {
public:
    SymInfo_ptr dst;
    SymInfo_ptr src1;
    SymInfo_ptr src2;
    Biops op;
    BIOP(Biops op, SymInfo_ptr d, SymInfo_ptr s1, SymInfo_ptr s2) : op{op}, dst {d}, src1 {s1}, src2 {s2} {}
    void toMIPS(std::ostream& os, SymT& symt) const;
};

class UNOP : public Inst{
public:
  SymInfo_ptr dst;
  SymInfo_ptr src;
  Unops op;
  UNOP(Unops op, SymInfo_ptr d, SymInfo_ptr e) :  op{op}, dst{d}, src{e} {}
  void toMIPS(std::ostream& os, SymT& symt) const;
};

class NOP : public Inst {
public:
    NOP(void) { } 
    void toMIPS(std::ostream& os, SymT& symt) const;
};


//
// Pseudo-instructions for jumping around within the code.
//
//   LBL l              - labels a series of pseudo-instructions
//   JMP l              - jump unconditionally
//   BRA cn,s1,s2,lt,lf - branch according to a condition
//                        cn is "lt", "eq", "le"
//   BRZ cn,s,lt,lf - branch according to a comparison against 0
//                        cn is "ltz", "eqz", "lez"
//
class LBL : public Inst {
public:
    std::string lbl;
    LBL(std::string l) : lbl {l} {Type = Lbl;}
    void toMIPS(std::ostream& os, SymT& symt) const;
};

class BRA : public Inst {
public:
    std::string cndn; // One of "lt", "eq", "le"
    SymInfo_ptr src1;
    SymInfo_ptr src2;
    std::string lblt;
    std::string lblf;
    BRA(std::string cn, SymInfo_ptr  s1, SymInfo_ptr s2,
        std::string lt, std::string lf) :
        cndn {cn}, src1 {s1}, src2 {s2}, lblt {lt}, lblf {lf} {Type = Bra;}
    void toMIPS(std::ostream& os, SymT& symt) const;
};

class BRZ : public Inst {
public:
    std::string cndn; // One of "lt", "eq", "le"
    SymInfo_ptr src;
    std::string lblt;
    std::string lblf;
    BRZ(std::string cn, SymInfo_ptr  s, std::string lt, std::string lf) :
        cndn {cn}, src {s}, lblt {lt}, lblf {lf} { Type = Brz; }
    void toMIPS(std::ostream& os, SymT& symt) const;
};

class JMP : public Inst {
public:
    std::string lbl;
    JMP(std::string l) : lbl {l} {}
    void toMIPS(std::ostream& os, SymT& symt) const;
};

//
// Pseudo-instructions for the called function.
//
// ENTER - sets up call stack frame for the function.
// RTN s - sets the return value
// LEAVE - takes down frame; returns
// 
//
class ENTER : public Inst {
public:
    ENTER(void) {}
    void toMIPS(std::ostream& os, SymT& symt) const;
};

class RTN : public Inst {
public:
    SymInfo_ptr src;
    RTN(SymInfo_ptr s) : src {s} {Type = Rtn;}
    void toMIPS(std::ostream& os, SymT& symt) const;
};

class LEAVE : public Inst {
public:
    LEAVE(void) {}
    void toMIPS(std::ostream& os, SymT& symt) const;
};

//
// Pseudo-instructions for calling a function.
//
// ARG i,s - sets the i-th argument for a call
// CLL l   - calls the labelled function code
// RTV d   - gets the returned value
// 
//
class ARG : public Inst {
public:
    int idx;
    SymInfo_ptr src;
    ARG(int i, SymInfo_ptr s) : idx {i}, src {s} {}
    void toMIPS(std::ostream& os, SymT& symt) const;
};

class RTV : public Inst {
public:
    SymInfo_ptr dst;
    RTV(SymInfo_ptr d) : dst {d} {}
    void toMIPS(std::ostream& os, SymT& symt) const;
};

class CLL : public Inst {
public:
    std::string lbl;
    CLL(std::string l) : lbl {l} {Type = Cll;}
    void toMIPS(std::ostream& os, SymT& symt) const;
};

//
// Pseudo-instructions for system calls.
//
// GTI d - Gets a integer of input into d.
// PTI s - Outputs the integer value of s.
// GTS d - Copy an input string into a buffer at address d.
// PTS s - Outputs a string sitting at an address s.
//
//
class GTI : public Inst {
public:
    SymInfo_ptr dst;
    GTI(SymInfo_ptr d) : dst {d} {} 
    void toMIPS(std::ostream& os, SymT& symt) const;
};

class PTI : public Inst {
public:
    SymInfo_ptr src;
    PTI(SymInfo_ptr s) : src {s} { } 
    void toMIPS(std::ostream& os, SymT& symt) const;
};

class GTS : public Inst {
public:
    SymInfo_ptr dst;
    GTS(SymInfo_ptr d) : dst {d} {} 
    void toMIPS(std::ostream& os, SymT& symt) const;
};

class PTS : public Inst {
public:
    SymInfo_ptr src;
    PTS(SymInfo_ptr s) : src {s} { } 
    void toMIPS(std::ostream& os, SymT& symt) const;
};


//
// Pseudo-instructions for commenting the generated code.
//
class CMT : public Inst {
public:
    std::string msg;
    CMT(std::string m) : msg {m} {}
    void toMIPS(std::ostream& os, SymT& symt) const;
};


#endif

