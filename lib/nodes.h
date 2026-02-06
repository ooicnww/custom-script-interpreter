#pragma once
#include <iostream>
#include <vector>
#include <any>
#include <vector>
#include <memory>
#include <unordered_map>
#include <cmath>
#include "lexer.h"
#include "token_rules.h"

using Scope = std::unordered_map<std::string, std::any>;

void inline printIndent(std::ostream& out, int indent) {
    for (int i = 0; i < indent; ++i) {
        out << "  ";
    }
}

inline bool IsTruthy(const std::any& val) {
    if (val.type() == typeid(double)) {
        return std::any_cast<double>(val) != 0.0;
    } else if (val.type() == typeid(bool)) {
        return std::any_cast<bool>(val);
    } else if (val.type() == typeid(std::string)) {
        return !std::any_cast<std::string>(val).empty();
    } else if (val.type() == typeid(std::vector<std::any>)) {
        return !std::any_cast<std::vector<std::any>>(val).empty();
    } else if (val.has_value()) {
        return true;
    }
    return false;
}


class ExpressionNode {
public:
    virtual ~ExpressionNode() = default;
    virtual std::any evaluate(Scope& scope, std::ostream& output) = 0;
    virtual void dump(std::ostream& out, int indent = 0) const = 0;

};


class StatementsNode : public ExpressionNode {
public:
    std::vector<std::unique_ptr<ExpressionNode>> statements;

    void add(std::unique_ptr<ExpressionNode> node) {
        statements.push_back(std::move(node));
    }

    std::any evaluate(Scope& scope, std::ostream& output) {
        for (std::unique_ptr<ExpressionNode>& elem : statements) {
            elem->evaluate(scope, output);
        }
        return nullptr;
    }

    void dump(std::ostream& out, int indent) const {
        printIndent(out, indent);
        out << "StatementsNode\n";
        for (const auto& stmt : statements) {
            stmt->dump(out, indent + 1);
        }
    }

};

class IdentifierNode : public ExpressionNode {
public:
    IdentifierNode(const Token& tok)
    : token(tok) {}

    std::any evaluate(Scope& scope, std::ostream& output) {
        return scope.at(token.text);
    }

    void dump(std::ostream& out, int indent) const {
        printIndent(out, indent);
        out << "IdentifierNode(" << token.text << ")\n";
    }


    Token token;
};

class NumberNode : public ExpressionNode {
public:
    NumberNode(const Token& tok)
    : token(tok) {}

    std::any evaluate(Scope& scope, std::ostream& output) {
        return std::stod(token.text);
    }

    void dump(std::ostream& out, int indent) const {
        printIndent(out, indent);
        out << "NumberNode(" << token.text << ")\n";
    }


    Token token;
};

class StringNode : public ExpressionNode {
public:
    StringNode(const Token& tok)
    : token(tok) {}

    std::any evaluate(Scope& scope, std::ostream& output) {
        return std::string(token.text);
    }

    void dump(std::ostream& out, int indent) const {
        printIndent(out, indent);
        out << "StringNode(\"" << token.text << "\")\n";
    }

    Token token;
};


