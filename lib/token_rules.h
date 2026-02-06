#pragma once
#include <variant>
#include <string>
#include <regex>
#include <vector>
#include "lexer.h"

using Matcher = std::variant<std::regex, std::string, char>;

struct TokenRules {
    TokenType type;
    Matcher matcher;
    int priority;
};

std::vector<TokenRules> inline token_rules = {

    {TokenType::Number, std::regex(R"([0-9]+(\.[0-9]*)?([eE][-+]?[0-9]+)?)"), 3},
    {TokenType::String, std::regex(R"("([^"\\]|\\.)*")"), 3},

    {TokenType::If,std::string("if"), 6},
    {TokenType::Then,std::string("then"), 6},
    {TokenType::Else,std::string("else"), 6},
    {TokenType::ElseIf, std::string("else if"), 6},
    {TokenType::End,std::string("end"), 6},
    {TokenType::While,std::string("while"), 6},
    {TokenType::Function,std::string("function"), 6},
    {TokenType::Return,std::string("return"), 6},
    {TokenType::For,std::string("for"), 6},
    {TokenType::In,std::string("in"), 5},
    {TokenType::Range,std::string("range"), 6},

    {TokenType::Break,std::string("break"), 6},
    {TokenType::Continue,std::string("continue"), 6},
    {TokenType::True,std::string("true"), 6},
    {TokenType::False,std::string("false"), 6},
    {TokenType::Nul,std::string("nil"), 6},
    {TokenType::Print, "print", 6},
    {TokenType::And, "and", 6},
    {TokenType::Or, "or", 6},
    {TokenType::Not, "not", 6},



    {TokenType::Identifier, std::regex(R"([a-zA-Z_][a-zA-Z0-9_]*)"), 5},

    {TokenType::Equal, "==", 4},
    {TokenType::NotEqual, "!=", 4},
    {TokenType::LessEqual, "<=", 4},
    {TokenType::GreaterEqual, ">=", 4},
    {TokenType::PlusAssign, "+=", 4},
    {TokenType::MinusAssign, "-=", 4},
    {TokenType::MulAssign, "*=", 4},
    {TokenType::DivAssign, "/=", 4},
    {TokenType::ModAssign, "%=", 4},
    {TokenType::PowAssign, "^=", 4},

    {TokenType::Plus, '+', 1},
    {TokenType::Minus, '-', 1},
    {TokenType::Star, '*', 1},
    {TokenType::Slash, '/', 1},
    {TokenType::Percent, '%', 1},
    {TokenType::Caret, '^', 1},
    {TokenType::Assign, '=', 1},
    {TokenType::Less, '<', 1},
    {TokenType::Greater, '>', 1},

    {TokenType::LeftParen, '(', 1},
    {TokenType::RightParen, ')', 1},
    {TokenType::LeftBracket, '[', 1},
    {TokenType::RightBracket, ']', 1},
    {TokenType::Comma, ',', 1},
    {TokenType::Colon, ':', 1}
};

// ParseExpression()
//   → ParseAssignment()
//     → ParseAndOr()
//       → ParseComparison()
//         → ParsePlusOrMinus()
//           → ParseMulOrDiv()
//             → ParsePower()
//               → ParseUnary()
//                 → ParsePrimary()

