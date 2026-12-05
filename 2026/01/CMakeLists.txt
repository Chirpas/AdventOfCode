add_executable(01)
target_sources(01
  PRIVATE
    src/main.cpp
)

set_target_properties(01 PROPERTIES
    OUTPUT_NAME "program"
)

#add_custom_command(
#    TARGET 01 POST_BUILD
#    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
#        "${CMAKE_CURRENT_SOURCE_DIR}/data"
#        "$<TARGET_FILE_DIR:01>/data"
#    COMMENT "Copying data folder to output directory"
#)