#include <iostream>
#include "mygrammar2Parser.h"
#include "mygrammar2Lexer.h"
#include "mygrammar2BaseVisitor.h"

int main() {
    std::string expression = "10-2;3-4;5*2+3*4;";  // here your pascal program should be set
    std::stringstream stream(expression);
    
    antlr4::ANTLRInputStream input(stream);
    mygrammar2Lexer lexer(&input);
    antlr4::CommonTokenStream tokens(&lexer);
    mygrammar2Parser parser(&tokens);
    
    mygrammar2BaseVisitor visitor;  // here your visitor implementation should be used
    visitor.visit(parser.prog());
    
    // result output
    
    return 0;
}