class BinOperatorNode : public ExpressionNode {
public:
    BinOperatorNode(Token oper, std::unique_ptr<ExpressionNode> left, std::unique_ptr<ExpressionNode> right)
        : operat(std::move(oper)), left(std::move(left)), right(std::move(right)) {}

std::any evaluate(Scope& scope, std::ostream& output) {
    std::any lhs_any = left->evaluate(scope, output);
    std::any rhs_any = right->evaluate(scope, output);

    if (lhs_any.type() == typeid(std::string) && rhs_any.type() == typeid(std::string)) {
        if (operat.type == TokenType::Plus) {
            return std::any_cast<std::string>(lhs_any) + std::any_cast<std::string>(rhs_any);
        }
        return EvalStringOps(
            std::any_cast<const std::string&>(lhs_any),
            std::any_cast<const std::string&>(rhs_any)
        );
    }

    if (operat.type == TokenType::Star &&
        ((lhs_any.type() == typeid(std::string) && rhs_any.type() == typeid(double)) ||
         (lhs_any.type() == typeid(double)     && rhs_any.type() == typeid(std::string)))) {
        std::string str   = std::any_cast<std::string>(
                                 lhs_any.type() == typeid(std::string) ? lhs_any : rhs_any);
        double      times = std::any_cast<double>(
                                 lhs_any.type() == typeid(double) ? lhs_any : rhs_any);
        return EvalStringTimes(str, times);
    }

    if (lhs_any.type() == typeid(std::vector<std::any>) && rhs_any.type() == typeid(std::vector<std::any>)) {
        if (operat.type == TokenType::Plus) {
            return EvalListConcat(
                std::any_cast<const std::vector<std::any>&>(lhs_any),
                std::any_cast<const std::vector<std::any>&>(rhs_any)
            );
        }
        throw std::runtime_error("Unsupported list binary operator");
    }
        if (operat.type == TokenType::Star &&
        ((lhs_any.type() == typeid(std::vector<std::any>) && rhs_any.type() == typeid(double)) ||
         (lhs_any.type() == typeid(double)             && rhs_any.type() == typeid(std::vector<std::any>)))) {
        std::vector<std::any> list  = std::any_cast<std::vector<std::any>>(
                                         lhs_any.type() == typeid(std::vector<std::any>) ? lhs_any : rhs_any);
        double                 times = std::any_cast<double>(
                                         lhs_any.type() == typeid(double) ? lhs_any : rhs_any);
        return EvalListTimes(list, times);
    }

    if (lhs_any.type() == typeid(double) && rhs_any.type() == typeid(double)) {
        return EvalNumericOps(
            std::any_cast<double>(lhs_any),
            std::any_cast<double>(rhs_any)
        );
    }

    throw std::runtime_error("Unsupported operand types for binary operator");
}


    void dump(std::ostream& out, int indent) const {
        printIndent(out, indent);
        out << "BinOperatorNode(" << static_cast<int>(operat.type) << ")\n";
        left->dump(out, indent + 1);
        right->dump(out, indent + 1);
    }

    Token operat;
    std::unique_ptr<ExpressionNode> left;
    std::unique_ptr<ExpressionNode> right;

private:
    std::any EvalStringOps(const std::string& lhs, const std::string& rhs) {
        switch (operat.type) {
            case TokenType::Plus: return lhs + rhs;
            case TokenType::Minus:
                if (lhs.ends_with(rhs)) return lhs.substr(0, lhs.size() - rhs.size());
            return lhs;
            case TokenType::Equal:
                return lhs == rhs;
            case TokenType::NotEqual:
                return lhs != rhs;
            case TokenType::Less:
                return lhs < rhs;
            case TokenType::LessEqual:
                return lhs <= rhs;
            case TokenType::Greater:
                return lhs > rhs;
            case TokenType::GreaterEqual:
                return lhs >= rhs;
            default: throw std::runtime_error("Unsupported string binary operator");
        }
    }
    std::any EvalStringTimes(const std::string& str, double times) {
        if (times < 0) return std::string("");
        std::string result;
        for (int i = 0; i < static_cast<int>(times); ++i) {
            result += str;
        }
        return result;
    }
    std::any EvalListTimes(const std::vector<std::any>& list, double times) {
        if (times < 0) return std::vector<std::any>();
        std::vector<std::any> result;
        result.reserve(list.size() * static_cast<int>(times));
        for (int i = 0; i < static_cast<int>(times); ++i) {
            result.insert(result.end(), list.begin(), list.end());
        }
        return result;
    }
    std::any EvalListConcat(const std::vector<std::any>& lhs, const std::vector<std::any>& rhs) {
    if (operat.type == TokenType::Plus) {
        std::vector<std::any> result;
        result.reserve(lhs.size() + rhs.size());
        result.insert(result.end(), lhs.begin(), lhs.end());
        result.insert(result.end(), rhs.begin(), rhs.end());
        return result;
    }
    throw std::runtime_error("Unsupported list binary operator");
}
    std::any EvalNumericOps(double lhs, double rhs) {
        switch (operat.type) {
            case TokenType::Plus: return lhs + rhs;
            case TokenType::Minus: return lhs - rhs;
            case TokenType::Star: return lhs * rhs;
            case TokenType::Slash: return lhs / rhs;
            case TokenType::Percent: return std::fmod(lhs, rhs);
            case TokenType::Caret: return std::pow(lhs, rhs);
            case TokenType::Equal: return lhs == rhs;
            case TokenType::NotEqual: return lhs != rhs;
            case TokenType::Less: return lhs < rhs;
            case TokenType::LessEqual: return lhs <= rhs;
            case TokenType::Greater: return lhs > rhs;
            case TokenType::GreaterEqual: return lhs >= rhs;
            case TokenType::And: return (lhs != 0.0) && (rhs != 0.0);
            case TokenType::Or: return (lhs != 0.0) || (rhs != 0.0);
            default: throw std::runtime_error("Unsupported numeric binary operator");
        }
    }
};

