#include "lexer.h"
#include "token_rules.h"

Lexer::Lexer(std::istream& input_stream)
    : input(input_stream) {}


std::vector<Token> Lexer::MakeTokens() {
    std::vector<Token> tokens;
    std::string line;

    while (std::getline(input, line)) {
        cur_pos = 0;
        cur_line++;

        while (cur_pos < line.size()){
            while (cur_pos < line.size() && std::isspace(static_cast<unsigned char>(line[cur_pos]))) {
                cur_pos++;
            }
            if (cur_pos >= line.size() || line.substr(cur_pos, 2) == "//") {
                break;
            }

            std::string str = line.substr(cur_pos);
            std::optional<Token> best_token;
            size_t best_len = 0;
            int best_priority = -10;

            for (const TokenRules& rule: token_rules) {
                size_t match_len = 0;
                std::visit([&](auto&& matcher) {
                       using T = std::decay_t<decltype(matcher)>;

                       if constexpr (std::is_same_v<T, char>) {
                           if (!str.empty() && str[0] == matcher) {
                               match_len = 1;
                           }
                       } else if constexpr (std::is_same_v<T, std::string>) {
                           //std::cerr << "Trying to match string: \"" << matcher << "\"\n";
                           //std::cerr << "Current input: \"" << str << "\"\n";
                           if (str.size() >= matcher.size() && str.substr(0, matcher.size()) == matcher) {
                               //std::cerr << "Current token string: \"" << str.substr(0, matcher.size()) << " " << best_priority << " "<< "\n";
                               match_len = matcher.size();
                           }
                       } else if constexpr (std::is_same_v<T, std::regex>) {
                           std::match_results<std::string::const_iterator> match;
                           const std::string::const_iterator begin = str.begin();
                           const std::string::const_iterator end = str.end();
                           if (std::regex_search(begin, end, match, matcher, std::regex_constants::match_continuous)) {
                               match_len = match.length();
                               //std::cerr << "Current token regex: \"" << str.substr(0, match_len) << best_priority << " " <<  "\"\n";

                           }
                       }

                   }, rule.matcher);

                if (match_len > 0 && (rule.priority > best_priority || (rule.priority == best_priority && match_len > best_len))) {
                    best_token = Token{rule.type, std::string(str.substr(0, match_len)), cur_pos, cur_line};
                    best_priority = rule.priority;
                    best_len = match_len;
                    //std::cerr << "Current token: \"" << str.substr(0, match_len) << "\"\n";
                    //std::cerr << "Matched: \"" << str.substr(0, match_len) << "\" with priority=" << rule.priority << ", type=" << static_cast<int>(rule.type) << "\n";

                }
            }

            if (!best_token.has_value()) {
                // std::cerr << "[Lexer Debug] Line " << cur_line << ", Pos " << cur_pos << "\n";
                // std::cerr << "Remaining input: \"" << line.substr(cur_pos) << "\"\n";
                throw std::runtime_error("Unknown token at line " + std::to_string(cur_line) + ", pos " + std::to_string(cur_pos));
            }

            if (best_token->type == TokenType::String) {
                const std::string& raw = best_token->text;
                std::string parsed;

                if (raw.size() >= 2 && raw.front() == '"' && raw.back() == '"') {
                    for (size_t i = 1; i + 1 < raw.size(); ++i) {
                        if (raw[i] == '\\') {
                            ++i;
                            if (i >= raw.size() - 1) {
                                break;
                            }
                            switch (raw[i]) {
                                case 'n': parsed += '\n';
                                break;
                                case 't': parsed += '\t';
                                break;
                                case 'r': parsed += '\r';
                                break;
                                case '\\': parsed += '\\';
                                break;
                                case '"': parsed += '"';
                                break;
                                default: parsed += raw[i];
                                break;
                            }
                        } else {
                            parsed += raw[i];
                        }
                    }
                    best_token->text = parsed;
                } else {
                    throw std::runtime_error("Invalid string literal at line " + std::to_string(cur_line));
                }
            }
            tokens.push_back(*best_token);
            cur_pos += best_len;
        }
    }
    tokens.push_back({TokenType::EoF, "", cur_pos});
    return tokens;
}