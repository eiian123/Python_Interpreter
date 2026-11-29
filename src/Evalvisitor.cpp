#include "Evalvisitor.h"
#include <complex>
#include <iostream>
#include <string>
#include <any>

std::any EvalVisitor::visitAtom(Python3Parser::AtomContext *ctx)
{
    if(ctx->STRING().size() > 0)
    {
        std::string cur;
        for(int i = 0; i < ctx->STRING().size(); i++)
        {
            std::string s = ctx->STRING(i)->getText();
            if(s.size() >=  2 && (s[0] == '\'' || s[0] =='"'))
            {
                cur += s.substr(1, s.size() - 2);
            }
        }
        return cur;
    }
    if(ctx->NUMBER() != nullptr)
    {
        std::string num = ctx->NUMBER()->getText();
        if(num.back() == 'j' || num.back() == 'J')
        {
            num.pop_back();
            double val = std::stod(num);//转化double
            return std::complex<double>(0,val);
        }
        else if(num.size() > 2 && (num.substr(0,2) == "0x" || num.substr(0,2) == "0X"))
        {
            return std::stoll(num.substr(2),nullptr,16);//转化为long long
        }
        else if(num.size() > 2 && (num.substr(0,2) == "0o" || num.substr(0,2) == "0O"))
        {
            return std::stoll(num.substr(2),nullptr, 8);
        }
        else if(num.size() > 2 && (num.substr(0,2) == "0b" || num.substr(0,2) == "0B"))
        {
            return std::stoll(num.substr(2),nullptr,2);
        }
        else if(num.find('.') != std::string::npos || num.find('e') != std::string::npos || num.find('E') != std::string::npos)
        {
            return std::stod(num);
        }
        else
        {
            return std::stoll(num,nullptr,10);
        }
    }
    return std::any();
}
std::any EvalVisitor::visitAtom_expr(Python3Parser::Atom_exprContext *ctx)
{
    if(ctx->trailer() == nullptr)
    {
        return visit(ctx->atom());
    }
    if(ctx->atom()->NAME() == nullptr)
    {
        return std::any();
    }
    std::string curname = ctx->atom()->NAME()->getText();
    if(curname == "print")
    {
        auto arglist = ctx->trailer()->arglist();
        if(arglist != nullptr)
        {
            for(int i = 0; i < arglist->argument().size(); i++)
            {
                if(i > 0)
                {
                    std::cout << " ";
                }
                std::any cur = visit(arglist->argument(i)->test(0));
                //std::string *p = std::any_cast<std::string>(&cur);
                if(auto p = std::any_cast<std::string>(&cur))
                {
                    std::cout << *p;
                }
                else if(auto p = std::any_cast<long long>(&cur))
                {
                    std::cout << *p;
                }
                else if(auto p = std::any_cast<double>(&cur))
                {
                    std::cout << *p;
                }
                else if(auto p = std::any_cast<std::complex<double> >(&cur))
                {
                    std::cout << *p;
                }
            }
        }
        std::cout << '\n';
    }
    return std::any();
}