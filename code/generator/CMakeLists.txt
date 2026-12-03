file(GLOB_RECURSE GENERATOR_SOURCES CONFIGURE_DEPENDS "*.cpp")
add_library(generator STATIC ${GENERATOR_SOURCES})
target_link_libraries(generator PUBLIC core PRIVATE project_compilation_options)
