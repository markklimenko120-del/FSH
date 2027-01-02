#ifndef LEXER_H
#define LEXER_H
#include <sys/types.h>
#include "utils.h"

typedef enum
{
    NON_OPERATOR = -1,
    OPERATOR_PIPE, // |
    OPERATOR_AMP, // &
    OPERATOR_SEMI, // ;
    OPERATOR_LPAREN, // (
    OPERATOR_RPAREN, // )
    OPERATOR_LESS, // <
    OPERATOR_GREAT, // >
    OPERATOR_ORIF, // ||
    OPERATOR_ANDIF, // &&
    OPERATOR_DSEMI, // ;;
    OPERATOR_DGREAT, // >>
    OPERATOR_DLESS, // <<
    OPERATOR_LESSAND, // <&
    OPERATOR_GREATAND, // >&
    OPERATOR_LESSGREAT, // <>
    OPERATOR_CLOBBER, // >|
    OPERATOR_DLESSDASH, // <<-
} operator_t;

typedef enum {
    SEG_END = -1,
    SEG_LITERAL,
    SEG_TILDE,
    SEG_PARAM,
    SEG_SINGLE_QUOTES,
    SEG_DOUBLE_QUOTES,
    SEG_ESCAPED,
    SEG_CMDSUB,
    SEG_CMDSUB_BACKTICK,
    SEG_ARITH,
} seg_t;

typedef struct
{
    seg_t type;
    string text;
    size_t len;
} word_seg;

typedef union {
    word_seg *Word; 
    int32_t IO_Redir;
    operator_t Operator;
} token_data;

typedef enum {
    W, /* Word */
    IO, /* IO_Redir */
    NL, /* NewLine */
    EF, /* End of File */
    O, /* Operator */
} token_t;

typedef struct {
    token_t type;
    token_data is;
    size_t line, col;
} token;
#endif /* LEXER_H */