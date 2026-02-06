#include "interpreter.h"
#include <sstream>
#include <iostream>

std::string TokenTypeToString(TokenType type) {
    switch (type) {
        case TokenType::Number: return "Number";
        case TokenType::String: return "String";

        case TokenType::If: return "If";
        case TokenType::Then: return "Then";
        case TokenType::Else: return "Else";
        case TokenType::End: return "End";
        case TokenType::While: return "While";
        case TokenType::Function: return "Function";
        case TokenType::Return: return "Return";
        case TokenType::For: return "For";
        case TokenType::In: return "In";
        case TokenType::Break: return "Break";
        case TokenType::Continue: return "Continue";
        case TokenType::True: return "True";
        case TokenType::False: return "False";
        case TokenType::Nul: return "Nil";
        case TokenType::Range: return "Range";

        case TokenType::Identifier: return "Identifier";

        case TokenType::Equal: return "Equal";
        case TokenType::NotEqual: return "NotEqual";
        case TokenType::LessEqual: return "LessEqual";
        case TokenType::GreaterEqual: return "GreaterEqual";
        case TokenType::PlusAssign: return "PlusAssign";
        case TokenType::MinusAssign: return "MinusAssign";
        case TokenType::MulAssign: return "MulAssign";
        case TokenType::DivAssign: return "DivAssign";
        case TokenType::ModAssign: return "ModAssign";
        case TokenType::PowAssign: return "PowAssign";
        case TokenType::And: return "And";
        case TokenType::Or: return "Or";
        case TokenType::Not: return "Not";
        case TokenType::Print: return "Print";

        case TokenType::Plus: return "Plus";
        case TokenType::Minus: return "Minus";
        case TokenType::Star: return "Star";
        case TokenType::Slash: return "Slash";
        case TokenType::Percent: return "Percent";
        case TokenType::Caret: return "Caret";
        case TokenType::Assign: return "Assign";
        case TokenType::Less: return "Less";
        case TokenType::Greater: return "Greater";
        case TokenType::ElseIf: return "ElseIf";

        case TokenType::LeftParen: return "LeftParen";
        case TokenType::RightParen: return "RightParen";
        case TokenType::LeftBracket: return "LeftBracket";
        case TokenType::RightBracket: return "RightBracket";
        case TokenType::Comma: return "Comma";
        case TokenType::Colon: return "Colon";

        case TokenType::EoF: return "EOF";

        default: return "Unknown";
    }
}


int main() {
    Scope global_scope;
    AddStandardLibrary(global_scope);
    std::string input_code = R"(
        s = "ITMO"
        while  len(s) < 12
            s = s * 2
        end while
        print(s)

)";

    std::istringstream stream(input_code);

    Lexer lexer(stream);
    std::vector<Token> tokens;

    try {
        tokens = lexer.MakeTokens();
    } catch (const std::exception& e) {
        std::cerr << "Lexer error: " << e.what() << "\n";
        return 1;
    }

    for (const Token& token : tokens) {
        std::cout << "Token(type=" << TokenTypeToString(token.type)
                  << ", text=\"" << token.text
                  << "\", line=" << token.line
                  << ", pos=" << token.pos << ")\n";
    }

    // Lexer lexer(stream);
    // auto tokens = lexer.MakeTokens();

    Parser parser(tokens);
    std::unique_ptr<ExpressionNode> ast = parser.ParseCode();
    ast->dump(std::cout);

    Scope scope;
    ast->evaluate(scope, std::cout);


    return 0;
}
// int main() {
//     std::string code = R"(x = 5
// print(x)
// )";
//     std::istringstream input(code);
//     interpret(input, std::cout);  // <- вызываем interpret
//     return 0;
// }
// Отладочная функция для вывода AST
// void PrintAST(const ExpressionNode* node, const std::string& indent = "", bool last = true) {
//     if (!node) return;
//
//     std::string prefix = indent + (last ? "|-- " : "|-- ");
//     std::string next_indent = indent + (last ? "    " : "|   ");
//
//     if (const auto* stmts = dynamic_cast<const StatementsNode*>(node)) {
//         std::cout << prefix << "Statements\n";
//         for (size_t i = 0; i < stmts->statements.size(); ++i) {
//             PrintAST(stmts->statements[i].get(), next_indent, i == stmts->statements.size() - 1);
//         }
//
//     } else if (const auto* num = dynamic_cast<const NumberNode*>(node)) {
//         std::cout << prefix << "Number(" << num->token.text << ")\n";
//
//     } else if (const auto* id = dynamic_cast<const IdentifierNode*>(node)) {
//         std::cout << prefix << "Identifier(" << id->token.text << ")\n";
//
//     } else if (const auto* unop = dynamic_cast<const UnarOperatorNode*>(node)) {
//         std::cout << prefix << "UnOp(" << unop->operat.text << ")\n";
//         PrintAST(unop->operand.get(), next_indent, true);
//
//     } else if (const auto* binop = dynamic_cast<const BinOperatorNode*>(node)) {
//         std::cout << prefix << "BinOp(" << binop->operat.text << ")\n";
//         PrintAST(binop->left.get(), next_indent, false);
//         PrintAST(binop->right.get(), next_indent, true);
//
//     } else if (const auto* assign = dynamic_cast<const AssignNode*>(node)) {
//         std::cout << prefix << "Assign(" << assign->variable.text << ")\n";
//         PrintAST(assign->value.get(), next_indent, true);
//
//     } else if (const auto* print = dynamic_cast<const PrintNode*>(node)) {
//         std::cout << prefix << "Print\n";
//         PrintAST(print->value.get(), next_indent, true);
//
//     } else {
//         std::cout << prefix << "UnknownNode\n";
//     }
// }


// int main() {
//     std::string code = R"(
//         x = [1, 2]
//         print(x[0])
//     )";
//
//     std::istringstream stream(code);
//
//     Lexer lexer(stream);
//     auto tokens = lexer.MakeTokens();
//
//     Parser parser(tokens);
//     std::unique_ptr<ExpressionNode> ast = parser.ParseCode();
//
//     Scope scope;
//     ast->evaluate(scope, std::cout);  // вывод происходит в PrintNode
// }


