#include <iostream>
#include <fstream>
#include <cstring>

#include "snek-ast.hh"
#include "snek-flex.hh"
#include "snek-bison.tab.hh"
#include "snek-util.hh"
#include "snek-flow.hh"
#include "snkc.hh"

//
// snkc - a Snek compiler
//
// Usage: ./snkc <Snek source file name>
//
// This command compiles a Snek program into MIPS source. If the
// source file's name is `foo.snk` It will generate the MIPS source
// `foo.s` within the same folder. This source can be run using the
// SPIM text-based MIPS32 emulator.
//
// The code is heavily reliant upon:
//
// * snek-ast.{cc,hh} - defines the AST for our language, particularly
//                      the `tran` and `tran_cndn` method signatures.
// * snek-check.{cc,hh} - annotates the AST with type information in
//                        preparation for compilation
// * snek-inst.{cc,hh} - defines the IR, performs translation/compilation
//                       with tran/tran_cndn
// * snek-mips.cc - generates MIPS from IR code
//

// * * * * *
//
// Snek::Driver methods.
//
// This class just houses the components of the Snek compiler.  We
// wrote it this way just to prevent some deallocation errors due to
// sharing pointers in our interfacing with Flex/Bison, programs built
// in a more permissive manner (and originally for C).
//

Snek::Driver::Driver(std::string filename) :
    src_name {filename}
{
    src_stream = istream_ptr { new std::ifstream { src_name } };
}

// parse()
//
// Checks the file's stream, builds the lexer for it, then parses the
// file's contents. The parser sets the `prgm` AST using the `set`
// method.
//
void Snek::Driver::parse(void) {
    if (src_stream->fail()) {
        Locn locn {src_name};
        std::string mesg = "Unable to open file. Does the file exist?";
        throw SnekError {locn, mesg};
    }
    lexer = Lexer_ptr { new Snek::Lexer { src_stream.get(), src_name } };
    Snek::Lexer& lexer_local = *lexer;
    parser = Parser_ptr { new Snek::Parser { lexer_local, *this } };
    parser->parse();
}

// check
//
// Type checks the Snek program and annotates the AST with type info.
//
void Snek::Driver::check(void) {
    program->check();
}

// compile()
//
// Compiles the Snek program to MIPS assembly.
//
void Snek::Driver::compile(void) {
    std::ofstream out_stream { };
    size_t thedot = src_name.find_last_of("."); 
    std::string out_name = src_name.substr(0, thedot) + ".s"; 
    out_stream.open(out_name);
    program->compile(out_stream);
    out_stream.close();
}

// dump(...)
//
// Outputs the Snek program, either by depicting its AST, or by
// a "pretty" version that mimics the original source code.
//
void Snek::Driver::dump(bool pretty) {
    if (pretty) {
        program->output(std::cout);
    } else {
        program->dump(std::cout);
    }
}

void Snek::Driver::flow(){
  flowGraph =  std::shared_ptr<Flow> {  new Flow(program->main_code)};
    
}

// extract_filename(argc.argv)
//
// Gets the name+path of the Snek source file in a not particularly
// sophisticated way.
//
char* extract_filename(int argc, char** argv) {
    for (int i=1; i<argc; i++) {
        if (argv[i][0] != '-') return argv[i];
    }
    return nullptr;
}

// * * * * * 
//
// main - the Snek compiler
//
int main(int argc, char** argv) {
    
    char* filename = extract_filename(argc,argv);
    
    if (filename) {
        
        Snek::Driver snek { filename };
        
        //
        // Catch Snek errors.
        //
        try {
            
            //
            // Parse.
            //
            snek.parse();

            //
            // Check.
            //
            snek.check();
            
            //
            // Compile.
            //
            snek.compile();
            
        } catch (SnekError se) {
            
            //
            // Report the error.
            //
            std::cerr << se.what() << std::endl;

        } 
std::printf("starting flow\n");
            snek.flow();
std::printf("done with flow\n");

    } else {
        //
        // Give basic command line help.
        //
        std::cerr << "usage: "
                  << argv[0]
                  << " <Snek source file>"
                  << std::endl;
    }
}
