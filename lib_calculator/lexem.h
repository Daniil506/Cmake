// Copyright 2026 Daniil506

#ifndef LIB_CALCULATOR_LEXEM_H_
#define LIB_CALCULATOR_LEXEM_H_

#include <cstddef>
#include <string>

enum TypeLexem {
    Constant,
    Variable,
    OpenBrecket,
    ClosedBrecket,
    Function,
    Operator,
    UnOperator
};

struct Lexem {
    std::string name;
    TypeLexem type;
    double value;
    int priority;
    double (*function)(double);
    std::size_t position;

    Lexem();
    Lexem(const std::string& lexem_name, TypeLexem lexem_type,
          double lexem_value = 0.0, int lexem_priority = -1,
          double (*lexem_function)(double) = nullptr,
          std::size_t lexem_position = 0);
};

#endif  // LIB_CALCULATOR_LEXEM_H_
