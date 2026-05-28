#include "MyVisitor.h"
#include <iostream>

std::any MyVisitor::visitProg(mygrammar2Parser::ProgContext* ctx) 
{
    for (auto stmt : ctx->stmt()) 
    {
        visit(stmt);
    }
    return {};
}

std::any MyVisitor::visitBlockStmt(mygrammar2Parser::BlockStmtContext* ctx) 
{
    for (auto stmt : ctx->stmt()) 
    {
        visit(stmt);
    }
    return {};
}

std::any MyVisitor::visitAssignStmt(mygrammar2Parser::AssignStmtContext* ctx) 
{
    std::string id = ctx->ID()->getText();
    double val = std::any_cast<double>(visit(ctx->expr()));
    memory[id] = val;
    return {};
}

std::any MyVisitor::visitIfStmt(mygrammar2Parser::IfStmtContext* ctx) 
{
    double condition = std::any_cast<double>(visit(ctx->expr()));
    if (condition != 0.0) 
    {
        visit(ctx->stmt(0));
    } 
    else if (ctx->stmt().size() > 1) 
    {
        visit(ctx->stmt(1));
    }
    return {};
}

std::any MyVisitor::visitWhileStmt(mygrammar2Parser::WhileStmtContext* ctx) 
{
    while (std::any_cast<double>(visit(ctx->expr())) != 0.0) 
    {
        visit(ctx->stmt());
    }
    return {};
}

std::any MyVisitor::visitWriteStmt(mygrammar2Parser::WriteStmtContext* ctx) 
{
    double val = std::any_cast<double>(visit(ctx->expr()));
    std::cout << val << std::endl;
    return {};
}

std::any MyVisitor::visitParenExpr(mygrammar2Parser::ParenExprContext* ctx) 
{
    return visit(ctx->expr());
}

std::any MyVisitor::visitMulDivExpr(mygrammar2Parser::MulDivExprContext* ctx) 
{
    double left = std::any_cast<double>(visit(ctx->expr(0)));
    double right = std::any_cast<double>(visit(ctx->expr(1)));
    if (ctx->MUL()) return left*  right;
    return left / right;
}

std::any MyVisitor::visitAddSubExpr(mygrammar2Parser::AddSubExprContext* ctx) 
{
    double left = std::any_cast<double>(visit(ctx->expr(0)));
    double right = std::any_cast<double>(visit(ctx->expr(1)));
    if (ctx->PLUS()) return left + right;
    return left - right;
}

std::any MyVisitor::visitCompExpr(mygrammar2Parser::CompExprContext* ctx) 
{
    double left = std::any_cast<double>(visit(ctx->expr(0)));
    double right = std::any_cast<double>(visit(ctx->expr(1)));
    if (ctx->EQ()) return static_cast<double>(left == right);
    if (ctx->NEQ()) return static_cast<double>(left != right);
    if (ctx->LT()) return static_cast<double>(left < right);
    if (ctx->GT()) return static_cast<double>(left > right);
    if (ctx->LTE()) return static_cast<double>(left <= right);
    if (ctx->GTE()) return static_cast<double>(left >= right);
    return 0.0;
}

std::any MyVisitor::visitNumberExpr(mygrammar2Parser::NumberExprContext* ctx) 
{
    return std::stod(ctx->NUMBER()->getText());
}

std::any MyVisitor::visitIdExpr(mygrammar2Parser::IdExprContext* ctx) 
{
    std::string id = ctx->ID()->getText();
    if (memory.count(id)) {
        return memory[id];
    }
    return 0.0;
}