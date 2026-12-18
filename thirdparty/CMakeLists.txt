add_subdirectory(SDL)

set(SDLSHADERCROSS_VENDORED ON CACHE BOOL "" FORCE)
set(SDLSHADERCROSS_CLI OFF CACHE BOOL "" FORCE)
add_subdirectory(SDL_shadercross)

add_library(thirdparty INTERFACE)
target_link_libraries(thirdparty INTERFACE SDL3::SDL3)
target_link_libraries(thirdparty INTERFACE SDL3_shadercross::SDL3_shadercross)
