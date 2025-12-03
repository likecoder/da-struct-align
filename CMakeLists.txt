cmake_minimum_required(VERSION 3.10)

# 项目名称
project(struct-align-analyzer)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 添加可执行文件
add_executable(struct-align
    src/main.cpp
    src/struct_align.cpp
)

# 包含头文件目录
target_include_directories(struct-align
    PRIVATE
        src
)

# 设置编译选项
if(MSVC)
    # Windows平台的编译选项
    target_compile_options(struct-align PRIVATE /W4 /WX)
else()
    # Linux/macOS平台的编译选项
    target_compile_options(struct-align PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

# 安装目标
install(TARGETS struct-align
    RUNTIME DESTINATION bin
)

# 添加测试（可选）
# enable_testing()
# add_subdirectory(tests)