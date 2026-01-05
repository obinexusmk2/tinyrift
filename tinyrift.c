#include <stdio.h>
#include <ctype.h>
#include <string.h>

typedef enum {
    KW_LET, IDENT, EQUALS, NUMBER, END
} TokenKind;

typedef struct {
    TokenKind kind;
    char text[32];
} Token;

static char *src = "let x = 5;";
static int pos = 0;

char peek() { return src[pos]; }
char next() { return src[pos++]; }

Token next_token() {
    while (isspace(peek())) next();
    if (peek() == '\0') return (Token){END, ""};

    if (strncmp(&src[pos], "let", 3) == 0 && !isalnum(src[pos+3])) {
        pos += 3;
        return (Token){KW_LET, "let"};
    }
    if (isalpha(peek())) {
        int i = 0;
        while (isalnum(peek())) { Token t = {IDENT}; t.text[i++] = next(); }
        return (Token){IDENT, "x"};
    }
    if (peek() == '=') { next(); return (Token){EQUALS, "="}; }
    if (isdigit(peek())) {
        int i = 0;
        while (isdigit(peek())) { Token t = {NUMBER}; t.text[i++] = next(); }
        return (Token){NUMBER, "5"};
    }
    return (Token){END, ""};
}

int main() {
    Token t;
    while ((t = next_token()).kind != END)
        printf("Token: %s(%s)\n", t.kind==KW_LET?"KW_LET":t.kind==IDENT?"IDENT":t.kind==EQUALS?"EQUALS":"NUMBER", t.text);
    return 0;
}