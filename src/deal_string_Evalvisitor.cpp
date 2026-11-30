#include "Evalvisitor.h"
#include "include/int2048.h"
#include "Python3Lexer.h"

std::string EvalVisitor::adapt_to_string(const std::string &s)//“ '
{
    return deal_transform(s.substr(1,s.size() - 2));
}

std::string EvalVisitor::deal_transform(const std::string &s)
{
    std::string tmp;
    for(int i = 0; i < s.size(); i++)
    {
        if(s[i] != '\\')
        {
            tmp += s[i];
            continue;
        }
        i++;
        switch(s[i])
        {
            case 'n': tmp += '\n';break;
            case 't': tmp += '\t';break;
            case 'r': tmp += '\r';break;
            case 'a': tmp += '\a';break;
            case 'b': tmp += '\b';break;
            case 'f': tmp += '\f';break;
            case 'v': tmp += '\v';break;
            case '\\': tmp += '\\';break;
            case '\'': tmp += '\'';break;
            case '"': tmp += '"';break;
            case '0': tmp += '\0';break;
        }
    }
    return tmp;
}