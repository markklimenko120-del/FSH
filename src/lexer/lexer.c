#include <stdio.h>
#include <sys/types.h>
#include "utils.h"
#include "lexer.h"
#include "operator.h"

token * createToken(token_t type, token_data data, size_t line, size_t col);
string skipSpaces(c_string s);

token ** getTokens(c_string buf);

token * createToken(token_t type, token_data data, size_t line, size_t col)
{
    token *tkn = sh_malloc(sizeof(token));
    tkn->type = type;
    tkn->is = data;
    tkn->line = line;
    tkn->col = col;
    return tkn;
}

string skipSpaces(c_string s)
{
    for (; *s && sh_isspace(*s); s++) {}
    return (string)s;
}
