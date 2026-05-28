#pragma once
#include "mygrammar2BaseVisitor.h"
#include <map>
#include <string>
#include <any>

class MyVisitor : public mygrammar2BaseVisitor 
{
private:
    std::map<std::string, double> memory;

public:
    virtual std::any visitProg(mygrammar2Parser::ProgContext *ctx) override;
    virtual std::any visitBlockStmt(mygrammar2Parser::BlockStmtContext *ctx) override;
    virtual std::any visitAssignStmt(mygrammar2Parser::AssignStmtContext *ctx) override;
    virtual std::any visitIfStmt(mygrammar2Parser::IfStmtContext *ctx) override;
    virtual std::any visitWhileStmt(mygrammar2Parser::WhileStmtContext *ctx) override;
    virtual std::any visitWriteStmt(mygrammar2Parser::WriteStmtContext *ctx) override;
    
    virtual std::any visitParenExpr(mygrammar2Parser::ParenExprContext *ctx) override;
    virtual std::any visitMulDivExpr(mygrammar2Parser::MulDivExprContext *ctx) override;
    virtual std::any visitAddSubExpr(mygrammar2Parser::AddSubExprContext *ctx) override;
    virtual std::any visitCompExpr(mygrammar2Parser::CompExprContext *ctx) override;
    virtual std::any visitNumberExpr(mygrammar2Parser::NumberExprContext *ctx) override;
    virtual std::any visitIdExpr(mygrammar2Parser::IdExprContext *ctx) override;
};