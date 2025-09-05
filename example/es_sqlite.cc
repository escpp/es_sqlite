#include "es_sqlite/es_sqlite.h"
#include <iostream>
#include <iomanip>

// 打印查询结果的辅助函数
void print_result(const SqliteResult& result, const std::string& title = "查询结果") {
    std::cout << "\n=== " << title << " ===" << std::endl;
    
    if (result.get_total() == 0) {
        std::cout << "没有找到数据" << std::endl;
        return;
    }
    
    // 打印表头
    const auto& columns = result.get_column_names();
    for (const auto& col : columns) {
        std::cout << std::setw(15) << std::left << col;
    }
    std::cout << std::endl;
    
    // 打印分隔线
    for (size_t i = 0; i < columns.size(); i++) {
        std::cout << std::setw(15) << std::setfill('-') << "";
    }
    std::cout << std::setfill(' ') << std::endl;
    
    // 打印数据行
    for (int i = 0; i < result.get_total(); i++) {
        for (const auto& col : columns) {
            std::cout << std::setw(15) << std::left << result.get_field(i, col).get_text();
        }
        std::cout << std::endl;
    }
}

// 演示新的类型安全功能的辅助函数
void demonstrate_type_safety(const SqliteResult& result) {
    std::cout << "\n=== 类型安全功能演示 ===" << std::endl;
    
    if (result.get_total() == 0) {
        std::cout << "没有数据可用于演示" << std::endl;
        return;
    }
    
    // 获取第一行
    const SqliteRow& row = result.get_row(0);
    const auto& fields = row.get_fields();
    
    for (const auto& field : fields) {
        const SqliteValue& value = field.second;
        std::cout << "字段: " << field.first 
                  << ", 类型: ";
        
        // 显示类型信息
        if (value.is_int()) std::cout << "INTEGER";
        else if (value.is_double()) std::cout << "FLOAT";
        else if (value.is_text()) std::cout << "TEXT";
        else if (value.is_blob()) std::cout << "BLOB";
        else if (value.is_null()) std::cout << "NULL";
        else std::cout << "UNKNOWN";
        
        std::cout << ", 值: " << static_cast<std::string>(value);
        
        // 演示类型安全的获取方法
        if (value.is_int()) {
            std::cout << " (作为整数: " << value.get_int() << ")";
        } else if (value.is_double()) {
            std::cout << " (作为浮点数: " << value.get_double() << ")";
        } else if (value.is_text()) {
            std::cout << " (作为文本: " << value.get_text() << ")";
        }
        
        std::cout << std::endl;
    }
}

