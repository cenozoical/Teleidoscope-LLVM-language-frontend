grammar teleidoscope_rules;
@parser::header {
    #include <vector>

}


//lexical rules
PLUS: '+';
MINUS: '-';
NUMBER: [0-9]+('.'[0-9]+)?;
ID: [a-zA-Z_][a-zA-Z0-9_]*;
WS: [ \t]+ ->skip;
STRING : '"' ( '\\"' | ~["\r\n\t] )* '"' ;
LBRACE: '\u0001'{setCharPositionInLine(getCharPositionInLine() - 1);};//pseudo characters
RBRACE: '\u0002' {setCharPositionInLine(getCharPositionInLine() - 1);};
PSEUDO_NEWLINE: '\u0003' { setLine(getLine() + 1); setCharPositionInLine(0); } -> skip;
NEWLINE: '\r'? '\n';
//parser rules

prog: (definition|declaration)* EOF;

definition returns [std::vector<antlr4::ParserRuleContext*>recursiveRvalueCalls]: 'def' functionSignature NEWLINE LBRACE statement* RBRACE ;
declaration : 'extern' functionSignature NEWLINE;

statement: leStatement
| blockStatement
;

leStatement: singleStatement ';'? NEWLINE
;
blockStatement: 'if' '(' rvalue ')' ((NEWLINE LBRACE if+=statement* RBRACE)|if_single=leStatement) ('else' ((NEWLINE LBRACE else+=statement* RBRACE)|else_single=leStatement))? #ifStatement
| 'for' '(' ( 'var' entry+=assignment (',' entry+=assignment)*)? ';' rvalue ';' (update+=assignment (',' update+=assignment)*)? ')' NEWLINE LBRACE statement* RBRACE #forStatement
;
singleStatement: assignment #assignmentStatement
| 'var' assignment #variableDefinition
| functionCall #callStatement
| 'print' rvalue #printRvalue
| 'print' STRING #printString
| 'read' variable #readStatement
| 'return' (rvalue)? #returnStatement
| 'continue' #continueStatement
| 'break' #breakStatement
;
rvalue returns [double literalValue]: variable #rvalueVar
| 'nan' #nanLiteral
| (MINUS|PLUS)? NUMBER #floatLiteral
| functionCall #rvalueCall
|rvalue '/' rvalue #division
| rvalue '*' rvalue #multiplication
| rvalue MINUS rvalue #subtraction
| rvalue PLUS rvalue #addition
| rvalue '>=' rvalue #moreEqual
| rvalue '<=' rvalue #lessEqual
| rvalue '!=' rvalue #unequal
| rvalue '==' rvalue #equal
| rvalue '>' rvalue #moreThan
| rvalue '<' rvalue #lessThan
| '(' rvalue ')' #parenthesizedRvalue
;

variable : ID;
assignment: ID '=' rvalue;

functionSignature returns [std::string entry]: ID '(' parameters ')'
;
functionCall returns [std::string entry]: ID '(' arguments ')'
;
arguments : (rvalue (',' rvalue)*)?
;

parameters : (ID  (',' ID)*)?
;

