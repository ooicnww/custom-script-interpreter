#pragma once
#include <iostream>
#include <vector>
#include <any>
#include <vector>
#include <memory>
#include <unordered_map>
#include <cmath>
#include "nodes.h"
#include "lexer.h"

class Parser {
public:
    Parser(std::vector<Token> toks);
    std::optional<Token> match(TokenType type);
    Token require(TokenType type);

    std::unique_ptr<ExpressionNode> ParseCode();
    std::unique_ptr<ExpressionNode> ParseIdOrNum();
    std::unique_ptr<ExpressionNode> ParseExpression();
    std::unique_ptr<ExpressionNode> ParsePrint();
    std::unique_ptr<ExpressionNode> ParseStatement();


    std::unique_ptr<ExpressionNode> ParseAssignment();
    std::unique_ptr<ExpressionNode> ParseAndOr();
    std::unique_ptr<ExpressionNode> ParseComparison();
    std::unique_ptr<ExpressionNode> ParsePlusOrMinus();
    std::unique_ptr<ExpressionNode> ParseMulOrDivorPerc();
    std::unique_ptr<ExpressionNode> ParsePower();
    std::unique_ptr<ExpressionNode> ParseUnary();
    std::unique_ptr<ExpressionNode> ParseInParens();
    std::unique_ptr<ExpressionNode> ParseList();
    std::unique_ptr<ExpressionNode> ParseIf();
    std::unique_ptr<ExpressionNode> ParseWhile();
    std::unique_ptr<ExpressionNode> ParseFor();
    std::unique_ptr<ExpressionNode> ParseFunctionDef();
    std::unique_ptr<ExpressionNode> ParseFunctionCall(std::unique_ptr<ExpressionNode> callee);
    std::unique_ptr<ExpressionNode> ParseReturn();
    std::unique_ptr<ExpressionNode> ParseCallOrVar();
    
    Token& peek();

private:
    std::vector<Token> tokens;
    Scope scope;
    size_t cur_pos = 0;
};