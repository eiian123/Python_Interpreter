#include "Evalvisitor.h"
#include "include/int2048.h"
#include "Python3Lexer.h"

#include <iostream>
#include <any>

EvalVisitor::judge EvalVisitor::take(std::any result)
{
    if(!result.has_value())
    {
        return judge::none();
    }
    return std::any_cast<judge>(result);
}