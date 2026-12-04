#include "Evalvisitor.h"
#include "include/int2048.h"
#include "Python3Lexer.h"

#include <cstddef>
#include <stdexcept>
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


EvalVisitor::judge EvalVisitor::eval_rhs(Python3Parser::TestlistContext *t)
{
    auto tests = t->test();
    if(tests.size() == 1)
    {
        return std::any_cast<judge>(visit(t->test(0)));
    }
    std::vector<judge> res_test;
    for(auto it = tests.begin(); it != tests.end(); it++)
    {
        res_test.push_back(std::any_cast<judge>(visit(*it)));
    }
    return judge::create_tuple(res_test);
}




//下面开始是规定的处理函数——————————————

std::any EvalVisitor::visitFile_input(Python3Parser::File_inputContext *ctx)
{
    for(int i = 0; i < ctx->stmt().size(); i++)
    {
        visit(ctx->stmt(i));
    }
    return std::any();
}


std::any EvalVisitor::visitExpr_stmt(Python3Parser::Expr_stmtContext *ctx)
{
    auto lists = ctx->testlist();
    if(ctx->augassign())
    {
        auto lhs = lists[0]->test();
        auto rhs = lists[1]->test();
        std::vector<judge> result;
        std::string op = ctx->augassign()->getText();
        op = op.substr(0,op.size() - 1);
        for(int i = 0; i < lhs.size(); i++)
        {
            judge lhs_val = std::any_cast<judge>(visit(lhs[i]));
            judge rhs_val = std::any_cast<judge>(visit(rhs[i]));
            result.push_back(binary_op(op, lhs_val, rhs_val));
        }
        for(int i = 0; i < lhs.size(); i++)
        {
            define_or_assign(lhs[i]->getText(), result[i]);
        }
        return std::any();
    }
    if(lists.size() == 1)//表达式
    {
        visit(lists[0]);
        return std::any();
    }
    judge rhs = eval_rhs(lists.back());
    for(int i = lists.size() - 2; i >= 0 ; i--)
    {
        auto tests = lists[i]->test();
        if(tests.size() == 1)
        {
            define_or_assign(lists[i]->getText(), rhs);
        }
        else
        {
            for(int j = 0; j < tests.size(); j++)
            {
                define_or_assign(tests[j]->getText(), rhs.tupleval[j]);
            }
        }
    }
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
    if(ctx->NAME())
    {
        judge *cur = find_variable(ctx->NAME()->getText());
        if(cur == nullptr)
        {
            throw std::runtime_error("RE");
        }
        return *cur;
    }
    if(ctx->NUMBER())
    {
        std::string s = ctx->NUMBER()->getText();
        if(s.find('.') != std::string::npos)
        {
            return judge::creat_float(std::stod(s));
        }
        return judge::create_int(sjtu::int2048(s));
    }
    if(ctx->TRUE()) return judge::create_bool(1);
    if(ctx->FALSE()) return judge::create_bool(0);
    if(ctx->NONE()) return judge::none();
    if(ctx->test()) return visit(ctx->test());
    if(!ctx->STRING().empty())
    {
        std::string tmp;
        for(int i = 0; i < ctx->STRING().size(); i++)
        {
            tmp += adapt_to_string(ctx->STRING(i)->getText());//这里小心调用函数的错误********
        }
        return judge::creat_str(tmp);
    }
    if(ctx->format_string())
    {
        return visit(ctx->format_string());
    }
}
		
std::any EvalVisitor::visitAtom_expr(Python3Parser::Atom_exprContext *ctx) 
{
    if(ctx->trailer() == nullptr) return visit(ctx->atom());
    std::string name = ctx->atom()->NAME()->getText();

    if(!f.count(name))//find返回的是指针！
    {
        return basic_name(ctx->atom()->NAME()->getText(), ctx->trailer());
    }
    
    func &curf = f[name];
    std::unordered_map<std::string, judge> frame;//存储当前变量-值
    //处理参数
    //auto args = ctx->trailer()->arglist()->argument();——————————不对，因为如果没有参数，argument不存在，arglist是nullptr**********
    auto arg_is = ctx->trailer()->arglist();
    std::vector<Python3Parser::ArgumentContext *> args;
    args.clear();
    if(arg_is)
    {
         args = arg_is->argument();
    }
    bool is_defau = 0;
    for(int i = 0; i < args.size(); i++)
    {
        auto tests = args[i]->test();
        if(tests.size() == 2)
        {
            is_defau = 1;
            frame[tests[0]->getText()] = std::any_cast<judge>(visit(tests[1]));
        }
        else 
        {
            if(is_defau)
            {
                //std::cout << "COMEHERE  " << args.size() << std::endl;
                throw std::runtime_error("RE");//要保证先传入不default的值
            }
            frame[curf.para[i]] = std::any_cast<judge>(visit(tests[0]));
        }
    }
    for(int i = 0; i < curf.para.size() - curf.defaults.size(); i++)
    {
        //std::cout << "HEREEXIST"<<std::endl;
        if(!frame.count(curf.para[i]))
        {
            throw std::runtime_error("RE");
        }
    }
    for(int i = curf.para.size() - curf.defaults.size(); i < curf.para.size(); i++)
    {
        if(frame.count(curf.para[i])) continue;
        frame[curf.para[i]] = curf.defaults[i + curf.defaults.size() - curf.para.size()];
    }
    //记录当前帧，这样运行的时候利用的是函数内部的变量
    tot_frame.push_back(std::move(frame));
    //运行
    visit(curf.suite);
    if(judge_situation == 3)
    {
        judge_situation = 0;
        if(!ret.is_none())
        {
            tot_frame.pop_back();
            return ret;
        }
    }
    tot_frame.pop_back();
    return judge::none();
}


