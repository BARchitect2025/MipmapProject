add_subdirectory(SDL)

set(GLM_BUILD_TESTS OFF CACHE BOOL "" FORCE)
add_subdirectory(glm)

add_subdirectory(glaze)

add_library(thirdparty INTERFACE)
target_link_libraries(thirdparty INTERFACE
    SDL3::SDL3
    glm::glm
    glaze::glaze
)
