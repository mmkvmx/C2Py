/* parser.y */
%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int yylex();
extern int yylineno;
extern char* yytext;
void yyerror(const char *s);

/* ── Настройки Python ───────────────────────────────────────── */
int use_dataclass = 1;
int dataclass_imported = 0;

/* ── Структуры ───────────────────────────────────────────────── */
#define MAX_FIELDS 64
#define FIELD_NAME_LEN 64
#define FIELD_TYPE_LEN 32

typedef struct {
    char type[FIELD_TYPE_LEN];
    char name[FIELD_NAME_LEN];
} Field;

Field struct_fields[MAX_FIELDS];
int struct_field_count = 0;
int indent_level = 0;

void print_indent() {
    for (int i = 0; i < indent_level; i++)
        printf("    ");
}

const char* c_type_to_py(const char* t) {
    if (strcmp(t,"int")   == 0) return "int";
    if (strcmp(t,"float") == 0) return "float";
    if (strcmp(t,"char")  == 0) return "str";
    if (strcmp(t,"void")  == 0) return "None";
    return t;
}

void emit_dataclass(const char* name) {
    if (!dataclass_imported) {
        printf("from dataclasses import dataclass\n\n");
        dataclass_imported = 1;
    }
    printf("@dataclass\nclass %s:\n", name);
    if (struct_field_count == 0) {
        printf("    pass\n");
    } else {
        for (int i = 0; i < struct_field_count; i++) {
            printf("    %s: %s = 0\n",
                   struct_fields[i].name,
                   c_type_to_py(struct_fields[i].type));
        }
    }
    printf("\n");
}

void emit_class(const char* name) {
    printf("class %s:\n    def __init__(self", name);
    for (int i = 0; i < struct_field_count; i++)
        printf(", %s=0", struct_fields[i].name);
    printf("):\n");
    if (struct_field_count == 0)
        printf("        pass\n");
    else {
        for (int i = 0; i < struct_field_count; i++)
            printf("        self.%s = %s\n",
                   struct_fields[i].name,
                   struct_fields[i].name);
    }
    printf("\n");
}

void handle_print(char* fmt, char* args) {
    print_indent();
    int len = strlen(fmt);
    int has_newline = (len >= 4 && fmt[len-3]=='\\' && fmt[len-2]=='n');
    if (has_newline) {
        fmt[len-3] = '"';
        fmt[len-2] = '\0';
    }
    const char* end_arg = has_newline ? "" : ", end=\"\"";
    if (args == NULL)
        printf("print(%s%s)\n", fmt, end_arg);
    else
        printf("print(%s %% (%s)%s)\n", fmt, args, end_arg);
}

void yyerror(const char *s) {
    fprintf(stderr, "Error at line %d: %s. Last token: '%s'\n",
            yylineno, s, yytext);
    exit(1);
}
%}

%union { char* sval; }
%token <sval> ID NUM STRING_LITERAL TYPE
%token STRUCT IF ELSE WHILE RETURN PRINT SCANF
%token LPAREN RPAREN LBRACE RBRACE LBRACKET RBRACKET SEMICOLON COMMA DOT
%token ASSIGN EQ NEQ LT GT LE GE PLUS MINUS MUL DIV

%type <sval> expression call_args args arg_list

%left EQ NEQ
%left LT GT LE GE
%left PLUS MINUS
%left MUL DIV
%nonassoc LOWER_THAN_ELSE
%nonassoc ELSE

%%
program:
    decl_list
    {
        printf("def read_int():\n");
        printf("    try:\n");
        printf("        return int(input())\n");
        printf("    except:\n");
        printf("        return -1\n\n");
        printf("\nif __name__ == \"__main__\":\n    main()\n");
    }
    ;
decl_list:
      /* пусто */
    | decl_list struct_def
    | decl_list func_def
    ;

struct_def:
    STRUCT ID LBRACE struct_field_list RBRACE SEMICOLON
    {
        if (use_dataclass)
            emit_dataclass($2);
        else
            emit_class($2);
        struct_field_count = 0;
    }
    ;

struct_field_list:
      /* пусто */
    | struct_field_list struct_field
    ;

struct_field:
    TYPE ID SEMICOLON
    {
        if (struct_field_count < MAX_FIELDS) {
            strncpy(struct_fields[struct_field_count].type, $1, FIELD_TYPE_LEN-1);
            strncpy(struct_fields[struct_field_count].name, $2, FIELD_NAME_LEN-1);
            struct_field_count++;
        }
    }
    | TYPE ID LBRACKET NUM RBRACKET SEMICOLON
    {
        if (struct_field_count < MAX_FIELDS) {
            strncpy(struct_fields[struct_field_count].type, $1, FIELD_TYPE_LEN-1);
            strncpy(struct_fields[struct_field_count].name, $2, FIELD_NAME_LEN-1);
            struct_field_count++;
        }
    }
    | STRUCT ID ID SEMICOLON
    {
        if (struct_field_count < MAX_FIELDS) {
            strncpy(struct_fields[struct_field_count].type, $2, FIELD_TYPE_LEN-1);
            strncpy(struct_fields[struct_field_count].name, $3, FIELD_NAME_LEN-1);
            struct_field_count++;
        }
    }
    ;

func_def:
    TYPE ID LPAREN args RPAREN
    {
        printf("def %s(%s):\n", $2, $4 ? $4 : "");
        indent_level = 1;
    }
    LBRACE statement_list RBRACE
    {
        indent_level = 0;
        printf("\n");
    }
    ;

args:
      /* пусто */ { $$ = NULL; }
    | arg_list    { $$ = $1;   }
    ;

