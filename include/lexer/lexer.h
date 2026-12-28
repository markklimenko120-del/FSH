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
} operator_type;

typedef enum {
SEG_LITERAL,
SEG_SINGLE_QUOTES,
SEG_DOUBLE_QUOTES,
SEG_ESCAPED,
SEG_PARAM,
SEG_CMDSUB,
SEG_CMDSUB_BACKTICK,
SEG_ARITH,
SEG_TILDE,
} seg_type;

typedef struct
{
seg_type seg_type;
string text;
size_t len;
} word_seg;

typedef union {
//word_seg **Word; TODO(markklimenko120-del) Implement word
string Word;
int32_t IO_Redir;
operator_type Operator;
} token_data;

typedef enum {
W, /* Word */
IO, /* IO_Redir */
NL, /* NewLine */
EF, /* End of File */
O, /* Operator */
} token_type;

typedef struct {
token_type type;
token_data is;
size_t line, col;
} token;
#endif /* LEXER_H */