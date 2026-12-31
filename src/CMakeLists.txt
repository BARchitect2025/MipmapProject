add_executable(${PROJECT_NAME}
    main.cpp
    gl.c
    shader.cpp
    texture.cpp
    collisions.cpp
    renderer.cpp
    camera.cpp
    level.cpp
    font.cpp
    animation.cpp
    tilemap.cpp
    pickups.cpp
    engine.cpp
    audio.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    thirdparty
)

if(UNIX)
    set(APP_RPATH "$ORIGIN")
endif()

if(DEFINED APP_RPATH)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        BUILD_WITH_INSTALL_RPATH ON
        INSTALL_RPATH "${APP_RPATH}"
    )
endif()
