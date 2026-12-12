## AI生成相关基本语法

### 1 基础语法

| 语法模板 | 说明 | 示例 |
| --- | --- | --- |
| `# 内容` | 单行注释 | `# Add user sources` |
| `set(变量 值)` | 定义或修改变量 | `set(CMAKE_CXX_STANDARD 17)` |
| `${变量}` | 获取变量的值 | `${CMAKE_PROJECT_NAME}` |
| `unset(变量)` | 取消变量定义 | `unset(TEST_VAR)` |
| `message(类型 内容)` | 输出信息 | `message(STATUS "Build start")` |
| `list(APPEND 变量 元素)` | 向列表追加元素 | `list(APPEND SRC main.c)` |
| `include(文件路径)` | 读取并执行其他 CMake 文件 | `include(config.cmake)` |
| `option(变量 说明 默认值)` | 定义布尔配置选项 | `option(USE_RTOS "Enable RTOS" ON)` |

### 2 工程与编译配置

| 语法模板 | 说明 | 示例 |
| --- | --- | --- |
| `cmake_minimum_required(VERSION 版本)` | 指定最低 CMake 版本 | `cmake_minimum_required(VERSION 3.22)` |
| `project(项目名称)` | 定义项目 | `project(BaiFu)` |
| `enable_language(语言)` | 启用指定编程语言 | `enable_language(C CXX ASM)` |
| `set(CMAKE_C_STANDARD 版本)` | 设置 C 语言标准 | `set(CMAKE_C_STANDARD 11)` |
| `set(CMAKE_CXX_STANDARD 版本)` | 设置 C++ 语言标准 | `set(CMAKE_CXX_STANDARD 17)` |
| `set(CMAKE_CXX_STANDARD_REQUIRED ON)` | 强制满足指定的 C++ 标准要求 | `set(CMAKE_CXX_STANDARD_REQUIRED ON)` |
| `set(CMAKE_CXX_EXTENSIONS ON)` | 允许编译器扩展语法 | 使用 gnu++17 而非严格的 c++17 |
| `set(CMAKE_BUILD_TYPE 类型)` | 设置单配置生成器的构建类型 | `set(CMAKE_BUILD_TYPE Debug)` |
| `set(CMAKE_C_COMPILER 编译器)` | 指定 C 编译器 | `set(CMAKE_C_COMPILER arm-none-eabi-gcc)` |
| `set(CMAKE_CXX_COMPILER 编译器)` | 指定 C++ 编译器 | `set(CMAKE_CXX_COMPILER arm-none-eabi-g++)` |

### 3 构建目标与文件管理

| 语法模板 | 说明 | 示例 |
| --- | --- | --- |
| `add_executable(目标 源文件)` | 创建可执行文件目标 | `add_executable(Project main.c)` |
| `add_library(目标 类型 源文件)` | 创建库目标 | `add_library(Device STATIC led.cpp)` |
| `add_subdirectory(目录)` | 执行子目录中的 CMakeLists.txt | `add_subdirectory(cmake/stm32cubemx)` |
| `target_sources(目标 范围 源文件)` | 向指定目标添加源文件 | `target_sources(Project PRIVATE application.cpp)` |
| `target_include_directories(目标 范围 路径)` | 添加头文件搜索路径 | `target_include_directories(Project PRIVATE BaiFu/Inc)` |
| `target_link_libraries(目标 范围 库)` | 为目标添加链接依赖 | `target_link_libraries(Project PRIVATE stm32cubemx)` |
| `target_compile_definitions(目标 范围 宏)` | 添加预处理宏定义 | `target_compile_definitions(Project PRIVATE DEBUG)` |
| `target_compile_options(目标 范围 参数)` | 添加编译参数 | `target_compile_options(Project PRIVATE -Wall)` |
| `target_link_options(目标 范围 参数)` | 添加链接参数 | `target_link_options(Project PRIVATE -Wl,--gc-sections)` |
| `target_compile_features(目标 范围 特性)` | 指定编译语言特性 | `target_compile_features(Project PRIVATE cxx_std_17)` |
| `file(GLOB 变量 匹配规则)` | 获取匹配的文件列表 | `file(GLOB SRC "BaiFu/Src/*.cpp")` |
| `file(GLOB_RECURSE 变量 匹配规则)` | 递归获取匹配的文件列表 | `file(GLOB_RECURSE SRC "BaiFu/Src/*.cpp")` |

注意：新增源文件时，优先使用 target_sources 显式添加，
避免自动扫描文件时出现构建规则未及时更新的问题。

### 4 常用作用范围

