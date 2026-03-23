
project ( gpx_reader )
set ( CMAKE_INCLUDE_CURRENT_DIR ON )

add_executable( ${PROJECT_NAME}
  main.cpp
  date_time.cpp date_time.hpp
)

target_link_libraries( ${PROJECT_NAME} LINK_PUBLIC
  pugixml::pugixml
  ${Boost_LIBRARIES}
)
