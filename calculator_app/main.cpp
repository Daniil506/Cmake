// Copyright 2026 Daniil506

#ifdef _WIN32
#include <windows.h>
#endif

#include <cmath>
#include <cstddef>
#include <exception>
#include <iostream>
#include <string>
#include <vector>

#include "lib_calculator/expression.h"

namespace {

const char* kDefaultExpression = "x_1 * sin(y + 7) + y * (-abs(x_2 - 17) + 23)";

bool read_number(const std::string& text, double* value) {
    try {
        std::size_t processed = 0;
        const double parsed = std::stod(text, &processed);
        if (processed != text.size() || !std::isfinite(parsed)) {
            return false;
        }
        *value = parsed;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

void print_expression(const Expression& expression) {
    std::cout << "\nТекущее выражение: "
              << expression.source() << '\n';
    std::cout << "Переменные и значения: ";

    const std::vector<std::pair<std::string, double>>& variables =
        expression.variables();
    if (variables.empty()) {
        std::cout << "нет";
    }

    for (std::size_t index = 0; index < variables.size(); ++index) {
        if (index != 0) {
            std::cout << ", ";
        }
        std::cout << variables[index].first << " = ";
        if (expression.is_variable_set(variables[index].first)) {
            std::cout << variables[index].second;
        } else {
            std::cout << '?';
        }
    }
    std::cout << "\n\n";
}

void set_variables(Expression* expression) {
    const std::vector<std::pair<std::string, double>>& variables =
        expression->variables();

    if (variables.empty()) {
        std::cout << "В выражении нет переменных.\n";
        return;
    }

    for (std::size_t index = 0; index < variables.size(); ++index) {
        while (true) {
            std::cout << variables[index].first << " = ";
            std::string input;
            if (!std::getline(std::cin, input)) {
                return;
            }

            double value = 0.0;
            if (!read_number(input, &value)) {
                std::cout << "Введите корректное "
                             "вещественное число.\n";
                continue;
            }

            expression->set_variable(variables[index].first, value);
            break;
        }
    }
}

}  // namespace

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif

    Expression expression(kDefaultExpression);
    bool running = true;

    while (running) {
        print_expression(expression);
        std::cout << "Меню:\n";
        std::cout << "1. Создать новое выражение\n";
        std::cout << "2. Задать переменные\n";
        std::cout << "3. Вычислить выражение\n";
        std::cout << "0. Выход\n";
        std::cout << "Ваш выбор: ";

        std::string choice;
        if (!std::getline(std::cin, choice)) {
            break;
        }

        if (choice == "1") {
            std::cout << "Введите выражение: ";
            std::string source;
            if (!std::getline(std::cin, source)) {
                break;
            }
            try {
                expression.set_expression(source);
                std::cout << "Выражение успешно "
                             "создано.\n";
            } catch (const std::exception& error) {
                std::cout << error.what() << '\n';
            }
        } else if (choice == "2") {
            set_variables(&expression);
        } else if (choice == "3") {
            try {
                std::cout << "Результат: "
                          << expression.evaluate() << '\n';
            } catch (const std::exception& error) {
                std::cout << "Ошибка вычисления: "
                          << error.what() << '\n';
            }
        } else if (choice == "0") {
            running = false;
        } else {
            std::cout << "Неизвестный пункт меню.\n";
        }
    }

    return 0;
}
