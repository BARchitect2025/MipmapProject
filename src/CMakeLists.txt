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
    resource.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    thirdparty
)

if(MINGW)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        WIN32_EXECUTABLE $<CONFIG:Release>
    )
endif()

if(UNIX)
    set(APP_RPATH "$ORIGIN")
endif()

if(DEFINED APP_RPATH)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        BUILD_WITH_INSTALL_RPATH ON
        INSTALL_RPATH "${APP_RPATH}"
    )
endif()

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/LICENSE"
        "${CMAKE_SOURCE_DIR}/ASSETS_LICENSE.txt"
        "${CMAKE_SOURCE_DIR}/THIRD_PARTY_LICENSES.txt"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/resources"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/resources"
)