#include "parser.h"
#include "lexer.h"

Parser::Parser(std::vector<Token> toks)
    :tokens(toks) {}

std::optional<Token> Parser::match(TokenType type) {
    if (cur_pos < tokens.size() && tokens[cur_pos].type == type) {
        return tokens[cur_pos++];
    }
    return std::nullopt;
}

Token Parser::require(TokenType type) {
    if (auto tok = match(type)) {
        return *tok;
    }
    throw std::runtime_error("Expected token " + std::to_string(static_cast<int>(type)) + ", but found " + std::to_string(static_cast<int>(tokens[cur_pos].type)) + " at line " + std::to_string(tokens[cur_pos].line));
}

std::unique_ptr<ExpressionNode> Parser::ParseCode() {
    auto root = std::make_unique<StatementsNode>();
    while (cur_pos < tokens.size() && tokens[cur_pos].type != TokenType::EoF) {
        std::unique_ptr<ExpressionNode> expr = ParseStatement();
        root->add(std::move(expr));
    }
    return root;
}

std::unique_ptr<ExpressionNode> Parser::ParseIdOrNum() {
    const Token& tok = tokens[cur_pos];
    if (tok.type == TokenType::Number) {
        cur_pos++;
        return std::make_unique<NumberNode>(tok);
    } else if (tok.type == TokenType::Identifier) {
        return ParseCallOrVar();
    } else if (tok.type == TokenType::String) {
        cur_pos++;
        return std::make_unique<StringNode>(tok);
    } else if (tok.type == TokenType::LeftBracket) {
        return ParseList();
    } else if (tok.type == TokenType::Function) {
        return ParseFunctionDef();
    } else if (tok.type == TokenType::True || tok.type == TokenType::False) {
        cur_pos++;
        return std::make_unique<BooleanNode>(tok);
    }
    throw std::runtime_error("Unexpected token in expression at line " + std::to_string(tok.line));
}

std::unique_ptr<ExpressionNode> Parser::ParseList() {
    match(TokenType::LeftBracket);
    std::vector<std::unique_ptr<ExpressionNode>> elements;
    if (peek().type != TokenType::RightBracket) {
        while (true) {
            elements.push_back(ParseExpression());
            if (match(TokenType::Comma)) {
                if (peek().type == TokenType::RightBracket) {
                    break;
                }
            } else {
                break;
            }
        }
    }

    require(TokenType::RightBracket);
    return std::make_unique<ListNode>(std::move(elements));
}






Token& Parser::peek() {
    return tokens[cur_pos];
}

std::unique_ptr<ExpressionNode> Parser::ParseExpression() {
    return ParseAndOr();
}



std::unique_ptr<ExpressionNode> Parser::ParsePrint() {
    require(TokenType::LeftParen);
    auto expr = ParseExpression();
    require(TokenType::RightParen);
    return std::make_unique<PrintNode>(std::move(expr));
}



std::unique_ptr<ExpressionNode> Parser::ParseMulOrDivorPerc() {
    std::unique_ptr<ExpressionNode> left = ParsePower();
    while (true) {
        TokenType operat_type = peek().type;
        if (operat_type != TokenType::Star && operat_type != TokenType::Slash && operat_type != TokenType::Percent) {
            break;
        }
        Token operat = *match(operat_type);
        std::unique_ptr<ExpressionNode> right = ParsePower();
        left = std::make_unique<BinOperatorNode>(operat, std::move(left), std::move(right));
    }
    return left;
}

std::unique_ptr<ExpressionNode> Parser::ParsePlusOrMinus() {
    std::unique_ptr<ExpressionNode> left = ParseMulOrDivorPerc();
    while (true) {
        TokenType operat_type = peek().type;
        if (operat_type != TokenType::Plus && operat_type != TokenType::Minus) {
            break;
        }
        Token operat = *match(operat_type);
        std::unique_ptr<ExpressionNode> right = ParseMulOrDivorPerc();
        left = std::make_unique<BinOperatorNode>(operat, std::move(left), std::move(right));
    }
    return left;
}

