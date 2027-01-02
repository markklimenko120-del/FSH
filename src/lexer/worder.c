#include <sys/types.h>
#include <string.h>
#include <stdio.h>
#include "utils.h"
#include "lexer.h"
#include "operator.h"
    
typedef enum {
    NORMAL_STATE,
    SINGLE_QUOTES_STATE,
    DOUBLE_QUOTES_STATE,
    CMD_SUB_STATE,
    ESCAPE_STATE,
} state_t;

word_seg * createWord(void);
void pushWordSeg(c_string start, c_string end, seg_t type, word_seg *dest);
string handleNS(c_string s, seg_t type, operator_t *op);
string handleSQS(c_string s, int *flag);
void pushWordSeg(c_string start_seg, c_string end_seg, seg_t type, word_seg *seg_p);
seg_t checkDollarSeg(c_string , state_t *State);
seg_t checkSegTypeNS(c_string s, state_t *State);

string handleWord(c_string s, token *tkn, operator_t *op)
{
    int flag = 0;
    state_t State = NORMAL_STATE;
    seg_t segType;
    c_string tmp = s;
    word_seg *Word = createWord();
    size_t seg_n = 0;
    
    while (*tmp && !sh_isspace(*tmp)) {
        s = tmp;
        segType = checkSegTypeNS(s, &State);
        switch (State) {
            case NORMAL_STATE:
                tmp = handleNS(tmp, segType, op);
                break;
            case SINGLE_QUOTES_STATE:
                tmp = handleSQS(tmp, &flag);
                break;
            case DOUBLE_QUOTES_STATE: break;
            case CMD_SUB_STATE: break;
            case ESCAPE_STATE: break;
        }
        pushWordSeg(s, tmp, segType, &(Word[seg_n]));
        seg_n += 1;
    }
    
    token_data tkn_data;
    tkn_data.Word = Word;
    tkn->is = tkn_data;
    return (string)tmp; 
}

word_seg * createWord(void)
{
    word_seg *Word = sh_malloc(sizeof(word_seg) * 10); //TODO: OPTIMISATION
    return Word;
}

void pushWordSeg(c_string start, c_string end, seg_t type, word_seg *dest)
{
    dest->type = type;
    dest->text = (string)start;
    dest->len = (end - start);
}

string handleNS(c_string s, seg_t type, operator_t *op)
{
    state_t Bash;
    for (;*s && !sh_isspace(*s); s++) {
        if ((*op = checkOperator(s)) != NON_OPERATOR) return (string)s;
        if (checkSegTypeNS(s, &Bash) != type) return (string)s;
    }
    return (string)s;
}

string handleSQS(c_string s, int *flag)
{
    s++;
    for (;*s && *s != '\''; s++) {}
    if (*s != '\'') *flag = 1;
    s++;
    return (string)s;
}

seg_t checkSegTypeNS(c_string s, state_t *State)
{
    switch (*s) {
        case '\'':
            *State = SINGLE_QUOTES_STATE;
            return SEG_SINGLE_QUOTES;
        case '"':
            *State = DOUBLE_QUOTES_STATE;
            return SEG_DOUBLE_QUOTES;
        case '`':
            *State = CMD_SUB_STATE;
            return SEG_CMDSUB_BACKTICK;
        case '~':
            return SEG_TILDE;
        case '\\':
            *State = ESCAPE_STATE;
            return SEG_ESCAPED;
        case '$':
            return checkDollarSeg(s, State);
        default: return SEG_LITERAL;         
    }
}

seg_t checkDollarSeg(c_string s, state_t *State)
{
    if (*(s + 1) == '\0') return SEG_PARAM;
    switch (*(s + 1))
    {
        case '(':
            *State = CMD_SUB_STATE;
            if (*(s + 2) && *(s + 2) == '(') return SEG_ARITH;
            else return SEG_CMDSUB;
        case '{':
            *State = CMD_SUB_STATE;
            return SEG_PARAM;
        default: return SEG_PARAM;
    }
}