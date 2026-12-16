// Copyright 2026 Daniil506

#include "lib_calculator/parser.h"

#include "lib_calculator/math_functions.h"
#include "lib_stack/stack.h"

#include <cctype>
#include <cmath>
#include <cstddef>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

enum class IdentifierState {
    Letters,
    DigitsAfterLetter,
    UnderscoreAfterX,
    DigitsAfterUnderscore
};

bool is_letter(char symbol) {
    return (symbol >= 'a' && symbol <= 'z') ||
           (symbol >= 'A' && symbol <= 'Z');
}

bool is_digit(char symbol) {
    return symbol >= '0' && symbol <= '9';
}

void throw_parser_error(const std::string& expression, std::size_t position,
                        const std::string& description,
                        const std::string& function_name) {
    std::ostringstream message;
    message << "Input expression: " << expression << '\n';
    message << std::string(18 + position, ' ') << "^\n";
    message << "Error in function '" << function_name << "' at "
            << position + 1 << " symbol: " << description;
    throw std::invalid_argument(message.str());
}

Lexem make_function(const std::string& name, std::size_t position) {
    if (name == "sin") {
        return Lexem(name, Function, 0.0, 5, my_sin, position);
    }
    if (name == "cos") {
        return Lexem(name, Function, 0.0, 5, my_cos, position);
    }
    if (name == "tg") {
        return Lexem(name, Function, 0.0, 5, my_tg, position);
    }
    if (name == "ctg") {
        return Lexem(name, Function, 0.0, 5, my_ctg, position);
    }
    if (name == "abs") {
        return Lexem(name, Function, 0.0, 5, my_abs, position);
    }
    throw std::invalid_argument("Unknown function");
}

bool is_operator_type(TypeLexem type) {
    return type == Operator || type == UnOperator;
}

bool is_right_associative(const Lexem& lexem) {
    return lexem.name == "^" || lexem.type == UnOperator;
}

}  // namespace

List<Lexem> Parser::parse(const std::string& expression) const {
    List<Lexem> lexems;
    std::size_t position = 0;

    while (position < expression.size()) {
        const char symbol = expression[position];
        if (std::isspace(static_cast<unsigned char>(symbol))) {
            ++position;
            continue;
        }

        if (is_digit(symbol)) {
            const std::size_t start = position;
            bool has_dot = false;
            bool has_fraction_digit = false;

            while (position < expression.size()) {
                const char current = expression[position];
                if (is_digit(current)) {
                    if (has_dot) {
                        has_fraction_digit = true;
                    }
                    ++position;
                } else if (current == '.') {
                    if (has_dot) {
                        throw_parser_error(expression, position,
                                           "number contains more than one dot",
                                           "Parser::parse()");
                    }
                    has_dot = true;
                    ++position;
                } else {
                    break;
                }
            }

            if (has_dot && !has_fraction_digit) {
                throw_parser_error(expression, position - 1,
                                   "fractional part is missing",
                                   "Parser::parse()");
            }

            const std::string number =
                expression.substr(start, position - start);
            double value = 0.0;
            try {
                value = std::stod(number);
            } catch (const std::invalid_argument&) {
                throw_parser_error(expression, start, "invalid number",
                                   "Parser::parse()");
            } catch (const std::out_of_range&) {
                throw_parser_error(expression, start,
                                   "number is outside the supported range",
                                   "Parser::parse()");
            }

            if (!std::isfinite(value)) {
                throw_parser_error(expression, start,
                                   "number is outside the supported range",
                                   "Parser::parse()");
            }
            lexems.push_back(
                Lexem(number, Constant, value, -1, nullptr, start));
            continue;
        }

        if (is_letter(symbol)) {
            const std::size_t start = position;
            std::string name;
            IdentifierState state = IdentifierState::Letters;

            while (position < expression.size()) {
                const char current = expression[position];
                if (is_letter(current) &&
                    state == IdentifierState::Letters) {
                    name += current;
                    ++position;
                } else if (is_digit(current)) {
                    if (state == IdentifierState::Letters) {
                        state = IdentifierState::DigitsAfterLetter;
                    } else if (state == IdentifierState::UnderscoreAfterX) {
                        state = IdentifierState::DigitsAfterUnderscore;
                    }
                    if (state == IdentifierState::DigitsAfterLetter ||
                        state == IdentifierState::DigitsAfterUnderscore) {
                        name += current;
                        ++position;
                    } else {
                        break;
                    }
                } else if (current == '_' && name == "x" &&
                           state == IdentifierState::Letters) {
                    state = IdentifierState::UnderscoreAfterX;
                    name += current;
                    ++position;
                } else {
                    break;
                }
            }

            if (name == "sin" || name == "cos" || name == "tg" ||
                name == "ctg" || name == "abs") {
                lexems.push_back(make_function(name, start));
            } else if (name.size() == 1 && name[0] >= 'a' &&
                       name[0] <= 'z') {
                lexems.push_back(
                    Lexem(name, Variable, 0.0, -1, nullptr, start));
            } else if (name == "x_1" || name == "x_2") {
                lexems.push_back(
                    Lexem(name, Variable, 0.0, -1, nullptr, start));
            } else {
                throw_parser_error(expression, start,
                                   "unknown function or invalid variable "
                                   "name '" + name + "'",
                                   "Parser::parse()");
            }
            continue;
        }

        if (symbol == '(') {
            lexems.push_back(
                Lexem("(", OpenBrecket, 0.0, -1, nullptr, position));
            ++position;
            continue;
        }

        if (symbol == ')') {
            lexems.push_back(
                Lexem(")", ClosedBrecket, 0.0, -1, nullptr, position));
            ++position;
            continue;
        }

        if (symbol == '+' || symbol == '-' || symbol == '*' ||
            symbol == '/' || symbol == '^') {
            int priority = 1;
            if (symbol == '*' || symbol == '/') {
                priority = 2;
            } else if (symbol == '^') {
                priority = 4;
            }
            lexems.push_back(Lexem(std::string(1, symbol), Operator, 0.0,
                                   priority, nullptr, position));
            ++position;
            continue;
        }

        throw_parser_error(expression, position,
                           std::string("invalid symbol '") + symbol + "'",
                           "Parser::parse()");
    }

    if (lexems.is_empty()) {
        throw_parser_error(expression, 0, "expression is empty",
                           "Parser::parse()");
    }

    return lexems;
}