std::unique_ptr<ExpressionNode> Parser::ParseInParens() {
    std::unique_ptr<ExpressionNode> vir;

    if (match(TokenType::LeftParen)) {
        vir = ParseExpression();
        require(TokenType::RightParen);
    } else {
        vir = ParseIdOrNum();
    }

    while (peek().type == TokenType::LeftBracket) {
        match(TokenType::LeftBracket);
        std::unique_ptr<ExpressionNode> start = nullptr;
        std::unique_ptr<ExpressionNode> end = nullptr;

        if (peek().type != TokenType::Colon && peek().type != TokenType::RightBracket) {
            start = ParseExpression();
        }
        if (match(TokenType::Colon)) {
            if (peek().type != TokenType::RightBracket) {
                end = ParseExpression();
            }
            require(TokenType::RightBracket);
            vir = std::make_unique<SliceNode>(std::move(vir), std::move(start), std::move(end));
        } else {
            require(TokenType::RightBracket);
            vir = std::make_unique<IndexNode>(std::move(vir), std::move(start));
        }
    }
    while (peek().type == TokenType::LeftParen) {
        match(TokenType::LeftParen);
        std::vector<std::unique_ptr<ExpressionNode>> args;
        if (peek().type != TokenType::RightParen) {
            args.push_back(ParseExpression());
            while (peek().type == TokenType::Comma) {
                match(TokenType::Comma);
                args.push_back(ParseExpression());
            }
        }
        require(TokenType::RightParen);
        vir = std::make_unique<FunctionCallNode>(std::move(vir), std::move(args));
    }

    return vir;
}



std::unique_ptr<ExpressionNode> Parser::ParseUnary() {
    if (match(TokenType::Minus) || match(TokenType::Plus)) {
        Token last_good = tokens[cur_pos - 1];
        std::unique_ptr<ExpressionNode> operand = ParseUnary();
        return std::make_unique<UnarOperatorNode>(last_good, std::move(operand));
    }
    return ParseInParens();
}

std::unique_ptr<ExpressionNode> Parser::ParsePower() {
    auto left = ParseUnary();
    if (match(TokenType::Caret)) {
        Token op = tokens[cur_pos - 1];
        std::unique_ptr<ExpressionNode> right = ParsePower();
        return std::make_unique<BinOperatorNode>(op, std::move(left), std::move(right));
    }
    return left;
}


std::unique_ptr<ExpressionNode> Parser::ParseComparison() {
    std::unique_ptr<ExpressionNode> left = ParsePlusOrMinus();
    while (true) {
        TokenType operat_type = peek().type;
        if (operat_type != TokenType::Equal && operat_type != TokenType::NotEqual && operat_type != TokenType::Less && operat_type != TokenType::LessEqual && operat_type != TokenType::Greater && operat_type != TokenType::GreaterEqual) {
            break;
        }
        Token operat = *match(operat_type);
        std::unique_ptr<ExpressionNode> right = ParsePlusOrMinus();
        left = std::make_unique<BinOperatorNode>(operat, std::move(left), std::move(right));
    }
    return left;
}

std::unique_ptr<ExpressionNode> Parser::ParseAndOr() {
    std::unique_ptr<ExpressionNode> left = ParseComparison();
    while (true) {
        TokenType operat_type = peek().type;
        if (operat_type != TokenType::Or && operat_type != TokenType::And) {
            break;
        }
        Token operat = *match(operat_type);
        std::unique_ptr<ExpressionNode> right = ParseComparison();
        left = std::make_unique<BinOperatorNode>(operat, std::move(left), std::move(right));
    }
    return left;
}

std::unique_ptr<ExpressionNode> Parser::ParseAssignment() {
    if (peek().type == TokenType::Identifier) {
        Token ID = peek();
        size_t cur = cur_pos;
        cur_pos++;
        if (match(TokenType::Assign)) {
            std::unique_ptr<ExpressionNode> right = ParseAndOr();
            return std::make_unique<AssignNode>(ID, std::move(right));
        }
        else {
            cur_pos = cur;
        }
    }

    return ParseAndOr();
}

std::unique_ptr<ExpressionNode> Parser::ParseIf() {
    auto if_node = std::make_unique<IfNode>();

    match(TokenType::If);
    std::unique_ptr<ExpressionNode> condition = ParseExpression();
    require(TokenType::Then);

    std::vector<std::unique_ptr<ExpressionNode>> body;
    while (peek().type != TokenType::Else && peek().type != TokenType::ElseIf && peek().type != TokenType::End) {
        body.push_back(ParseStatement());
    }
    if_node->branches.push_back({std::move(condition), std::move(body)});
    while (peek().type == TokenType::ElseIf) {
        match(TokenType::ElseIf);
        std::unique_ptr<ExpressionNode> elif_cond = ParseExpression();
        require(TokenType::Then);

        std::vector<std::unique_ptr<ExpressionNode>> elif_body;
        while (peek().type != TokenType::Else && peek().type != TokenType::ElseIf && peek().type != TokenType::End) {
            elif_body.push_back(ParseStatement());
        }
        if_node->branches.push_back({std::move(elif_cond), std::move(elif_body)});
    }
    if (peek().type == TokenType::Else) {
        match(TokenType::Else);
        while (peek().type != TokenType::End) {
            if_node->else_body.push_back(ParseStatement());
        }
    }

    require(TokenType::End);
    require(TokenType::If);

    return if_node;
}

