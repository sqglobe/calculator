add_library(calculation STATIC
  parser.cpp
)

target_sources(calculation
  PUBLIC
   FILE_SET HEADERS
   BASE_DIRS 
     include
   FILES
      include/parser.hpp
)
