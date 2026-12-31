add_subdirectory(SDL EXCLUDE_FROM_ALL)

add_subdirectory(sdl_mixer EXCLUDE_FROM_ALL)

set(GLM_BUILD_TESTS OFF CACHE BOOL "" FORCE)
add_subdirectory(glm EXCLUDE_FROM_ALL)

add_subdirectory(glaze EXCLUDE_FROM_ALL)

add_library(thirdparty INTERFACE)
target_link_libraries(thirdparty INTERFACE
    SDL3::SDL3
    SDL3_mixer::SDL3_mixer
    glm::glm
    glaze::glaze
)
