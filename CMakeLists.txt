cmake_minimum_required(VERSION 3.10)

# 项目名称
project(GPRParser)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 设置构建类型为 Debug（包含调试信息）
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# 添加调试信息和编译选项
if(CMAKE_BUILD_TYPE MATCHES Debug)
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g -O0")
    message(STATUS "Debug mode enabled with debug symbols")
endif()

# 包含头文件目录
include_directories(${CMAKE_SOURCE_DIR}/include)

# 收集所有源文件
set(SOURCES
    src/main.cpp
    src/GPRParser.cpp
)

# 添加可执行文件
add_executable(${PROJECT_NAME} ${SOURCES})

# 如果使用 MinGW，可以添加以下配置
if(MINGW)
    message(STATUS "Using MinGW compiler")
    # 确保支持UTF-8编码
    target_compile_options(${PROJECT_NAME} PRIVATE -fexec-charset=UTF-8)
endif()