class UnarOperatorNode : public ExpressionNode {
public:
    UnarOperatorNode(Token oper, std::unique_ptr<ExpressionNode> operand)
        : operat(std::move(oper)), operand(std::move(operand)) {}

    std::any evaluate(Scope& scope, std::ostream& output) {
        auto val_any = operand->evaluate(scope, output);
        if (val_any.type() != typeid(double)) {
            throw std::runtime_error("Unary operator works only with numbers");
        }
        double val = std::any_cast<double>(val_any);

        switch (operat.type) {
            case TokenType::Minus:
                return -val;
            case TokenType::Plus:
                return val;
            case TokenType::Not:
                return (val == 0.0);
            default:
                throw std::runtime_error("Unknown unary operator");
        }
    }

    void dump(std::ostream& out, int indent = 0) const override {
        out << std::string(indent, ' ') << "UnarOperatorNode " << std::any_cast<std::string>(operat.type) << "\n";
        operand->dump(out, indent + 2);
    }


    Token operat;
    std::unique_ptr<ExpressionNode> operand;
};

class AssignNode : public ExpressionNode {
public:
    AssignNode(Token variable, std::unique_ptr<ExpressionNode> value)
        : variable(std::move(variable)), value(std::move(value)) {}

    std::any evaluate(Scope& scope, std::ostream& output) {
        std::any val = value->evaluate(scope, output);
        scope[variable.text] = val;
        return val;
    }

    void dump(std::ostream& out, int indent) const {
        printIndent(out, indent);
        out << "AssignNode(" << variable.text << ")\n";
        value->dump(out, indent + 1);
    }

    Token variable;
    std::unique_ptr<ExpressionNode> value;
};


class PrintNode : public ExpressionNode {
public:
    std::unique_ptr<ExpressionNode> expr;

    explicit PrintNode(std::unique_ptr<ExpressionNode> e)
        : expr(std::move(e)) {}

    std::any evaluate(Scope& scope, std::ostream& output) override {
        std::any value = expr->evaluate(scope, output);

        if (value.type() == typeid(int)) {
            output << std::any_cast<int>(value);
        } else if (value.type() == typeid(double)) {
            output << std::any_cast<double>(value);
        } else if (value.type() == typeid(std::string)) {
            output << std::any_cast<std::string>(value);
        } else if (value.type() == typeid(bool)) {
            output << (std::any_cast<bool>(value) ? "true" : "false");
        } else {
            std::any value = expr->evaluate(scope, output);
            output << "Debug type: " << value.type().name();
        }

        return {};
    }

    void dump(std::ostream& out, int indent = 0) const override {
        out << std::string(indent, ' ') << "PrintNode\n";
        expr->dump(out, indent + 2);
    }
};


class IndexNode : public ExpressionNode {
public:
    IndexNode(std::unique_ptr<ExpressionNode> container, std::unique_ptr<ExpressionNode> index)
        : container(std::move(container)), index(std::move(index)) {}

    std::any evaluate(Scope& scope, std::ostream& output) {
        std::any cont = container->evaluate(scope, output);
        std::any ind = index->evaluate(scope, output);

        if (ind.type() != typeid(double)) {
            throw std::runtime_error("Index must be a number");
        }
        int idx = static_cast<int>(std::any_cast<double>(ind));

        if (cont.type() == typeid(std::vector<std::any>)) {
            auto& vec = std::any_cast<std::vector<std::any>&>(cont);
            if (idx < 0) idx += static_cast<int>(vec.size());
            if (idx < 0 || idx >= static_cast<int>(vec.size())) {
                throw std::runtime_error("Index out of bounds");
            }
            return vec[idx];
        }
        if (cont.type() == typeid(std::string)) {
            auto& str = std::any_cast<std::string&>(cont);
            if (idx < 0) idx += static_cast<int>(str.size());
            if (idx < 0 || idx >= static_cast<int>(str.size())) {
                throw std::runtime_error("String index out of bounds");
            }
            return str.substr(idx, 1);
        }
        throw std::runtime_error("Cannot index this type");
    }

