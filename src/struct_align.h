#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <cmath>
#include <iomanip>

// 架构类型
enum class Architecture {
    X86_32,
    X86_64
};

// 数据类型结构体
struct DataType {
    std::string name;        // 类型名称
    size_t size;            // 大小（字节）
    size_t alignment;       // 自然对齐要求
};

// 结构体成员
struct StructMember {
    std::string name;        // 成员名称
    DataType type;          // 数据类型
    size_t offset;          // 内存偏移量
    size_t padding_before;  // 前面的填充字节数
};

// 内存块信息（用于可视化）
struct MemoryBlock {
    size_t start;           // 起始地址
    size_t end;             // 结束地址
    std::string label;      // 标签
    bool is_padding;        // 是否为填充
};

// 结构体布局信息
struct StructLayout {
    std::vector<StructMember> members;  // 成员列表
    size_t total_size;                  // 结构体总大小
    size_t total_padding;               // 总填充字节数
    std::vector<MemoryBlock> memory_map; // 内存映射
};

// 结构体内存布局分析器类
class StructAlignAnalyzer {
private:
    // 基础数据类型定义
    std::map<std::string, DataType> base_types_;
    
    // 当前架构
    Architecture arch_;
    
    // 压缩对齐模数（默认0表示不压缩）
    size_t pack_alignment_;
    
    // 初始化基础数据类型
    void init_base_types();
    
    // 获取类型的实际对齐值（考虑压缩对齐）
    size_t get_effective_alignment(const DataType& type) const;
    
    // 计算单个成员的偏移量和填充
    size_t calculate_member_offset(const std::vector<StructMember>& members, const DataType& type) const;
    
    // 生成内存映射
    std::vector<MemoryBlock> generate_memory_map(const std::vector<StructMember>& members, size_t total_size) const;
    
    // 计算结构体布局
    StructLayout calculate_layout(const std::vector<std::pair<std::string, std::string>>& member_defs) const;
    
public:
    // 构造函数
    StructAlignAnalyzer(Architecture arch = Architecture::X86_64, size_t pack = 0);
    
    // 设置架构
    void set_architecture(Architecture arch);
    
    // 设置压缩对齐
    void set_pack_alignment(size_t pack);
    
    // 添加自定义数据类型
    void add_custom_type(const std::string& name, size_t size, size_t alignment);
    
    // 检查类型是否存在
    bool is_type_exists(const std::string& type_name) const;
    
    // 获取类型信息
    DataType get_type(const std::string& type_name) const;
    
    // 分析结构体布局
    StructLayout analyze(const std::vector<std::pair<std::string, std::string>>& member_defs) const;
    
    // 优化结构体布局（重排成员顺序）
    StructLayout optimize(const std::vector<std::pair<std::string, std::string>>& member_defs) const;
    
    // 可视化内存布局
    void visualize_layout(const StructLayout& layout, std::ostream& out = std::cout) const;
    
    // 打印详细报表
    void print_report(const StructLayout& layout, std::ostream& out = std::cout) const;
};

// 辅助函数
// 计算下一个对齐地址
size_t align_up(size_t address, size_t alignment);

// 检查是否是2的幂
bool is_power_of_two(size_t value);

// 获取对齐模数的有效最大值
size_t get_max_effective_alignment(const std::vector<DataType>& types, size_t pack_alignment);