arg_list:
      TYPE ID
      { $$ = $2; }
    | arg_list COMMA TYPE ID
    {
        char buf[1024];
        snprintf(buf, sizeof(buf), "%s, %s", $1, $4);
        $$ = strdup(buf);
    }
    ;

if_head:
    IF LPAREN expression RPAREN LBRACE
    {
        print_indent();
        printf("if %s:\n", $3);
        indent_level++;
    }
    ;

while_head:
    WHILE LPAREN expression RPAREN LBRACE
    {
        print_indent();
        printf("while %s:\n", $3);
        indent_level++;
    }
    ;

statement_list:
      /* пусто */
    | statement_list statement
    ;

statement:
      TYPE ID SEMICOLON
      { print_indent(); printf("%s = 0\n", $2); }

    | TYPE ID ASSIGN expression SEMICOLON
      { print_indent(); printf("%s = %s\n", $2, $4); }

    | ID ASSIGN expression SEMICOLON
      { print_indent(); printf("%s = %s\n", $1, $3); }

    | STRUCT ID ID SEMICOLON
      { print_indent(); printf("%s = %s()\n", $3, $2); }

    | ID DOT ID ASSIGN expression SEMICOLON
      { print_indent(); printf("%s.%s = %s\n", $1, $3, $5); }

    | ID LBRACKET expression RBRACKET ASSIGN expression SEMICOLON
      { print_indent(); printf("%s[%s] = %s\n", $1, $3, $6); }

    | PRINT LPAREN STRING_LITERAL RPAREN SEMICOLON
      { handle_print($3, NULL); }

    | PRINT LPAREN STRING_LITERAL COMMA call_args RPAREN SEMICOLON
      { handle_print($3, $5); }

    | SCANF LPAREN call_args RPAREN SEMICOLON
      { /* пропускаем scanf */ }

    | RETURN expression SEMICOLON
      { print_indent(); printf("return %s\n", $2); }

    | if_head statement_list RBRACE %prec LOWER_THAN_ELSE
      { indent_level--; }

    | if_head statement_list RBRACE ELSE LBRACE
      {
          indent_level--;
          print_indent();
          printf("else:\n");
          indent_level++;
      }
      statement_list RBRACE
      { indent_level--; }

    | while_head statement_list RBRACE
      { indent_level--; }

    | ID LPAREN call_args RPAREN SEMICOLON
      { print_indent(); printf("%s(%s)\n", $1, $3); }

    | ID LPAREN RPAREN SEMICOLON
      { print_indent(); printf("%s()\n", $1); }

    /* int arr[100]; */
    | TYPE ID LBRACKET NUM RBRACKET SEMICOLON
      { print_indent(); printf("%s = [0] * %s\n", $2, $4); }
    ;

call_args:
      expression
      { $$ = $1; }
    | call_args COMMA expression
    {
        char buf[1024];
        snprintf(buf, sizeof(buf), "%s, %s", $1, $3);
        $$ = strdup(buf);
    }
    ;

expression:
      NUM   { $$ = $1; }
    | ID    { $$ = $1; }
    | STRING_LITERAL { $$ = $1; }
    | expression PLUS  expression  { char b[512]; snprintf(b,sizeof(b),"%s + %s",      $1,$3); $$=strdup(b); }
    | expression MINUS expression  { char b[512]; snprintf(b,sizeof(b),"%s - %s",      $1,$3); $$=strdup(b); }
    | expression MUL   expression  { char b[512]; snprintf(b,sizeof(b),"%s * %s",      $1,$3); $$=strdup(b); }
    | expression DIV   expression  { char b[512]; snprintf(b,sizeof(b),"int(%s / %s)", $1,$3); $$=strdup(b); }
    | expression EQ    expression  { char b[512]; snprintf(b,sizeof(b),"%s == %s",     $1,$3); $$=strdup(b); }
    | expression NEQ   expression  { char b[512]; snprintf(b,sizeof(b),"%s != %s",     $1,$3); $$=strdup(b); }
    | expression LT    expression  { char b[512]; snprintf(b,sizeof(b),"%s < %s",      $1,$3); $$=strdup(b); }
    | expression LE    expression  { char b[512]; snprintf(b,sizeof(b),"%s <= %s",     $1,$3); $$=strdup(b); }
    | expression GT    expression  { char b[512]; snprintf(b,sizeof(b),"%s > %s",      $1,$3); $$=strdup(b); }
    | expression GE    expression  { char b[512]; snprintf(b,sizeof(b),"%s >= %s",     $1,$3); $$=strdup(b); }
    | LPAREN expression RPAREN     { char b[512]; snprintf(b,sizeof(b),"(%s)",         $2);    $$=strdup(b); }
    | ID LBRACKET expression RBRACKET
                                   { char b[512]; snprintf(b,sizeof(b),"%s[%s]",       $1,$3); $$=strdup(b); }
    | ID DOT ID                    { char b[512]; snprintf(b,sizeof(b),"%s.%s",        $1,$3); $$=strdup(b); }
    | ID LPAREN call_args RPAREN   { char b[512]; snprintf(b,sizeof(b),"%s(%s)",       $1,$3); $$=strdup(b); }
    | ID LPAREN RPAREN             { char b[512]; snprintf(b,sizeof(b),"%s()",         $1);    $$=strdup(b); }
    ;

%%
int main(int argc, char* argv[]) {
    for (int i = 1; i < argc; i++)
        if (strcmp(argv[i], "--class") == 0)
            use_dataclass = 0;

    yyparse();
    return 0;
}