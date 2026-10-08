set(PROJECT_SOURCES
    src/main.cpp

    src/peg_base.cpp
    src/peg_composite_operator.cpp
    src/peg_context.cpp
    src/peg_res_handler.cpp
    src/peg_terminal.cpp
    src/peg_unary_wrapper.cpp
)
source_group("Source Files"    FILES        ${PROJECT_SOURCES})

set(PROJECT_HEADERS
    src/peg_base.h
    src/peg_composite_operator.h
    src/peg_context.h
    src/peg_res_handler.h
    src/peg_terminal.h
    src/peg_unary_wrapper.h
)
source_group("Header Files"    FILES        ${PROJECT_HEADERS})
