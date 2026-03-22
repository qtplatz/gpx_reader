cmake_minimum_required ( VERSION 3.18.2 )
cmake_policy( SET CMP0167 NEW )

project ( gpx_reader_project )

set ( CMAKE_CXX_STANDARD 20 )
set ( CMAKE_EXPORT_COMPILE_COMMANDS ON )
set ( CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin" )

find_package( Boost 1.85 REQUIRED COMPONENTS
  atomic
  chrono
  container
  date_time
  iostreams
  json
  program_options
  regex
  random
  serialization
  system
  thread
  timer
)

if ( Boost_FOUND )
  include_directories( "${Boost_INCLUDE_DIRS}" )
endif()

find_package( pugixml REQUIRED )

message( STATUS "Boost_VERSION : ${Boost_MAJOR_VERSION}.${Boost_MINOR_VERSION}.${Boost_SUBMINOR_VERSION}" )
message( STATUS "Boost_INCLUDE_DIRS : ${Boost_INCLUDE_DIRS}" )

message( STATUS "PUGIXML ${pugixml_FOUND}" )
get_target_property(PUGI_INC pugixml::pugixml INTERFACE_INCLUDE_DIRECTORIES)

message( STATUS "PUGIXML ${PUGI_INC}" )

add_subdirectory( src )
