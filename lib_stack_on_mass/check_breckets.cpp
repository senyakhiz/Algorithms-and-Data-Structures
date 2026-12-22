// Copyright 2026 Ksenia Kh

#include "../lib_stack_on_mass/check_breckets.h"
#include "../lib_stack_on_mass/stack_on_mass.h"

#include <string>

bool check_brackets(const std::string& expression) {
    size_t max_size;
    if (expression.empty()) {
        max_size = 1;
    }
    else {
        max_size = expression.length();
    }
    TStackOnMass<char> st(max_size);

    for (char c : expression) {
        if (c == '(' || c == '[' || c == '{') {
            st.push(c);
        }
        else if (c == ')' || c == ']' || c == '}') {
            if (st.is_empty()) {
                return false;
            }
            char top_char = st.pop();
            if ((c == ')' && top_char != '(') ||
                (c == ']' && top_char != '[') ||
                (c == '}' && top_char != '{')) {
                return false;
            }
        }
    }
    return st.is_empty();
}
