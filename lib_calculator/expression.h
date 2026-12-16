// Copyright 2026 Daniil506

#ifndef LIB_CALCULATOR_EXPRESSION_H_
#define LIB_CALCULATOR_EXPRESSION_H_

#include "lib_calculator/parser.h"

#include <string>
#include <utility>
#include <vector>

class Expression {
    std::string _source;
    List<Lexem> _lexems;
    List<Lexem> _rpn;
    std::vector<std::pair<std::string, double>> _variables;
    std::vector<bool> _variable_set;

 public:
    Expression();
    explicit Expression(const std::string& expression);

    void set_expression(const std::string& expression);
    void set_variable(const std::string& name, double value);
    bool is_variable_set(const std::string& name) const;
    double evaluate() const;

    const std::string& source() const noexcept;
    const std::vector<std::pair<std::string, double>>& variables()
        const noexcept;
    std::string rpn_string() const;
};

#endif  // LIB_CALCULATOR_EXPRESSION_H_
