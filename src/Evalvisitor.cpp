#include "Evalvisitor.h"
#include "include/int2048.h"
#include "Python3Lexer.h"

#include <iostream>
#include <stdexcept>
#include <string>
#include <any>
#include <algorithm>
#include <utility>
#include <vector>

//专门处理int2048：判断0/转字符串/......
//以及一些其他的类型转换
bool EvalVisitor::is_zero_int(const sjtu::int2048 &A)
{
    for(int i = 0; i < A.digits.size(); i++)
    {
        if(A.digits[i] != 0) return 0;
    }
    return 1;
}

std::string EvalVisitor::trans_int_to_string(sjtu::int2048 A)
{
    A.popzero();
    int n = A.digits.size();
    if(n == 0) return "0";
    std::string s;
    s.reserve(n * 9 + 1);
    if(A.sign == 0) s = '-';
    s += std::to_string(A.digits[n - 1]);
    for(int i = n - 2; i >= 0; i--)
    {
        std::string tmp = std::to_string(A.digits[i]);
        s.append(9 - tmp.size(), '0');
        s += tmp;
    }
    return s;
}

double EvalVisitor::trans_int_to_double(sjtu::int2048 A)
{
    A.popzero();
    int n = A.digits.size();
    double d = 0;
    for(int i = n - 1; i >= 0; i--)
    {
        d = d * 1e9;
        d += static_cast<double>(A.digits[i]);
    }
    if(A.sign == 0) d = -d;
    return d;
}
long long EvalVisitor::trans_int_to_longlong(sjtu::int2048 A)
{
    A.popzero();
    int n = A.digits.size();
    long long d = 0;
    for(int i = n - 1; i >= 0; i--)
    {
        d = d * 1ll * 1000000000 + A.digits[i];
    }
    if(A.sign == 0) return -d;
    return d;
}
sjtu::int2048 EvalVisitor::trans_bool_to_int2048(const judge &A)
{
    if(A.curkind == kind::Bool)
    {
        if(A.boolval) return sjtu::int2048(1);
        return sjtu::int2048(0);
    }
    return A.intval;
}

sjtu::int2048 EvalVisitor::to_int2048(const judge &A)
{
    if(A.curkind == kind::Bool) return sjtu::int2048(A.boolval);
    if(A.curkind == kind::Int) return A.intval;
    if(A.curkind == kind::Float)
    {
        return sjtu::int2048(static_cast<long long>(A.realval));
    }
    if(A.curkind == kind::Str)
    {
        return sjtu::int2048(A.sval);
    }
    throw std::runtime_error("RUNTIME ERROR : transform tuple/none to int2048");
}

double EvalVisitor::to_double(const judge &A)
{
    if(A.curkind == kind::Bool) return A.boolval;
    if(A.curkind == kind::Float) return A.realval;
    if(A.curkind == kind::Int) return trans_int_to_double(A.intval);
    if(A.curkind == kind::Str) return std::stod(A.sval);
    throw std::runtime_error("RUNTIME ERROR : transform tuple/none to double");
}


//比较普遍的基本函数（名称 judge的转换）

std::string EvalVisitor::type_name(const judge &A)
{
    switch(A.curkind)
    {
        case kind::None : return "NoneType";
        case kind::Bool : return "bool";
        case kind::Int: return "int";
        case kind::Float: return "float";
        case kind::Str: return "str";
        case kind::Tuple: return "tuple";
    }
    return "NoneType";
}

bool EvalVisitor::is_true(const judge &A)
{
    if(A.curkind == kind::None) return 0;
    if(A.curkind == kind::Bool) return A.boolval;
    if(A.curkind == kind::Float)
    {
        if(A.realval == 0.0) return 0;
        return 1;
    }
    if(A.curkind == kind::Int)
    {
        if(is_zero_int(A.intval)) return 0;
        return 1;
    }
    if(A.curkind == kind::Str)
    {
        if(A.sval.empty()) return 0;
        return 1;
    }
    if(A.curkind == kind::Tuple)
    {
        if(A.tupleval.empty()) return 0;
        return 1;
    }
    return 0;
}

std::string EvalVisitor::displaying(const judge &A)
{
    if(A.curkind == kind::None) return "None";
    if(A.curkind == kind::Bool) return A.boolval ? "True" : "False";
    if(A.curkind == kind::Int) return trans_int_to_string(A.intval);
    if(A.curkind == kind::Float)
    {
        return std::to_string(A.realval);
    }
    if(A.curkind == kind::Str) return A.sval;
    if(A.curkind == kind::Tuple) throw std::runtime_error("RUNTIME ERROR——printing tuple");
    return "";
}

EvalVisitor::judge EvalVisitor::basic_func(const std::string &name, std::vector<judge> &val)
{
    if(name == "print")
    {
        for(int i = 0; i < val.size(); i++)
        {
            if(i != 0) std::cout << ' ';
            std::cout << displaying(val[i]);
        }
        std::cout << '\n';
        return judge::none();
    }
    if(name == "int")   return judge::create_int(to_int2048(val[0]));
    if(name == "float") return judge::creat_float(to_double(val[0]));
    if(name == "str")   return judge::creat_str(displaying(val[0]));
    if(name == "bool")  return judge::create_bool(is_true(val[0]));
    throw std::runtime_error("NO ref");
}

EvalVisitor::judge EvalVisitor::basic_name(const std::string &name, Python3Parser::TrailerContext *trailer)
{
    std::vector<judge> args;
    auto *arglist = trailer->arglist();
    if(arglist)
    {
        for(auto *arg : arglist->argument())
        {
            args.push_back(take(visit(arg->test(0))));
        }
    }
    return basic_func(name, args);
}

