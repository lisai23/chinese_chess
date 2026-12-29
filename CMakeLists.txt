cmake_minimum_required(VERSION 3.16)

# 必须在 project() 之前
set(CMAKE_C_COMPILER   /usr/local/arm/arm-2014.05/bin/arm-none-linux-gnueabi-gcc)
set(CMAKE_CXX_COMPILER /usr/local/arm/arm-2014.05/bin/arm-none-linux-gnueabi-g++)

project(MyProject VERSION 1.0 LANGUAGES CXX)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 包含头文件目录
include_directories(${PROJECT_SOURCE_DIR}/image/libpng/include)
include_directories(${PROJECT_SOURCE_DIR}/image/zlib/include)
include_directories(${PROJECT_SOURCE_DIR}/image/)
include_directories(${PROJECT_SOURCE_DIR}/log/)
include_directories(${PROJECT_SOURCE_DIR}/chess/)
include_directories(${PROJECT_SOURCE_DIR}/common/)
include_directories(${PROJECT_SOURCE_DIR}/page/)
include_directories(${PROJECT_SOURCE_DIR}/event/)
include_directories(${PROJECT_SOURCE_DIR}/game/)

# 递归收集 src 目录下所有 .cpp 文件
file(GLOB_RECURSE MY_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/game/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/image/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/log/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/chess/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/page/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/event/*.cpp"
)

# 生成可执行文件
add_executable(chinese_chess ${MY_SOURCES})

target_link_libraries(chinese_chess PRIVATE ${PROJECT_SOURCE_DIR}/image/zlib/lib/libz.so)
target_link_libraries(chinese_chess PRIVATE ${PROJECT_SOURCE_DIR}/image/libpng/lib/libpng.so)
target_link_libraries(chinese_chess PRIVATE pthread)

set(CMAKE_INSTALL_PREFIX ${PROJECT_SOURCE_DIR})
install(TARGETS chinese_chess RUNTIME DESTINATION out/bin)
install(FILES
    ${PROJECT_SOURCE_DIR}/image/libpng/lib/libpng.so
    ${PROJECT_SOURCE_DIR}/image/zlib/lib/libz.so
    DESTINATION out/lib
)

#CC=/usr/local/arm/arm-2014.05/bin/arm-none-linux-gnueabi-g++  ./configure --prefix=/home/lisai/tools/libs/zlib-1.4/install/
#CC=/usr/local/arm/arm-2014.05/bin/arm-none-linux-gnueabi-g++  ./configure --host=arm-none-linux-gnueabi --prefix=/home/lisai/tools/libs/libpng-1.6.59/install --with-zlib=/home/lisai/tools/libs/zlib-1.4/install/zlib CPPFLAGS="-I/home/lisai/tools/libs/zlib-1.4/install/zlib/include" LDFLAGS="-L/home/lisai/tools/libs/zlib-1.4/install/zlib/lib"
#convert 01_shuai.png -fuzz 5% -transparent white 01_shuai_transparent.png