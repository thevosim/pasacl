#include <iostream>
#include <sstream>
#include "mygrammar2Parser.h"
#include "mygrammar2Lexer.h"
#include "MyVisitor.h"

int main() 
{    std::string expression = 
        "a := 13.37;\n"
        "b := 14.4;\n"
        "if (a > b) begin\n"
        "  write(a + b);\n"
        "end else begin\n"
        "  write(a - b);\n"
        "end\n"
        "while (b > 0) begin\n"
        "  b := b - 2.3;\n"
        "end\n"
        "write(b);\n";
        
    std::stringstream stream(expression);
    
    antlr4::ANTLRInputStream input(stream);
    mygrammar2Lexer lexer(&input);
    antlr4::CommonTokenStream tokens(&lexer);
    mygrammar2Parser parser(&tokens);
    
    MyVisitor visitor;
    visitor.visit(parser.prog());
    
    return 0;
}