# CMake generated Testfile for 
# Source directory: E:/Вуз/программирование/github/Algorithms-and-Data-Structures/tests
# Build directory: E:/Вуз/программирование/github/Algorithms-and-Data-Structures/lib_stack_on_mass/tests
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
if(CTEST_CONFIGURATION_TYPE MATCHES "^([Dd][Ee][Bb][Uu][Gg])$")
  add_test(AllTests "E:/Вуз/программирование/github/Algorithms-and-Data-Structures/lib_stack_on_mass/tests/Debug/AllTests.exe")
  set_tests_properties(AllTests PROPERTIES  _BACKTRACE_TRIPLES "E:/Вуз/программирование/github/Algorithms-and-Data-Structures/tests/CMakeLists.txt;3;add_test;E:/Вуз/программирование/github/Algorithms-and-Data-Structures/tests/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Rr][Ee][Ll][Ee][Aa][Ss][Ee])$")
  add_test(AllTests "E:/Вуз/программирование/github/Algorithms-and-Data-Structures/lib_stack_on_mass/tests/Release/AllTests.exe")
  set_tests_properties(AllTests PROPERTIES  _BACKTRACE_TRIPLES "E:/Вуз/программирование/github/Algorithms-and-Data-Structures/tests/CMakeLists.txt;3;add_test;E:/Вуз/программирование/github/Algorithms-and-Data-Structures/tests/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Mm][Ii][Nn][Ss][Ii][Zz][Ee][Rr][Ee][Ll])$")
  add_test(AllTests "E:/Вуз/программирование/github/Algorithms-and-Data-Structures/lib_stack_on_mass/tests/MinSizeRel/AllTests.exe")
  set_tests_properties(AllTests PROPERTIES  _BACKTRACE_TRIPLES "E:/Вуз/программирование/github/Algorithms-and-Data-Structures/tests/CMakeLists.txt;3;add_test;E:/Вуз/программирование/github/Algorithms-and-Data-Structures/tests/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Rr][Ee][Ll][Ww][Ii][Tt][Hh][Dd][Ee][Bb][Ii][Nn][Ff][Oo])$")
  add_test(AllTests "E:/Вуз/программирование/github/Algorithms-and-Data-Structures/lib_stack_on_mass/tests/RelWithDebInfo/AllTests.exe")
  set_tests_properties(AllTests PROPERTIES  _BACKTRACE_TRIPLES "E:/Вуз/программирование/github/Algorithms-and-Data-Structures/tests/CMakeLists.txt;3;add_test;E:/Вуз/программирование/github/Algorithms-and-Data-Structures/tests/CMakeLists.txt;0;")
else()
  add_test(AllTests NOT_AVAILABLE)
endif()
