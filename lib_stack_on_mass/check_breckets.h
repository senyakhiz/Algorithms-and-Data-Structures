// Copyright 2026 Ksenia Kh

#ifndef LIB_STACK_ON_MASS_CHECK_BRECKETS_H_
#define LIB_STACK_ON_MASS_CHECK_BRECKETS_H_

#include <string>

bool check_brackets(const std::string& expression);

#endif  // LIB_STACK_ON_MASS_CHECK_BRECKETS_H_

template <class T>
bool TStackOnMass<T>::check_breckets(std::string expression) {
    size_t max_size;

    if (expression.length() > 0) {
        max_size = expression.length();
    }
    else {
        max_size = 1;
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
