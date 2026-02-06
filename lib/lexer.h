#pragma once
#include <iostream>
#include <vector>
#include <memory>

enum class TokenType {
    Identifier,
    Number,
    String,
    If, Then, Else, End, While, Function, Return, For, In, Break, Continue, ElseIf,
    True, False, Nul,
    Plus, Minus, Star, Slash, Percent, Caret, Range,
    Equal, NotEqual, Less, LessEqual, Greater, GreaterEqual,
    And, Or, Not,
    Assign, PlusAssign, MinusAssign, MulAssign, DivAssign, ModAssign, PowAssign,
    LeftParen, RightParen, LeftBracket, RightBracket, Comma, Colon, Print,
    Comment, EoF

};

struct Token {
    TokenType type;
    std::string text;
    size_t pos;
    size_t line;
};

class Lexer {
public:
    Lexer(std::istream& input_stream);
    std::vector<Token> MakeTokens();
private:
    std::istream& input;
    size_t cur_line = 0;
    size_t cur_pos = 0;

};