std::unique_ptr<ExpressionNode> Parser::ParseStatement() {
    if (peek().type == TokenType::If) {
        cur_pos++;
        return ParseIf();
    } else if (peek().type == TokenType::Print) {
        cur_pos++;
        return ParsePrint();
    } else if (peek().type == TokenType::While) {
        return ParseWhile();
    } else if (peek().type == TokenType::For) {
        return ParseFor();
    } else if (peek().type == TokenType::Return) {
        cur_pos++;
        return ParseReturn();
    }
    else {
        return ParseAssignment();
    }
}

std::unique_ptr<ExpressionNode> Parser::ParseWhile() {
    match(TokenType::While);
    std::unique_ptr<ExpressionNode> cond = ParseExpression();

    std::vector<std::unique_ptr<ExpressionNode>> body;
    while (!(peek().type == TokenType::End && cur_pos + 1 < tokens.size() && tokens[cur_pos + 1].type == TokenType::While)){
        body.push_back(ParseStatement());
    }

    require(TokenType::End);
    require(TokenType::While);

    return std::make_unique<WhileNode>(std::move(cond), std::move(body));
}

std::unique_ptr<ExpressionNode> Parser::ParseFor() {
    match(TokenType::For);
    Token var_token = require(TokenType::Identifier);
    require(TokenType::In);
    require(TokenType::Range);
    require(TokenType::LeftParen);

    std::unique_ptr<ExpressionNode> from = ParseExpression();
    require(TokenType::Comma);
    std::unique_ptr<ExpressionNode> to = ParseExpression();

    std::unique_ptr<ExpressionNode> step;
    if (peek().type == TokenType::Comma) {
        match(TokenType::Comma);
        step = ParseExpression();
    } else {
        Token dummy;
        dummy.type = TokenType::Number;
        dummy.text = "1";
        dummy.line = var_token.line;
        step = std::make_unique<NumberNode>(dummy);
    }

    require(TokenType::RightParen);

    std::vector<std::unique_ptr<ExpressionNode>> body;
    while (!(peek().type == TokenType::End && tokens[cur_pos + 1].type == TokenType::For)) {
        body.push_back(ParseStatement());
    }

    require(TokenType::End);
    require(TokenType::For);

    return std::make_unique<ForNode>(var_token.text, std::move(from), std::move(to), std::move(step), std::move(body));
}

std::unique_ptr<ExpressionNode> Parser::ParseFunctionDef() {
    match(TokenType::Function);

    std::vector<std::string> param_names;
    require(TokenType::LeftParen);
    if (peek().type != TokenType::RightParen) {
        do {
            Token param = require(TokenType::Identifier);
            param_names.push_back(param.text);
        } while (match(TokenType::Comma));
    }
    require(TokenType::RightParen);

    std::vector<std::unique_ptr<ExpressionNode>> body;
    while (!(peek().type == TokenType::End && tokens[cur_pos + 1].type == TokenType::Function)) {
        body.push_back(ParseStatement());
    }

    require(TokenType::End);
    require(TokenType::Function);

    return std::make_unique<FunctionDefNode>(std::move(param_names), std::move(body));
}

std::unique_ptr<ExpressionNode> Parser::ParseFunctionCall(std::unique_ptr<ExpressionNode> callee) {
    match(TokenType::LeftParen);
    std::vector<std::unique_ptr<ExpressionNode>> args;

    if (peek().type != TokenType::RightParen) {
        args.push_back(ParseExpression());
        while (peek().type == TokenType::Comma) {
            match(TokenType::Comma);
            args.push_back(ParseExpression());
        }
    }

    require(TokenType::RightParen);
    return std::make_unique<FunctionCallNode>(std::move(callee), std::move(args));
}


std::unique_ptr<ExpressionNode> Parser::ParseReturn() {
    std::unique_ptr<ExpressionNode> expr = ParseExpression();
    return std::make_unique<ReturnNode>(std::move(expr));
}


std::unique_ptr<ExpressionNode> Parser::ParseCallOrVar() {
    Token id = require(TokenType::Identifier);
    std::unique_ptr<ExpressionNode> node = std::make_unique<IdentifierNode>(id);

    if (peek().type == TokenType::LeftParen) {
        match(TokenType::LeftParen);
        std::vector<std::unique_ptr<ExpressionNode>> args;
        if (peek().type != TokenType::RightParen) {
            do {
                args.push_back(ParseExpression());
            } while (match(TokenType::Comma));
        }
        require(TokenType::RightParen);
        return std::make_unique<FunctionCallNode>(std::move(node), std::move(args));
    }

    return node;
}