std::any EvalVisitor::visitFactor(Python3Parser::FactorContext *ctx)//+/-
{
    if(ctx->atom_expr())
    {
        return visit(ctx->atom_expr());
    }
    if(ctx->MINUS())
    {
        return makeminus(std::any_cast<judge>(visit(ctx->factor())));//这里必须visit的是factor()，不是atom_expr()，因为可能正负号有好几层（当然如果有factor也没有atom_expr）
    }
    else 
    {
        return makeplus(std::any_cast<judge>(visit(ctx->factor())));
    }
}

std::any EvalVisitor::visitTerm(Python3Parser::TermContext *ctx)//乘除法
{
    auto factors = ctx->factor();
    judge tmp = std::any_cast<judge>(visit(factors[0]));
    for(int i = 1; i < factors.size(); i++)
    {
        tmp = binary_op(ctx->muldivmod_op(i - 1)->getText(), tmp, std::any_cast<judge>(visit(factors[i])));
    }
    return tmp;
}

std::any EvalVisitor::visitArith_expr(Python3Parser::Arith_exprContext *ctx)//加减法
{
    auto terms = ctx->term();
    judge tmp = std::any_cast<judge>(visit(terms[0]));
    for(int i = 1; i < terms.size(); i++)
    {
        tmp = binary_op(ctx->addorsub_op(i - 1)->getText(), tmp, std::any_cast<judge>(visit(terms[i])));
    }
    return tmp;
}


std::any EvalVisitor::visitComparison(Python3Parser::ComparisonContext *ctx)
{
    judge lhs = std::any_cast<judge>(visit(ctx->arith_expr(0)));
    if(ctx->comp_op().size() == 0) return lhs;
    int ans = 0;
    for(int i = 0; i < ctx->comp_op().size(); i++)
    {
        judge rhs = std::any_cast<judge>(visit(ctx->arith_expr(i + 1)));
        std::string op = ctx->comp_op(i)->getText();
        if(op == "==" || op == "!=")
        {
            ans = is_equal(lhs, rhs);
            if(op == "!=") ans = ans^1;
        }
        else
        {
            ans = compare(lhs, rhs);
            if(op == "<") ans = (ans == -1);
            if(op == ">") ans = (ans == 1);
            if(op == "<=") ans = (ans <= 0);
            if(op == ">=") ans = (ans >= 0);
        }
        if(ans == 0) return judge::create_bool(0);//非常不幸😟因为是用的judge&函数返回必须是any，所以之后再转换必须保证any里面是judge类型，所以不能放int/bool*******
        lhs = rhs;
    }
    return judge::create_bool(1);
}

std::any EvalVisitor::visitNot_test(Python3Parser::Not_testContext *ctx)
{
    if(ctx->NOT())
    {
        judge cur = std::any_cast<judge>(visit(ctx->not_test()));
        if(is_true(cur)) return judge::create_bool(0);
        return judge::create_bool(1);
    }
    return visit(ctx->comparison());
}

std::any EvalVisitor::visitAnd_test(Python3Parser::And_testContext *ctx)
{
    int sz = ctx->not_test().size();
    auto tst = ctx->not_test();
    if(sz == 1) return visit(tst[0]);
    for(int i = 0; i < sz; i++)
    {
        if(!is_true(std::any_cast<judge>(visit(tst[i]))))
        {
            return judge::create_bool(0);
        }
    }
    return judge::create_bool(1);
}

