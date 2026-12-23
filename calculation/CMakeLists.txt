add_library(calculation STATIC
  src/parser.cpp
)

target_sources(calculation
  PUBLIC
   FILE_SET HEADERS
   BASE_DIRS 
     src/include
   FILES
      src/include/parser.hpp
)