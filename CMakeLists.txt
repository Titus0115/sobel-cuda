cmake_minimum_required(VERSION 3.20)
project(sobel-cuda LANGUAGES CXX CUDA)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CUDA_STANDARD 17)
set(CMAKE_CUDA_STANDARD_REQUIRED ON)

find_package(CUDA REQUIRED)

include_directories(${CUDA_INCLUDE_DIRS})

add_executable(sobel-cuda
    main.cpp
    sobel.cu
)

set_target_properties(sobel-cuda PROPERTIES
    CUDA_SEPARABLE_COMPILATION ON
)

target_link_libraries(sobel-cuda PRIVATE
    ${CUDA_LIBRARIES}
)

if(UNIX)
    set(CMAKE_CUDA_FLAGS "${CMAKE_CUDA_FLAGS} -Xcompiler=-Wall -Xcompiler=-Wextra")
endif()

add_executable(generate_test_image
    generate_test_image.cpp
)

set_target_properties(generate_test_image PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)