    void dump(std::ostream& out, int indent = 0) const override {
        out << std::string(indent, ' ') << "IndexNode\n";
        container->dump(out, indent + 2);
        index->dump(out, indent + 2);
    }


private:
    std::unique_ptr<ExpressionNode> container;
    std::unique_ptr<ExpressionNode> index;
};


class SliceNode : public ExpressionNode {
public:
    SliceNode(std::unique_ptr<ExpressionNode> container, std::unique_ptr<ExpressionNode> start, std::unique_ptr<ExpressionNode> end)
        : container(std::move(container)), start(std::move(start)), end(std::move(end)) {}

    std::any evaluate(Scope& scope, std::ostream& output) override {
        std::any cont = container->evaluate(scope, output);
        int from = 0;
        int to = -1;
        if (start) {
            std::any s = start->evaluate(scope, output);
            if (s.type() != typeid(double)) {
                throw std::runtime_error("Slice start must be a number");
            }
            from = static_cast<int>(std::any_cast<double>(s));
        }
        if (end) {
            std::any e = end->evaluate(scope, output);
            if (e.type() != typeid(double)) {
                throw std::runtime_error("Slice end must be a number");
            }
            to = static_cast<int>(std::any_cast<double>(e));
        }

        if (cont.type() == typeid(std::vector<std::any>)) {
            auto& vec = std::any_cast<std::vector<std::any>&>(cont);
            int size = static_cast<int>(vec.size());
            if (to == -1) {
                to = size;
            }
            if (from < 0) {
                from += size;
            }
            if (to < 0) {
                to += size;
            }
            from = std::clamp(from, 0, size);
            to = std::clamp(to, 0, size);
            std::vector<std::any> result;
            for (int i = from; i < to; ++i) {
                result.push_back(vec[i]);
            }
            return result;
        }
        if (cont.type() == typeid(std::string)) {
            auto& str = std::any_cast<std::string&>(cont);
            int size = static_cast<int>(str.size());
            if (to == -1) {
                to = size;
            }
            if (from < 0) {
                from += size;
            }
            if (to < 0) {
                to += size;
            }
            from = std::clamp(from, 0, size);
            to = std::clamp(to, 0, size);
            return str.substr(from, to - from);
        }

        throw std::runtime_error("Cannot slice this type");
    }

    void dump(std::ostream& out, int indent = 0) const override {
        out << std::string(indent, ' ') << "SliceNode\n";
        container->dump(out, indent + 2);
        if (start) start->dump(out, indent + 2);
        if (end) end->dump(out, indent + 2);
    }


private:
    std::unique_ptr<ExpressionNode> container;
    std::unique_ptr<ExpressionNode> start;
    std::unique_ptr<ExpressionNode> end;
};


class ListNode : public ExpressionNode {
public:
    ListNode(std::vector<std::unique_ptr<ExpressionNode>> elements)
        : elems(std::move(elements)) {}

    std::any evaluate(Scope& scope, std::ostream& output) override {
        std::vector<std::any> result;
        for (auto& elem : elems) {
            result.push_back(elem->evaluate(scope, output));
        }
        return result;
    }

    void dump(std::ostream& out, int indent = 0) const override {
        out << std::string(indent, ' ') << "ListNode\n";
        for (const auto& e : elems) {
            e->dump(out, indent + 2);
        }
    }


private:
    std::vector<std::unique_ptr<ExpressionNode>> elems;
};

class IfNode : public ExpressionNode {
public:
    struct Branch {
        std::unique_ptr<ExpressionNode> condition;
        std::vector<std::unique_ptr<ExpressionNode>> body;
    };

    std::vector<Branch> branches;
    std::vector<std::unique_ptr<ExpressionNode>> else_body;

    std::any evaluate(Scope& scope, std::ostream& output) {
        for (auto& br : branches) {
            std::any val = br.condition->evaluate(scope, output);
            if (IsTruthy(val)) {
                for (std::unique_ptr<ExpressionNode>& stmt : br.body) {
                    stmt->evaluate(scope, output);
                }
                return {};
            }
        }

        for (std::unique_ptr<ExpressionNode>& stmt : else_body) {
            stmt->evaluate(scope, output);
        }

        return {};
    }