//运算相关

//1.对judge进行正负号翻转处理
EvalVisitor::judge EvalVisitor::makeminus(const judge &A)
{
    if(A.curkind == kind::Bool)
    {
        if(A.boolval) return judge::create_int(-1);
        return judge::create_int(0);
    }
    if(A.curkind == kind::Int)
    {
        return judge::create_int(-A.intval);
    }
    if(A.curkind == kind::Float)
    {
        return judge::creat_float(-A.realval);
    }
    throw std::runtime_error("RE");
}

EvalVisitor::judge EvalVisitor::makeplus(const judge &A)
{
    if(A.curkind == kind::Bool)
    {
        if(A.boolval) return judge::create_int(1);
        return judge::create_int(0);
    }
    if(A.curkind == kind::Int)
    {
        return A;
    }
    if(A.curkind == kind::Float)
    {
        return A;
    }
    throw std::runtime_error("RE");
}

//2.实数的// %
void EvalVisitor::float_division_mod(double a,double b,double &q,double &r)
{
    q = floor(a/b);
    r = a - q * b;
}

//3.真正的运算
EvalVisitor::judge EvalVisitor::binary_op(const std::string &op, judge a, judge b)
{
    if(op == "+" && a.curkind == kind::Str && b.curkind == kind::Str)
    {
        return judge::creat_str(a.sval + b.sval);
    }
    //if(b.curkind == kind::Str) swap(a,b);——此处不能交换，因为op有顺序
    if(op == "*" && a.curkind == kind::Str)
    {
        if(b.curkind == kind::Bool || b.curkind == kind::Int)
        {
            long long n = trans_int_to_longlong(trans_bool_to_int2048(b));
            std::string tmp;
            for(long long i = 0; i < n; i += 1)
            {
                tmp += a.sval;
            }
            return judge::creat_str(tmp);
        }
        else 
        {
            throw std::runtime_error("RE");
        }
    }
    if(op == "*" && b.curkind == kind::Str)
    {
        if(a.curkind == kind::Bool || a.curkind == kind::Int)
        {
            long long n = trans_int_to_longlong(trans_bool_to_int2048(a));
            std::string tmp;
            for(long long i = 0; i < n; i += 1)
            {
                tmp += b.sval;
            }
            return judge::creat_str(tmp);
        }
        else 
        {
            throw std::runtime_error("RE");
        }
    }
    //因为字符串只可以+或者数乘
    if(!a.is_number_boolintfloat() || !b.is_number_boolintfloat())
    {
        throw std::runtime_error("RE");
    }
    if(a.curkind != kind::Float && b.curkind != kind::Float)
    {
        sjtu::int2048 tmp1 = trans_bool_to_int2048(a);
        sjtu::int2048 tmp2 = trans_bool_to_int2048(b);
        if(op == "+") return judge::create_int(tmp1 + tmp2);
        if(op == "-") return judge::create_int(tmp1 - tmp2);
        if(op == "*") return judge::create_int(tmp1 * tmp2);
        if(op == "//") return judge::create_int(tmp1 / tmp2);
        if(op == "%") return judge::create_int(tmp1 % tmp2);
        if(op == "/")
        {
            double da = trans_int_to_double(tmp1);
            double db = trans_int_to_double(tmp2);
            return judge::creat_float(da / db);
        }
    }
    double tmp1,tmp2;
    if(a.curkind != kind::Float)
    {
        tmp1 = trans_int_to_double(trans_bool_to_int2048(a));
    }
    else
    {
        tmp1 = a.realval;
    }
    if(b.curkind != kind::Float)
    {
        tmp2 = trans_int_to_double(trans_bool_to_int2048(b));
    }
    else
    {
        tmp2 = b.realval;
    }
    if(op == "+") return judge::creat_float(tmp1 + tmp2);
    if(op == "-") return judge::creat_float(tmp1 - tmp2);
    if(op == "*") return judge::creat_float(tmp1 * tmp2);
    if(op == "/") return judge::creat_float(tmp1 / tmp2);
    double q = 0,r = 0;
    float_division_mod(tmp1, tmp2, q, r);
    if(op == "//") return judge::creat_float(q);
    if(op == "%") return judge::creat_float(r);
    throw std::runtime_error("RE");
}

//4.比较大小
int EvalVisitor::compare(const judge &a, const judge &b)
{
    if(a.is_number_boolintfloat() && b.is_number_boolintfloat())
    {
        if(a.curkind == kind::Float || b.curkind == kind::Float)
        {
            double tmp1 = to_double(a);
            double tmp2 = to_double(b);
            if(tmp1 < tmp2) return -1;
            if(tmp1 > tmp2) return 1;
            return 0;
        }
        sjtu::int2048 tmp1 = to_int2048(a), tmp2 = to_int2048(b);
        if(tmp1 < tmp2) return -1;
        if(tmp1 > tmp2) return 1;
        return 0;
    }
    if(a.curkind == kind::Str && b.curkind == kind::Str)
    {
        if(a.sval < b.sval) return -1;
        if(a.sval > b.sval) return 1;
        return 0;
    }
    if(a.curkind == kind::None && b.curkind == kind::None)
    {
        return 0;
    }
    throw std::runtime_error("RE");
}

bool EvalVisitor::is_equal(const judge &a, const judge &b)
{
    if(a.is_number_boolintfloat() && b.is_number_boolintfloat())
    {
        return compare(a, b) == 0;
    }
    if(a.curkind == kind::Str && b.curkind == kind::Str)
    {
        return a.sval == b.sval;
    }
    if(a.curkind == kind::None && b.curkind == kind::None)
    {
        return 1;
    }
    return 0;
}
