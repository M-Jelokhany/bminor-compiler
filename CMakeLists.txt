
cmake_minimum_required(VERSION 3.16)

project(BMinorCompiler LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(BMinorCompiler
    main.cpp
    src/SourceCursor.cpp
    src/Lexer.cpp
    src/AST.cpp
    src/Parser.cpp
    src/SymbolTable.cpp
    src/SyntaxHighlighter.cpp
)

target_include_directories(BMinorCompiler PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

add_executable(LexerTests
        tests/lexer_tests.cpp
        src/SourceCursor.cpp
        src/Lexer.cpp
)

target_include_directories(LexerTests PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

add_executable(SymbolTableTests
        tests/symbol_table_tests.cpp
        src/SymbolTable.cpp
)

target_include_directories(SymbolTableTests PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

enable_testing()

add_test(NAME LexerTests COMMAND LexerTests)
add_test(NAME SymbolTableTests COMMAND SymbolTableTests)