    void dump(std::ostream& out, int indent) const {
        printIndent(out, indent);
        out << "IfNode\n";
        for (const auto& br : branches) {
            printIndent(out, indent + 1);
            out << "Condition:\n";
            br.condition->dump(out, indent + 2);
            printIndent(out, indent + 1);
            out << "Body:\n";
            for (const auto& stmt : br.body) {
                stmt->dump(out, indent + 2);
            }
        }
        if (!else_body.empty()) {
            printIndent(out, indent + 1);
            out << "Else:\n";
            for (const auto& stmt : else_body) {
                stmt->dump(out, indent + 2);
            }
        }
    }
};

class WhileNode : public ExpressionNode {
public:
    WhileNode(std::unique_ptr<ExpressionNode> cond, std::vector<std::unique_ptr<ExpressionNode>> body)
        : condition(std::move(cond)), body(std::move(body)) {}

    std::any evaluate(Scope& scope, std::ostream& output) override {
        while (true) {
            std::any cond = condition->evaluate(scope, output);
            // if (cond.type() != typeid(double)) {
            //     throw std::runtime_error("While condition must be numeric");
            // }
            //
            if (!IsTruthy(cond)) {
                break;
            }

            for (const auto& stmt : body) {
                stmt->evaluate(scope, output);
            }
        }
        return {};
    }


    void dump(std::ostream& out, int indent = 0) const override {
        printIndent(out, indent);
        out << "WhileNode\n";
        condition->dump(out, indent + 1);
        for (const auto& stmt : body) {
            stmt->dump(out, indent + 1);
        }
    }

private:
    std::unique_ptr<ExpressionNode> condition;
    std::vector<std::unique_ptr<ExpressionNode>> body;
};

class ForNode : public ExpressionNode {
public:
    ForNode(std::string var_name,
            std::unique_ptr<ExpressionNode> from,
            std::unique_ptr<ExpressionNode> to,
            std::unique_ptr<ExpressionNode> step,
            std::vector<std::unique_ptr<ExpressionNode>> body)
        : var_name(std::move(var_name)), from_expr(std::move(from)),
          to_expr(std::move(to)), step_expr(std::move(step)), body(std::move(body)) {}

    std::any evaluate(Scope& scope, std::ostream& output) override {
        double from = std::any_cast<double>(from_expr->evaluate(scope, output));
        double to = std::any_cast<double>(to_expr->evaluate(scope, output));
        double step = std::any_cast<double>(step_expr->evaluate(scope, output));

        for (double i = from; (step > 0 ? i < to : i > to); i += step) {
            scope[var_name] = i;
            for (auto& stmt : body) {
                stmt->evaluate(scope, output);
            }
        }
        return {};
    }

    void dump(std::ostream& out, int indent = 0) const override {
        printIndent(out, indent);
        out << "ForNode(" << var_name << ")\n";
        printIndent(out, indent + 1); out << "From:\n";
        from_expr->dump(out, indent + 2);
        printIndent(out, indent + 1); out << "To:\n";
        to_expr->dump(out, indent + 2);
        printIndent(out, indent + 1); out << "Step:\n";
        step_expr->dump(out, indent + 2);
        printIndent(out, indent + 1); out << "Body:\n";
        for (const auto& stmt : body) {
            stmt->dump(out, indent + 2);
        }
    }

private:
    std::string var_name;
    std::unique_ptr<ExpressionNode> from_expr;
    std::unique_ptr<ExpressionNode> to_expr;
    std::unique_ptr<ExpressionNode> step_expr;
    std::vector<std::unique_ptr<ExpressionNode>> body;
};

struct FunctionValue {
    std::vector<std::string> param_names;
    std::vector<std::unique_ptr<ExpressionNode>> body;

    FunctionValue(std::vector<std::string> params,
                  std::vector<std::unique_ptr<ExpressionNode>> body_stmts)
        : param_names(std::move(params)), body(std::move(body_stmts)) {}

    virtual ~FunctionValue() = default;

