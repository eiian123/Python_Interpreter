#include "Evalvisitor.h"
#include "include/int2048.h"
#include "Python3Lexer.h"

#include <cstddef>
#include <unordered_map>
#include <vector>


EvalVisitor::judge *EvalVisitor::find_variable(const std::string &name)//这里因为后续的doaugassign需要修改，所以不能只返回数值
{
    if(!tot_frame.empty())
    {
        auto it = tot_frame.back().find(name);
        if(it != tot_frame.back().end())
        {
            return &it->second;
        }
    }
    auto it = global_vari.find(name);
    if(it != global_vari.end())
    {
        return &it->second;
    }
    return nullptr;
}
void EvalVisitor::define_or_assign(const std::string &name, judge value)
{
    if(!tot_frame.empty())
    {
        auto it = tot_frame.back().find(name);
        if(it != tot_frame.back().end())
        {
            it->second = value;
            return;
        }
    }
    auto p = global_vari.find(name);
    if(p != global_vari.end())
    {
        p->second = value;
        return;
    }
    if(!tot_frame.empty())//需要先写入当前状态架构，再考虑写入全局变量
    {
        tot_frame.back()[name] = value;
        //global_vari[name] = value;——这个不对，因为局部变量覆盖全局变量
    }
    else global_vari[name] = value;
}

void EvalVisitor::assign_to(Python3Parser::TestlistContext *t, const judge &val)
{
    define_or_assign(t->test(0)->getText(), val);
}


EvalVisitor::judge EvalVisitor::eval_rhs(Python3Parser::TestlistContext *t)
{
    return take(visit(t->test(0)));
}


std::any EvalVisitor::visitFile_input(Python3Parser::File_inputContext *ctx)
{
    for(auto it = ctx->stmt().begin(); it != ctx->stmt().end(); it++)
    {
        visit(*it);
    }
    return std::any();
}



std::any EvalVisitor::visitExpr_stmt(Python3Parser::Expr_stmtContext *ctx)
{
    auto lists = ctx->testlist();
    if(lists.size() == 1)//表达式
    {
        visit(lists[0]);
        return std::any();
    }
    judge rhs = eval_rhs(lists[1]);
    assign_to(lists[0],rhs);
    return std::any();
}

std::any EvalVisitor::visitStmt(Python3Parser::StmtContext *ctx)
{
    if(ctx->simple_stmt())
    {
        return visit(ctx->simple_stmt());
    }
    return visit(ctx->compound_stmt());
}
		
std::any EvalVisitor::visitAtom(Python3Parser::AtomContext *ctx)
{

}
		
std::any EvalVisitor::visitAtom_expr(Python3Parser::Atom_exprContext *ctx) 
{

}