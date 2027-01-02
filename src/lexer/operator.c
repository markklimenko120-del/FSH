#include <stdio.h>
#include "utils.h"
#include "lexer.h"

operator_t checkLessOp(c_string less_op, const unsigned char next_c);
operator_t checkGreatOp(const unsigned char next_c);

operator_t checkOperator(c_string s)
{
    char next_c = *(s + 1);
    switch (*s)
    {
        case '|':
            if (next_c && next_c == '|') return OPERATOR_ORIF;
            else return OPERATOR_PIPE;
        case '&':
            if (next_c && next_c == '&') return OPERATOR_ANDIF;
            else return OPERATOR_AMP;
        case ';':
            if (next_c && next_c == ';') return OPERATOR_DSEMI;
            else return OPERATOR_SEMI;
        case '<':
            return checkLessOp(s, next_c);
        case '>':
            return checkGreatOp(next_c);
        case '(':
            return OPERATOR_LPAREN;
        case ')':
            return OPERATOR_RPAREN;

        default: return NON_OPERATOR;
    }
}

operator_t checkLessOp(c_string less_op, const unsigned char next_c)
{
    if (next_c)
    {
        if (next_c == '&') return OPERATOR_LESSAND;
        else if (next_c == '>') return OPERATOR_LESSGREAT;
        else if (next_c == '<')
    {
        if (*(less_op + 2) && *(less_op + 2) == '-') return OPERATOR_DLESSDASH;
        else return OPERATOR_DLESS;
    }
        else return OPERATOR_LESS;
    }
    else return OPERATOR_LESS;
    }

operator_t checkGreatOp(const unsigned char next_c)
{
    if (next_c)
    {
        if (next_c == '>') return OPERATOR_DGREAT;
        else if (next_c == '&') return OPERATOR_GREATAND;
        else if (next_c == '|') return OPERATOR_CLOBBER;
        else return OPERATOR_GREAT;
    }
    else return OPERATOR_GREAT;
}

string skipOperator(c_string op, operator_t type)
{
    if (type == -1) return (string)op;
    else if (type >= 0 && type <= 6) return (string)(op + 1);
    else if (type > 6 && type <= 15) return (string)(op + 2);
    else if (type == 16) return (string)(op + 3);
    return (string)op;
}