| 关键字 | 当前目标使用 | 依赖当前目标的其他目标使用 | 说明 |
| --- | --- | --- | --- |
| `PRIVATE` | 是 | 否 | 仅当前目标使用 |
| `PUBLIC` | 是 | 是 | 当前目标及其使用者均可使用 |
| `INTERFACE` | 否 | 是 | 仅当前目标的使用者使用 |

### 5 常用内置变量

| 变量 | 说明 |
| --- | --- |
| `${CMAKE_SOURCE_DIR}` | 顶层工程源码目录 |
| `${CMAKE_BINARY_DIR}` | 顶层工程构建目录 |
| `${CMAKE_CURRENT_SOURCE_DIR}` | 当前正在处理的源码目录 |
| `${CMAKE_CURRENT_BINARY_DIR}` | 当前目录对应的构建目录 |
| `${CMAKE_CURRENT_LIST_DIR}` | 当前 CMake 文件所在目录 |
| `${CMAKE_PROJECT_NAME}` | 顶层工程名称 |
| `${PROJECT_NAME}` | 当前 project() 定义的工程名称 |
| `${CMAKE_BUILD_TYPE}` | 当前单配置构建类型 |
| `${CMAKE_C_COMPILER}` | 当前 C 编译器 |
| `${CMAKE_CXX_COMPILER}` | 当前 C++ 编译器 |
| `${CMAKE_TOOLCHAIN_FILE}` | 当前工具链配置文件 |
| `${CMAKE_GENERATOR}` | 当前构建系统生成器 |

### 6 条件判断与循环

| 语法模板 | 说明 | 示例 |
| --- | --- | --- |
| `if(条件)` | 条件判断 | `if(USE_RTOS)` |
| `elseif(条件)` | 其他条件判断 | `elseif(USE_HAL)` |
| `else()` | 其他情况 | `else()` |
| `endif()` | 结束条件判断 | `endif()` |
| `if(DEFINED 变量)` | 判断变量是否已定义 | `if(DEFINED USE_RTOS)` |
| `if(EXISTS 路径)` | 判断文件或目录是否存在 | `if(EXISTS "${CMAKE_SOURCE_DIR}/BaiFu")` |
| `if(变量 STREQUAL 字符串)` | 判断字符串是否相等 | `if(CMAKE_BUILD_TYPE STREQUAL "Debug")` |
| `if(变量 EQUAL 数值)` | 判断数值是否相等 | `if(VERSION EQUAL 1)` |
| `foreach(变量 IN LISTS 列表)` | 遍历列表 | `foreach(SRC IN LISTS SRC_LIST)` |
| `endforeach()` | 结束循环 | `endforeach()` |
| `function(函数名 参数)` | 定义函数 | `function(add_module NAME)` |
| `endfunction()` | 结束函数定义 | `endfunction()` |

### 7 常用命令行操作

| 命令 | 说明 |
| --- | --- |
| `cmake --version` | 查看 CMake 版本 |
| `cmake -S . -B build` | 根据当前源码目录生成构建系统 |
| `cmake --preset Debug` | 使用 Debug 预设生成构建系统 |
| `cmake --build build` | 编译指定构建目录 |
| `cmake --build build/Debug` | 编译 Debug 工程 |
| `cmake --build --preset Debug` | 使用名为 Debug 的构建预设编译 |
| `cmake --build build/Debug --verbose` | 显示详细的编译和链接命令 |
| `cmake --build build/Debug --target clean` | 清理编译产物 |
| `cmake --build build/Debug --clean-first` | 清理后重新编译 |
| `cmake --list-presets` | 查看可用的配置预设 |

当前 STM32 VS Code 扩展使用 cube-cmake 调用 CMake，
具体终端命令是否可用取决于工具链环境配置。

### 8 当前工程常用 CMake 模板

#### 添加 C++17 支持

    set(CMAKE_CXX_STANDARD 17)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_CXX_EXTENSIONS ON)

    enable_language(C CXX ASM)

#### 添加自己的源文件

    target_sources(${CMAKE_PROJECT_NAME} PRIVATE
        ${CMAKE_SOURCE_DIR}/BaiFu/Src/application.cpp
    )

#### 添加自己的头文件搜索路径

    target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
        ${CMAKE_SOURCE_DIR}/BaiFu/Inc
    )

#### 添加自己的编译宏

    target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
        DEBUG
    )

#### 添加 CubeMX 构建模块

    add_subdirectory(cmake/stm32cubemx)

#### 添加链接依赖

    target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE
        stm32cubemx
    )