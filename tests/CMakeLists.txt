add_executable(camera_factory_test test_camera.cpp)
target_include_directories(camera_factory_test PRIVATE "${PROJECT_SOURCE_DIR}/src")
target_link_libraries(camera_factory_test PRIVATE ${OpenCV_LIBS})

if(ENABLE_TOUPCAM)
    target_compile_definitions(camera_factory_test PRIVATE ENABLE_TOUPCAM)
    target_link_libraries(camera_factory_test PRIVATE ToupCam spdlog::spdlog)
endif()

add_test(NAME camera_factory COMMAND camera_factory_test)