int main() {
    try {
        std::cout << "SQLite 数据库操作示例" << std::endl;
        std::cout << "=====================" << std::endl;
        
        // 1. 创建数据库连接
        SqliteConnection db("test.db");
        std::cout << "数据库连接成功!" << std::endl;
        
        // 用于非查询操作的空白结果对象
        SqliteResult empty_result;
        
        // 2. 创建表
        std::cout << "\n创建表..." << std::endl;
        
        // 创建 user_info 表
        if (db.execute("CREATE TABLE IF NOT EXISTS user_info ("
                   "id INTEGER PRIMARY KEY, "
                   "name TEXT NOT NULL, "
                   "phone TEXT)")) {
            std::cout << "user_info 表创建成功" << std::endl;
        }
        
        // 创建 user 表
        if (db.execute("CREATE TABLE IF NOT EXISTS user ("
                   "id INTEGER PRIMARY KEY, "
                   "username TEXT UNIQUE NOT NULL, "
                   "password TEXT NOT NULL)")) {
            std::cout << "user 表创建成功" << std::endl;
        }
        
        // 3. 清空表数据（用于演示）
        db.execute("DELETE FROM user_info");
        db.execute("DELETE FROM user");
        
        // 4. 插入示例数据
        std::cout << "\n插入示例数据..." << std::endl;
        
        // 开始事务
        db.begin_transaction();
        
        // 插入 user_info 数据
        db.execute("INSERT INTO user_info (id, name, phone) VALUES (1, '张三', '13800138000')");
        db.execute("INSERT INTO user_info (id, name, phone) VALUES (2, '李四', '13900139000')");
        db.execute("INSERT INTO user_info (id, name, phone) VALUES (3, '王五', '13700137000')");
        
        // 插入 user 数据
        db.execute("INSERT INTO user (id, username, password) VALUES (1, 'zhangsan', 'pass123')");
        db.execute("INSERT INTO user (id, username, password) VALUES (2, 'lisi', 'pass456')");
        db.execute("INSERT INTO user (id, username, password) VALUES (3, 'wangwu', 'pass789')");
        
        // 提交事务
        db.commit();
        std::cout << "数据插入成功" << std::endl;
        
        // 5. 查询所有数据
        std::cout << "\n查询所有用户信息..." << std::endl;
        SqliteResult result1;
        if (db.query("SELECT * FROM user_info", result1)) {
            print_result(result1, "user_info 表数据");
        }
        
        SqliteResult result2;
        if (db.query("SELECT * FROM user", result2)) {
            print_result(result2, "user 表数据");
        }
        
        // 6. 条件查询
        std::cout << "\n条件查询 - 查找手机号以'138'开头的用户..." << std::endl;
        SqliteResult result3;
        if (db.query("SELECT * FROM user_info WHERE phone LIKE '138%'", result3)) {
            print_result(result3, "手机号以138开头的用户");
        }
        
        // 7. 更新操作
        std::cout << "\n更新操作 - 修改张三的手机号..." << std::endl;
        if (db.execute("UPDATE user_info SET phone = '13888888888' WHERE name = '张三'")) {
            std::cout << "更新成功" << std::endl;
        }
        
        // 验证更新结果
        SqliteResult result4;
        if (db.query("SELECT * FROM user_info WHERE name = '张三'", result4)) {
            print_result(result4, "更新后的张三信息");
        }
        
        // 8. 删除操作
        std::cout << "\n删除操作 - 删除李四的记录..." << std::endl;
        if (db.execute("DELETE FROM user_info WHERE name = '李四'")) {
            std::cout << "删除成功" << std::endl;
        }
        
        // 验证删除结果
        SqliteResult result5;
        if (db.query("SELECT * FROM user_info", result5)) {
            print_result(result5, "删除后的user_info表");
        }
        
        // 9. JOIN 操作
        std::cout << "\nJOIN 操作 - 连接 user_info 和 user 表..." << std::endl;
        SqliteResult result6;
        if (db.query("SELECT ui.id, ui.name, ui.phone, u.username "
                   "FROM user_info ui "
                   "INNER JOIN user u ON ui.id = u.id", result6)) {
            print_result(result6, "用户信息连接查询");
        }
        
        // 10. 聚合查询
        std::cout << "\n聚合查询 - 统计用户数量..." << std::endl;
        SqliteResult result7;
        if (db.query("SELECT COUNT(*) as total_users FROM user_info", result7)) {
            print_result(result7, "用户统计");
        }
        
        // 11. 演示新的类型安全功能
        std::cout << "\n演示新的类型安全功能..." << std::endl;
        SqliteResult result8;
        if (db.query("SELECT * FROM user_info WHERE id = 1", result8)) {
            demonstrate_type_safety(result8);
        }
        
        // 12. 演示直接访问 SqliteRow 和 SqliteValue
        std::cout << "\n演示直接访问 SqliteRow 和 SqliteValue..." << std::endl;
        SqliteResult result9;
        if (db.query("SELECT * FROM user", result9)) {
            if (result9.get_total() > 0) {
                const SqliteRow& first_row = result9.get_row(0);
                const SqliteValue& id_value = first_row.get_field("id");
                const SqliteValue& username_value = first_row.get_field("username");
                
                std::cout << "第一行用户数据:" << std::endl;
                std::cout << "ID: " << id_value.get_int() << " (类型: " << id_value.get_type() << ")" << std::endl;
                std::cout << "用户名: " << username_value.get_text() << " (类型: " << username_value.get_type() << ")" << std::endl;
                
                // 演示类型检查
                if (id_value.is_int()) {
                    std::cout << "ID 是整数类型" << std::endl;
                }
                if (username_value.is_text()) {
                    std::cout << "用户名是文本类型" << std::endl;
                }
            }
        }
        
        std::cout << "\n所有操作完成!" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
