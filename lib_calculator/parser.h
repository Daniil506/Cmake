// Copyright 2026 Daniil506

#ifndef LIB_CALCULATOR_PARSER_H_
#define LIB_CALCULATOR_PARSER_H_

#include "lib_calculator/lexem.h"
#include "lib_list/list.h"

#include <string>

class Parser {
 public:
    List<Lexem> parse(const std::string& expression) const;
    List<Lexem> to_rpn(List<Lexem> lexems,
                       const std::string& expression) const;
};

#endif  // LIB_CALCULATOR_PARSER_H_