    virtual std::any call(const std::vector<std::any>& args, Scope& parent_scope, std::ostream& output) {
        if (args.size() != param_names.size()) {
            throw std::runtime_error("Incorrect number of arguments.");
        }

        Scope local_scope;
        for (size_t i = 0; i < args.size(); ++i) {
            local_scope[param_names[i]] = args[i];
        }

        std::any result;
        for (const auto& stmt : body) {
            result = stmt->evaluate(local_scope, output);
        }

        return result;
    }
};

class FunctionDefNode : public ExpressionNode {
public:
    std::vector<std::string> param_names;
    std::vector<std::unique_ptr<ExpressionNode>> body;

    FunctionDefNode(std::vector<std::string> params, std::vector<std::unique_ptr<ExpressionNode>> body_stmts)
        : param_names(std::move(params)), body(std::move(body_stmts)) {}

    std::any evaluate(Scope& scope, std::ostream& output) override {
        return std::make_shared<FunctionValue>(
            param_names, std::move(body)
        );
    }

    void dump(std::ostream& out, int indent = 0) const override {
        out << std::string(indent, ' ') << "FunctionDefNode\n";
        out << std::string(indent + 2, ' ') << "Parameters:";
        for (const auto& param : param_names) out << " " << param;
        out << "\n" << std::string(indent + 2, ' ') << "Body:\n";
        for (const auto& stmt : body) stmt->dump(out, indent + 4);
    }
};

class FunctionCallNode : public ExpressionNode {
public:
    std::unique_ptr<ExpressionNode> callee;
    std::vector<std::unique_ptr<ExpressionNode>> arguments;

    FunctionCallNode(std::unique_ptr<ExpressionNode> callee_expr, std::vector<std::unique_ptr<ExpressionNode>> args)
        : callee(std::move(callee_expr)), arguments(std::move(args)) {}

    std::any evaluate(Scope& scope, std::ostream& output) {
        std::any callee_val = callee->evaluate(scope, output);
        if (callee_val.type() == typeid(std::shared_ptr<FunctionValue>)) {
            auto func = std::any_cast<std::shared_ptr<FunctionValue>>(callee_val);
            std::vector<std::any> evaluated_args;
            for (auto& arg : arguments) {
                evaluated_args.push_back(arg->evaluate(scope, output));
            }
            return func->call(evaluated_args, scope, output);
        }
        throw std::runtime_error("Attempting to call a non-function.");
    }



    void dump(std::ostream& out, int indent = 0) const override {
        out << std::string(indent, ' ') << "FunctionCallNode\n";
        out << std::string(indent + 2, ' ') << "Callee:\n";
        callee->dump(out, indent + 4);
        out << std::string(indent + 2, ' ') << "Arguments:\n";
        for (const auto& arg : arguments) {
            arg->dump(out, indent + 4);
        }
    }
};

class ReturnNode : public ExpressionNode {
public:
    std::unique_ptr<ExpressionNode> expr;

    explicit ReturnNode(std::unique_ptr<ExpressionNode> e)
        : expr(std::move(e)) {}

    std::any evaluate(Scope& scope, std::ostream& output) override {
        return expr->evaluate(scope, output);
    }

    void dump(std::ostream& out, int indent = 0) const override {
        out << std::string(indent, ' ') << "ReturnNode\n";
        expr->dump(out, indent + 2);
    }
};


class BooleanNode : public ExpressionNode {
public:
    bool value;

    explicit BooleanNode(const Token& tok) {
        value = (tok.type == TokenType::True);
    }

    std::any evaluate(Scope& scope, std::ostream& output) override {
        return value;
    }

    void dump(std::ostream& out, int indent = 0) const override {
        out << std::string(indent, ' ') << "BooleanNode(" << (value ? "true" : "false") << ")\n";
    }
};


struct NativeFunctionValue : public FunctionValue {
    std::function<std::any(const std::vector<std::any>&)> native_func;
    size_t expected_args;

    NativeFunctionValue(std::function<std::any(const std::vector<std::any>&)> f, size_t args)
        : FunctionValue({}, {}), native_func(std::move(f)), expected_args(args) {}

    std::any call(const std::vector<std::any>& args, Scope&, std::ostream&) override {
        if (args.size() != expected_args) {
            throw std::runtime_error("Incorrect number of arguments.");
        }
        return native_func(args);
    }
};