List<Lexem> Parser::to_rpn(List<Lexem> lexems,
                          const std::string& expression) const {
    List<Lexem> output;
    StackOnMass<Lexem> operators(lexems.size() + 1);
    bool expect_operand = true;
    for (List<Lexem>::Iterator it = lexems.begin(); it != lexems.end();
         ++it) {
        Lexem current = *it;

        if (current.type == Constant || current.type == Variable) {
            if (!expect_operand) {
                throw_parser_error(expression, current.position,
                                   "operator is missing between operands",
                                   "Parser::to_rpn()");
            }
            output.push_back(current);
            expect_operand = false;
            continue;
        }

        if (current.type == Function) {
            if (!expect_operand) {
                throw_parser_error(expression, current.position,
                                   "operator is missing before function",
                                   "Parser::to_rpn()");
            }
            List<Lexem>::Iterator next = it;
            ++next;
            if (next == lexems.end() || (*next).type != OpenBrecket) {
                throw_parser_error(expression, current.position,
                                   "function must be followed by '('",
                                   "Parser::to_rpn()");
            }
            operators.push(current);
            continue;
        }

        if (current.type == OpenBrecket) {
            if (!expect_operand) {
                throw_parser_error(expression, current.position,
                                   "operator is missing before '('",
                                   "Parser::to_rpn()");
            }
            operators.push(current);
            expect_operand = true;
            continue;
        }

        if (current.type == ClosedBrecket) {
            if (expect_operand) {
                throw_parser_error(expression, current.position,
                                   "operand is missing before ')'",
                                   "Parser::to_rpn()");
            }

            bool found_open = false;
            while (!operators.is_empty()) {
                if (operators.top().type == OpenBrecket) {
                    operators.pop();
                    found_open = true;
                    break;
                }
                output.push_back(operators.pop());
            }

            if (!found_open) {
                throw_parser_error(expression, current.position,
                                   "closing bracket has no matching '('",
                                   "Parser::to_rpn()");
            }

            if (!operators.is_empty() &&
                operators.top().type == Function) {
                output.push_back(operators.pop());
            }
            expect_operand = false;
            continue;
        }

        if (current.type == Operator) {
            if (expect_operand) {
                if (current.name != "-") {
                    throw_parser_error(expression, current.position,
                                       "operator has no left operand",
                                       "Parser::to_rpn()");
                }
                current.type = UnOperator;
                current.name = "neg";
                current.priority = 3;
                operators.push(current);
                continue;
            }

            while (!operators.is_empty() &&
                   is_operator_type(operators.top().type)) {
                const Lexem& top_operator = operators.top();
                const bool should_pop = is_right_associative(current)
                    ? current.priority < top_operator.priority
                    : current.priority <= top_operator.priority;
                if (!should_pop) {
                    break;
                }
                output.push_back(operators.pop());
            }

            operators.push(current);
            expect_operand = true;
        }
    }

    if (expect_operand) {
        throw_parser_error(expression, expression.size(),
                           "expression ends with an operator or opening "
                           "bracket",
                           "Parser::to_rpn()");
    }

    while (!operators.is_empty()) {
        Lexem current = operators.pop();
        if (current.type == OpenBrecket) {
            throw_parser_error(expression, current.position,
                               "opening bracket has no matching ')'",
                               "Parser::to_rpn()");
        }
        if (current.type == Function) {
            throw_parser_error(expression, current.position,
                               "function call is incomplete",
                               "Parser::to_rpn()");
        }
        output.push_back(current);
    }

    return output;
}
