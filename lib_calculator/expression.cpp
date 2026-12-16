// Copyright 2026 Daniil506

#include "lib_calculator/expression.h"

#include <cmath>
#include <cstddef>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "lib_stack/stack.h"

Expression::Expression() : _source(), _lexems(), _rpn(), _variables(),
                           _variable_set() {}

Expression::Expression(const std::string& expression) : Expression() {
    set_expression(expression);
}

void Expression::set_expression(const std::string& expression) {
    Parser parser;
    List<Lexem> new_lexems = parser.parse(expression);
    List<Lexem> new_rpn = parser.to_rpn(new_lexems, expression);
    std::vector<std::pair<std::string, double>> new_variables;
    std::vector<bool> new_variable_set;

    for (List<Lexem>::Iterator it = new_lexems.begin();
         it != new_lexems.end(); ++it) {
        const Lexem& lexem = *it;
        if (lexem.type != Variable) {
            continue;
        }

        bool already_added = false;
        for (std::size_t index = 0; index < new_variables.size(); ++index) {
            if (new_variables[index].first == lexem.name) {
                already_added = true;
                break;
            }
        }

        if (!already_added) {
            std::size_t insert_index = 0;
            while (insert_index < new_variables.size() &&
                   new_variables[insert_index].first < lexem.name) {
                ++insert_index;
            }
            new_variables.insert(
                new_variables.begin() + insert_index,
                std::make_pair(lexem.name, 0.0));
            new_variable_set.insert(new_variable_set.begin() + insert_index,
                                    false);
        }
    }

    _source = expression;
    _lexems = new_lexems;
    _rpn = new_rpn;
    _variables = new_variables;
    _variable_set = new_variable_set;
}

void Expression::set_variable(const std::string& name, double value) {
    if (!std::isfinite(value)) {
        throw std::invalid_argument("Variable value must be finite");
    }

    for (std::size_t index = 0; index < _variables.size(); ++index) {
        if (_variables[index].first == name) {
            _variables[index].second = value;
            _variable_set[index] = true;
            return;
        }
    }

    throw std::out_of_range("Variable '" + name +
                            "' is not used in expression");
}

bool Expression::is_variable_set(const std::string& name) const {
    for (std::size_t index = 0; index < _variables.size(); ++index) {
        if (_variables[index].first == name) {
            return _variable_set[index];
        }
    }
    return false;
}

double Expression::evaluate() const {
    if (_rpn.is_empty()) {
        throw std::logic_error("Expression has not been set");
    }

    StackOnMass<double> values(_rpn.size() + 1);
    List<Lexem> rpn_copy = _rpn;

    for (List<Lexem>::Iterator it = rpn_copy.begin(); it != rpn_copy.end();
         ++it) {
        const Lexem& lexem = *it;

        if (lexem.type == Constant) {
            values.push(lexem.value);
            continue;
        }

        if (lexem.type == Variable) {
            bool found = false;
            for (std::size_t index = 0; index < _variables.size(); ++index) {
                if (_variables[index].first == lexem.name) {
                    if (!_variable_set[index]) {
                        throw std::runtime_error("Variable '" + lexem.name +
                                                 "' has not been assigned");
                    }
                    values.push(_variables[index].second);
                    found = true;
                    break;
                }
            }
            if (!found) {
                throw std::logic_error(
                    "Variable is missing from variable list");
            }
            continue;
        }

        if (lexem.type == Function) {
            if (values.is_empty()) {
                throw std::logic_error("Function has no argument");
            }
            if (lexem.function == nullptr) {
                throw std::logic_error("Function is not defined");
            }
            values.push(lexem.function(values.pop()));
            continue;
        }

        if (lexem.type == UnOperator) {
            if (values.is_empty()) {
                throw std::logic_error("Unary operator has no operand");
            }
            values.push(-values.pop());
            continue;
        }

        if (lexem.type == Operator) {
            if (values.get_top() < 1) {
                throw std::logic_error("Binary operator has too few operands");
            }

            const double right = values.pop();
            const double left = values.pop();
            double result = 0.0;

            if (lexem.name == "+") {
                result = left + right;
            } else if (lexem.name == "-") {
                result = left - right;
            } else if (lexem.name == "*") {
                result = left * right;
            } else if (lexem.name == "/") {
                if (right == 0.0) {
                    throw std::domain_error("Division by zero");
                }
                result = left / right;
            } else if (lexem.name == "^") {
                result = std::pow(left, right);
            } else {
                throw std::logic_error("Unknown operator '" + lexem.name + "'");
            }

            if (!std::isfinite(result)) {
                throw std::domain_error("Operation result is not finite");
            }
            values.push(result);
        }
    }

    if (values.get_top() != 0) {
        throw std::logic_error("Invalid reverse Polish notation");
    }

    const double result = values.pop();
    if (!std::isfinite(result)) {
        throw std::domain_error("Expression result is not finite");
    }
    return result;
}

const std::string& Expression::source() const noexcept {
    return _source;
}

const std::vector<std::pair<std::string, double>>&
Expression::variables() const noexcept {
    return _variables;
}

std::string Expression::rpn_string() const {
    std::ostringstream result;
    List<Lexem> rpn_copy = _rpn;
    bool first = true;

    for (List<Lexem>::Iterator it = rpn_copy.begin(); it != rpn_copy.end();
         ++it) {
        if (!first) {
            result << ' ';
        }
        result << (*it).name;
        first = false;
    }

    return result.str();
}