std::any EvalVisitor::visitOr_test(Python3Parser::Or_testContext *ctx)
{
    auto tst = ctx->and_test();
    int sz = tst.size();
    if(sz == 1) return visit(tst[0]);
    for(int i = 0;i < sz; i++)
    {
        if(is_true(std::any_cast<judge>(visit(tst[i]))))
        {
            return judge::create_bool(1);
        }
    }
    return judge::create_bool(0);
}

std::any EvalVisitor::visitSuite(Python3Parser::SuiteContext *ctx)
{
    if(ctx->simple_stmt())
    {
        return visit(ctx->simple_stmt());
    }
    for(int i = 0; i < ctx->stmt().size(); i++)
    {
        visit(ctx->stmt(i));
        // if(judge_situation == 1)——不对！因为suite只负责执行语句，到了while/...才真正执行***********************************
        // {
        //     //judge_situation = 0;
        //     break;
        // }
        // if(judge_situation == 2)
        // {
        //     //judge_situation = 0;
        //     continue;
        // }
        if(judge_situation)
        {
            return std::any();
        }
    }
    return std::any();
}

std::any EvalVisitor::visitIf_stmt(Python3Parser::If_stmtContext *ctx)
{
    int dep = ctx->test().size();
    for(int i = 0; i < dep; i++)
    {
        judge tmp = std::any_cast<judge>(visit(ctx->test(i)));
        if(is_true(std::any_cast<judge>(tmp)))
        {
            visit(ctx->suite(i));
            return std::any();
        }
    }
    if(ctx->ELSE()) visit(ctx->suite(dep));
    return std::any();
}



std::any EvalVisitor::visitWhile_stmt(Python3Parser::While_stmtContext *ctx)
{
    while(is_true(std::any_cast<judge>(visit(ctx->test()))))
    {
        visit(ctx->suite());
        if(judge_situation == 1)
        {
            judge_situation = 0;
            break;
        }
        if(judge_situation == 2)
        {
            judge_situation = 0;
            continue;
        }
        if(judge_situation == 3)
        {
            return std::any();
        }
    }
    return std::any();
}


std::any EvalVisitor::visitBreak_stmt(Python3Parser::Break_stmtContext *ctx)
{
    judge_situation = 1;
    return std::any();
}

std::any EvalVisitor::visitContinue_stmt(Python3Parser::Continue_stmtContext *ctx)
{
    judge_situation = 2;
    return std::any();
}

std::any EvalVisitor::visitReturn_stmt(Python3Parser::Return_stmtContext *ctx)
{
    if(ctx->testlist() ==  nullptr)
    {
        judge_situation = 3;
        ret = judge::none();
        return std::any();
    }
    ret = std::any_cast<judge>(visit(ctx->testlist()));
    judge_situation = 3;
    return std::any();
}


std::any EvalVisitor::visitFuncdef(Python3Parser::FuncdefContext *ctx)
{
    func curf;
    curf.suite = ctx->suite();
    auto args = ctx->parameters()->typedargslist();
    if(args != nullptr)
    {
        auto names = args->tfpdef();
        auto have_defau = args->test();
        int sz = have_defau.size();
        for(int i = 0; i < names.size(); i++)
        {
            curf.para.push_back(names[i]->getText());
            if(i + sz >=names.size())
            {
                curf.defaults.push_back(std::any_cast<judge>(visit(have_defau[i + sz - names.size()])));
            }
        }
    }
    f[ctx->NAME()->getText()] = curf;
    return std::any();
}

std::any EvalVisitor::visitTestlist(Python3Parser::TestlistContext *ctx)
{
    if(ctx->test().size() == 1)
    {
        return visit(ctx->test(0));
    }
    std::vector<judge> result;
    for(int i = 0; i < ctx->test().size(); i++)
    {
        result.push_back(std::any_cast<judge>(visit(ctx->test(i))));
    }
    return judge::create_tuple(result);
}

std::any EvalVisitor::visitFormat_string(Python3Parser::Format_stringContext *ctx)
{
    std::string res;
    for(int i = 0; i < ctx->children.size(); i++)
    {
        auto *it = dynamic_cast<antlr4::tree::TerminalNode *>(ctx->children[i]);
        if(it)
        {
            if(it->getSymbol()->getType() == Python3Lexer::FORMAT_STRING_LITERAL)
            {
                std::string s = deal_transform(it->getText());
                for(int i = 0; i < s.size(); i++)
                {
                    res += s[i];
                    if(s[i] == '{' || s[i] == '}')
                    {
                        if(i < s.size() - 1 && s[i+1] == s[i])
                        {
                            i++;
                        }
                    }
                }
            }
        }
        else //说明是testlist
        {
            res += displaying(std::any_cast<judge>(visit(ctx->children[i])));
        }
    }
    return judge::creat_str(res);
}