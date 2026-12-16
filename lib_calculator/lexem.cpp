// Copyright 2026 Daniil506

#include "lib_calculator/lexem.h"

#include <string>

Lexem::Lexem()
    : name(),
      type(Constant),
      value(0.0),
      priority(-1),
      function(nullptr),
      position(0) {}

Lexem::Lexem(const std::string& lexem_name, TypeLexem lexem_type,
             double lexem_value, int lexem_priority,
             double (*lexem_function)(double), std::size_t lexem_position)
    : name(lexem_name),
      type(lexem_type),
      value(lexem_value),
      priority(lexem_priority),
      function(lexem_function),
      position(lexem_position) {}
