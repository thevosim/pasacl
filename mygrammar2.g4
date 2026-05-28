grammar mygrammar2;

WS: [ \t\r\n]+ -> skip;

IF: 'if';
ELSE: 'else';
WHILE: 'while';
BEGIN: 'begin';
END: 'end';
WRITE: 'write';

ASSIGN: ':=';
PLUS: '+';
MINUS: '-';
MUL: '*';
DIV: '/';
EQ: '=';
NEQ: '<>';
LT: '<';
GT: '>';
LTE: '<=';
GTE: '>=';

LPAREN: '(';
RPAREN: ')';
SEMI: ';';

ID: [a-zA-Z_][a-zA-Z0-9_]*;
NUMBER: [0-9]+('.'[0-9]+)?;

prog: stmt* EOF;

stmt: assignStmt
    | ifStmt
    | whileStmt
    | writeStmt
    | blockStmt
    ;

blockStmt: BEGIN stmt* END;

assignStmt: ID ASSIGN expr SEMI;

ifStmt: IF LPAREN expr RPAREN stmt (ELSE stmt)?;

whileStmt: WHILE LPAREN expr RPAREN stmt;

writeStmt: WRITE LPAREN expr RPAREN SEMI;

expr: LPAREN expr RPAREN                          # ParenExpr
    | expr (MUL | DIV) expr                       # MulDivExpr
    | expr (PLUS | MINUS) expr                    # AddSubExpr
    | expr (EQ | NEQ | LT | GT | LTE | GTE) expr  # CompExpr
    | NUMBER                                      # NumberExpr
    | ID                                          # IdExpr
    ;