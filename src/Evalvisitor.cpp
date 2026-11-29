#include "Evalvisitor.h"
#include "include/int2048.h"
#include "Python3Lexer.h"
#include <complex>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>
#include <any>
#include <algorithm>
#include <utility>
const double epsilon = 1e-14;

//专门处理int2048：判断0/转字符串/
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
    size_t n = A.digits.size();
    double d = 0;
    for(size_t i = n - 1; i >= 0; i--)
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
    size_t n = A.digits.size();
    long long d = 0;
    for(size_t i = n - 1; i >= 0; i--)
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
}

bool EvalVisitor::is_true(const judge &A)
{
    if(A.curkind == kind::None) return 0;
    if(A.curkind == kind::Bool) return A.boolval;
    if(A.curkind == kind::Float)
    {
        if(fabs(A.realval - 0.0) < epsilon) return 0;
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

void EvalVisitor::float_division_mod(double a,double b,double &q,double &r)
{
    q = floor(a/b);
    r = a - q * b;
}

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
            sjtu::int2048 n = trans_bool_to_int2048(b);
            std::string tmp;
            for(sjtu::int2048 i = 0; i < n; i += 1)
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
            sjtu::int2048 n = trans_bool_to_int2048(a);
            std::string tmp;
            for(sjtu::int2048 i = 0; i < n; i += 1)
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
        tmp1 = a;
    }
    if(b.curkind != kind::Float)
    {
        tmp2 = trans_int_to_double(trans_bool_to_int2048(b));
    }
    else
    {
        tmp2 = b;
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

// int EvalVisitor::compare(const judge &a, const judge &b)
// {
//     if(a.is_number_boolintfloat() && b.is_number_boolintfloat())
//     {

//     }
// }

