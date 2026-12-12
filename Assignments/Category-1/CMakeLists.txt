# "ON" = build Option 1, "OFF" = build Option 2.
option(BUILD_CATEGORY_1_OPTION_1 "Build Assignment-Category 1 Option 1 (Standard)" ON)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fsanitize=address")

add_executable(Category-1
    
    
    main.cpp
)

# Conditionally add the correct source file
if(BUILD_CATEGORY_1_OPTION_1)
    # If ON, add option1.cpp and define 'ASSIGNMENT_OPTION=1' for C++
    target_sources(Category-1
      PRIVATE
        "Option-1/app.cpp"
        "Option-1/app.h"
        "Option-1/vt100.cpp"
        "Option-1/VT100.h"
        "Option-1/TAction.h"
        "Option-1/TStringSearch.h"
        "Option-1/commands.cpp"
        "Option-1/TextEditor.hpp"
    )
    target_compile_definitions(Category-1 PRIVATE CMAKE_CURRENT_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
    target_compile_definitions(Category-1 PRIVATE "CATEGORY_1_OPTION=1")
else()
    # If OFF, add option2.cpp and define 'ASSIGNMENT_OPTION=2' for C++
    target_sources(Category-1
      PRIVATE
        "Option-2/app.cpp" 
        "Option-2/app.h"
    )
    target_compile_definitions(Category-1 PRIVATE "CATEGORY_1_OPTION=2")
endif()

target_link_libraries(Category-1 PRIVATE StructureReader)
target_link_libraries(Category-1 PUBLIC DebugUtils)


add_custom_command(TARGET Category-1 POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E echo "Category-1 post-build step, add any additional commands here if needed..."
)
