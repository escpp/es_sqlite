cmake_minimum_required(VERSION 3.10)
project(es_sqlite)

# 设置C++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找SQLite3库
find_package(SQLite3 REQUIRED)

set(
    SRC
    src/SqliteValue.cc
    src/SqliteRow.cc
    src/SqliteResult.cc
    src/SqliteConnection.cc
    src/SqliteInsert.cc
    src/SqliteFilter.cc
    src/SqliteUpdate.cc
    src/SqliteSelect.cc
    src/SqliteDelete.cc
    src/SqliteField.cc
    src/SqliteTable.cc
)

# 创建静态库
add_library(es_sqlite STATIC ${SRC})
target_include_directories(es_sqlite PUBLIC include)

# 创建共享库 (.so)
add_library(es_sqlite_shared SHARED ${SRC})
target_include_directories(es_sqlite_shared PUBLIC include)
target_link_libraries(es_sqlite_shared SQLite::SQLite3)
set_target_properties(es_sqlite_shared PROPERTIES OUTPUT_NAME "es_sqlite")

# 创建可执行文件
add_executable(es_sqlite_example 
    example/es_sqlite.cc
)

# 链接静态库和SQLite3库
target_link_libraries(es_sqlite_example es_sqlite SQLite::SQLite3)

# 创建其他example可执行文件
add_executable(example_table 
    example/table.cc
)
target_link_libraries(example_table es_sqlite SQLite::SQLite3)

add_executable(example_delete 
    example/delete.cc
)
target_link_libraries(example_delete es_sqlite SQLite::SQLite3)

add_executable(example_insert 
    example/insert.cc
)
target_link_libraries(example_insert es_sqlite SQLite::SQLite3)

add_executable(example_select 
    example/select.cc
)
target_link_libraries(example_select es_sqlite SQLite::SQLite3)

add_executable(example_update 
    example/update.cc
)
target_link_libraries(example_update es_sqlite SQLite::SQLite3)

add_executable(example_instance 
    example/instance.cc
)
target_link_libraries(example_instance es_sqlite SQLite::SQLite3)

# 创建测试可执行文件
add_executable(test_insert 
    test/test_insert.cc
)
target_link_libraries(test_insert es_sqlite SQLite::SQLite3)

add_executable(test_insert_chain 
    test/test_insert_chain.cc
)
target_link_libraries(test_insert_chain es_sqlite SQLite::SQLite3)

add_executable(test_update_chain 
    test/test_update_chain.cc
)
target_link_libraries(test_update_chain es_sqlite SQLite::SQLite3)

add_executable(test_update_convenient 
    test/test_update_convenient.cc
)
target_link_libraries(test_update_convenient es_sqlite SQLite::SQLite3)

add_executable(test_sqlite_table 
    test/test_sqlite_table.cc
)
target_link_libraries(test_sqlite_table es_sqlite SQLite::SQLite3)

add_executable(test_sqlite_field 
    test/test_sqlite_field.cc
)
target_link_libraries(test_sqlite_field es_sqlite SQLite::SQLite3)

# 安装头文件 - 保持es_sqlite/目录结构
install(DIRECTORY include/es_sqlite
        DESTINATION include
        FILES_MATCHING PATTERN "*.h")

# 安装静态库
install(TARGETS es_sqlite
        ARCHIVE DESTINATION lib)

# 安装共享库
install(TARGETS es_sqlite_shared
        LIBRARY DESTINATION lib
        RUNTIME DESTINATION bin)
