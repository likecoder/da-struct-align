#include "struct_align.h"
#include <sstream>
#include <iomanip>
#include <numeric>
#include <bitset>

// 辅助函数：计算下一个对齐地址
size_t align_up(size_t address, size_t alignment) {
    if (alignment == 0) return address;
    return (address + alignment - 1) & ~(alignment - 1);
}

// 辅助函数：检查是否是2的幂
bool is_power_of_two(size_t value) {
    return value != 0 && (value & (value - 1)) == 0;
}

// 辅助函数：获取对齐模数的有效最大值
size_t get_max_effective_alignment(const std::vector<DataType>& types, size_t pack_alignment) {
    if (types.empty()) return 1;
    
    size_t max_alignment = 0;
    for (const auto& type : types) {
        size_t effective = type.alignment;
        if (pack_alignment > 0 && pack_alignment < effective) {
            effective = pack_alignment;
        }
        if (effective > max_alignment) {
            max_alignment = effective;
        }
    }
    
    return max_alignment > 0 ? max_alignment : 1;
}

// 初始化基础数据类型
void StructAlignAnalyzer::init_base_types() {
    // 基本整数类型
    base_types_["char"] = {"char", 1, 1};
    base_types_["signed char"] = {"signed char", 1, 1};
    base_types_["unsigned char"] = {"unsigned char", 1, 1};
    
    base_types_["short"] = {"short", 2, 2};
    base_types_["unsigned short"] = {"unsigned short", 2, 2};
    
    base_types_["int"] = {"int", 4, 4};
    base_types_["unsigned int"] = {"unsigned int", 4, 4};
    
    base_types_["long"] = {"long", arch_ == Architecture::X86_32 ? 4 : 8, arch_ == Architecture::X86_32 ? 4 : 8};
    base_types_["unsigned long"] = {"unsigned long", arch_ == Architecture::X86_32 ? 4 : 8, arch_ == Architecture::X86_32 ? 4 : 8};
    
    base_types_["long long"] = {"long long", 8, 8};
    base_types_["unsigned long long"] = {"unsigned long long", 8, 8};
    
    // 浮点类型
    base_types_["float"] = {"float", 4, 4};
    base_types_["double"] = {"double", 8, 8};
    base_types_["long double"] = {"long double", 16, 16}; // 通常情况
    
    // 布尔类型
    base_types_["bool"] = {"bool", 1, 1};
    
    // 指针类型
    size_t pointer_size = arch_ == Architecture::X86_32 ? 4 : 8;
    base_types_["void*"] = {"void*", pointer_size, pointer_size};
    base_types_["char*"] = {"char*", pointer_size, pointer_size};
    base_types_["int*"] = {"int*", pointer_size, pointer_size};
    base_types_["float*"] = {"float*", pointer_size, pointer_size};
    base_types_["double*"] = {"double*", pointer_size, pointer_size};
}

// 获取类型的实际对齐值（考虑压缩对齐）
size_t StructAlignAnalyzer::get_effective_alignment(const DataType& type) const {
    if (pack_alignment_ == 0) {
        return type.alignment;
    }
    return std::min(type.alignment, pack_alignment_);
}

// 计算单个成员的偏移量和填充
size_t StructAlignAnalyzer::calculate_member_offset(const std::vector<StructMember>& members, const DataType& type) const {
    size_t current_offset = 0;
    if (!members.empty()) {
        const StructMember& last_member = members.back();
        current_offset = last_member.offset + last_member.type.size;
    }
    
    size_t effective_alignment = get_effective_alignment(type);
    size_t aligned_offset = align_up(current_offset, effective_alignment);
    return aligned_offset;
}

// 生成内存映射
std::vector<MemoryBlock> StructAlignAnalyzer::generate_memory_map(const std::vector<StructMember>& members, size_t total_size) const {
    std::vector<MemoryBlock> memory_map;
    size_t current_address = 0;
    
    for (const auto& member : members) {
        // 添加前面的填充
        if (member.padding_before > 0) {
            memory_map.push_back({
                current_address,
                current_address + member.padding_before - 1,
                "Padding",
                true
            });
            current_address += member.padding_before;
        }
        
        // 添加成员数据
        memory_map.push_back({
            current_address,
            current_address + member.type.size - 1,
            member.name + " (" + member.type.name + ")",
            false
        });
        current_address += member.type.size;
    }
    
    // 添加末尾的填充
    if (current_address < total_size) {
        memory_map.push_back({
            current_address,
            total_size - 1,
            "Trailing Padding",
            true
        });
    }
    
    return memory_map;
}

// 计算结构体布局
StructLayout StructAlignAnalyzer::calculate_layout(const std::vector<std::pair<std::string, std::string>>& member_defs) const {
    StructLayout layout;
    std::vector<DataType> all_types;
    
    // 验证所有类型都存在
    for (const auto& [name, type_name] : member_defs) {
        if (!is_type_exists(type_name)) {
            throw std::invalid_argument("Unknown data type: " + type_name);
        }
        all_types.push_back(get_type(type_name));
    }
    
    // 计算每个成员的偏移量
    size_t current_offset = 0;
    for (size_t i = 0; i < member_defs.size(); ++i) {
        const auto& [name, type_name] = member_defs[i];
        DataType type = get_type(type_name);
        
        size_t effective_alignment = get_effective_alignment(type);
        size_t aligned_offset = align_up(current_offset, effective_alignment);
        size_t padding_before = aligned_offset - current_offset;
        
        layout.members.push_back({
            name,
            type,
            aligned_offset,
            padding_before
        });
        
        current_offset = aligned_offset + type.size;
        layout.total_padding += padding_before;
    }
    
    // 调整结构体总大小以满足最大对齐要求
    size_t max_effective_alignment = get_max_effective_alignment(all_types, pack_alignment_);
    layout.total_size = align_up(current_offset, max_effective_alignment);
    
    // 添加末尾填充到总填充量
    layout.total_padding += (layout.total_size - current_offset);
    
    // 生成内存映射
    layout.memory_map = generate_memory_map(layout.members, layout.total_size);
    
    return layout;
}

// 构造函数
StructAlignAnalyzer::StructAlignAnalyzer(Architecture arch, size_t pack) 
    : arch_(arch), pack_alignment_(pack) {
    init_base_types();
}

// 设置架构
void StructAlignAnalyzer::set_architecture(Architecture arch) {
    arch_ = arch;
    init_base_types(); // 重新初始化类型，因为指针大小可能改变
}

// 设置压缩对齐
void StructAlignAnalyzer::set_pack_alignment(size_t pack) {
    if (pack != 0 && !is_power_of_two(pack)) {
        throw std::invalid_argument("Pack alignment must be a power of two or zero");
    }
    pack_alignment_ = pack;
}

// 添加自定义数据类型
void StructAlignAnalyzer::add_custom_type(const std::string& name, size_t size, size_t alignment) {
    if (alignment == 0 || !is_power_of_two(alignment)) {
        throw std::invalid_argument("Alignment must be a power of two greater than zero");
    }
    if (size == 0) {
        throw std::invalid_argument("Size must be greater than zero");
    }
    if (size < alignment) {
        throw std::invalid_argument("Size cannot be smaller than alignment");
    }
    
    base_types_[name] = {name, size, alignment};
}

// 检查类型是否存在
bool StructAlignAnalyzer::is_type_exists(const std::string& type_name) const {
    return base_types_.find(type_name) != base_types_.end();
}

// 获取类型信息
DataType StructAlignAnalyzer::get_type(const std::string& type_name) const {
    auto it = base_types_.find(type_name);
    if (it == base_types_.end()) {
        throw std::invalid_argument("Unknown data type: " + type_name);
    }
    return it->second;
}

// 分析结构体布局
StructLayout StructAlignAnalyzer::analyze(const std::vector<std::pair<std::string, std::string>>& member_defs) const {
    return calculate_layout(member_defs);
}

// 优化结构体布局（重排成员顺序）
StructLayout StructAlignAnalyzer::optimize(const std::vector<std::pair<std::string, std::string>>& member_defs) const {
    if (member_defs.empty()) {
        return StructLayout();
    }
    
    // 创建成员信息列表，包含名称、类型和原始索引
    struct MemberInfo {
        std::string name;
        DataType type;
        size_t original_index;
    };
    
    std::vector<MemberInfo> members_info;
    for (size_t i = 0; i < member_defs.size(); ++i) {
        const auto& [name, type_name] = member_defs[i];
        members_info.push_back({
            name,
            get_type(type_name),
            i
        });
    }
    
    // 按照对齐值降序排序（基本的优化策略）
    std::sort(members_info.begin(), members_info.end(), 
        [this](const MemberInfo& a, const MemberInfo& b) {
            size_t a_align = get_effective_alignment(a.type);
            size_t b_align = get_effective_alignment(b.type);
            
            // 首先按对齐值降序
            if (a_align != b_align) {
                return a_align > b_align;
            }
            
            // 对齐值相同则按大小降序
            if (a.type.size != b.type.size) {
                return a.type.size > b.type.size;
            }
            
            // 都相同则保持原始顺序
            return a.original_index < b.original_index;
        });
    
    // 转换为成员定义格式
    std::vector<std::pair<std::string, std::string>> optimized_member_defs;
    for (const auto& info : members_info) {
        optimized_member_defs.emplace_back(info.name, info.type.name);
    }
    
    // 计算优化后的布局
    return calculate_layout(optimized_member_defs);
}

// 可视化内存布局
void StructAlignAnalyzer::visualize_layout(const StructLayout& layout, std::ostream& out) const {
    if (layout.members.empty()) {
        out << "Struct is empty!" << std::endl;
        return;
    }
    
    const size_t block_width = 60;
    
    out << std::endl;
    out << "┌──────────────────────────────────────────────────────────────┐" << std::endl;
    out << "│                     Memory Layout Visualization              │" << std::endl;
    out << "├──────────────────────────────────────────────────────────────┤" << std::endl;
    
    // 打印内存条带
    for (const auto& block : layout.memory_map) {
        size_t block_size = block.end - block.start + 1;
        
        // 地址范围
        out << "│ 0x" << std::hex << std::setw(8) << std::setfill('0') << block.start << " - 0x";
        out << std::hex << std::setw(8) << std::setfill('0') << block.end << std::dec;
        out << " │ ";
        
        // 条带
        size_t bar_length = (block_size * (block_width - 2)) / layout.total_size;
        if (bar_length == 0 && block_size > 0) {
            bar_length = 1;
        }
        
        out << "[";
        if (block.is_padding) {
            out << std::string(bar_length, '.');
        } else {
            out << std::string(bar_length, '#');
        }
        out << std::string((block_width - 2) - bar_length, ' ');
        out << "] │ ";
        
        // 标签
        out << block.label << std::endl;
    }
    
    out << "└──────────────────────────────────────────────────────────────┘" << std::endl;
    out << std::endl;
    
    // 图例
    out << "Legend:" << std::endl;
    out << "  #  : Data (" << (layout.total_size - layout.total_padding) << " bytes)" << std::endl;
    out << "  .  : Padding (" << layout.total_padding << " bytes)" << std::endl;
    out << std::endl;
}

// 打印详细报表
void StructAlignAnalyzer::print_report(const StructLayout& layout, std::ostream& out) const {
    if (layout.members.empty()) {
        out << "Struct is empty!" << std::endl;
        return;
    }
    
    // 计算最大名称长度，用于对齐
    size_t max_name_len = 0;
    size_t max_type_len = 0;
    for (const auto& member : layout.members) {
        if (member.name.length() > max_name_len) {
            max_name_len = member.name.length();
        }
        if (member.type.name.length() > max_type_len) {
            max_type_len = member.type.name.length();
        }
    }
    
    max_name_len = std::max(max_name_len, size_t(8));  // 至少8个字符
    max_type_len = std::max(max_type_len, size_t(8));  // 至少8个字符
    
    out << std::endl;
    out << "┌" << std::string(max_name_len + max_type_len + 48, '─') << "┐" << std::endl;
    out << "│                    Struct Layout Report                      │" << std::endl;
    out << "├" << std::string(max_name_len + max_type_len + 48, '─') << "┤" << std::endl;
    
    // 表头
    out << "│ Member" << std::string(max_name_len - 6, ' ') << " │ Type" << std::string(max_type_len - 4, ' ') << " │ Offset ";
    out << "│ Size │ Padding │ Effective Align │" << std::endl;
    out << "├" << std::string(max_name_len, '─') << "─┼" << std::string(max_type_len, '─') << "─┼─────────┼──────┼─────────┼────────────────┤" << std::endl;
    
    // 成员信息
    for (const auto& member : layout.members) {
        size_t effective_align = get_effective_alignment(member.type);
        
        out << "│ " << std::left << std::setw(max_name_len) << member.name << " │ ";
        out << std::left << std::setw(max_type_len) << member.type.name << " │ ";
        out << std::right << std::setw(7) << std::dec << member.offset << " │ ";
        out << std::right << std::setw(4) << member.type.size << " │ ";
        out << std::right << std::setw(7) << member.padding_before << " │ ";
        out << std::right << std::setw(14) << effective_align << " │" << std::endl;
    }
    
    out << "├" << std::string(max_name_len, '─') << "─┼" << std::string(max_type_len, '─') << "─┼─────────┼──────┼─────────┼────────────────┤" << std::endl;
    
    // 总计
    out << "│ " << std::left << std::setw(max_name_len) << "Total" << " │ ";
    out << std::left << std::setw(max_type_len) << "" << " │ ";
    out << std::right << std::setw(7) << "0" << " │ ";
    out << std::right << std::setw(4) << layout.total_size << " │ ";
    out << std::right << std::setw(7) << layout.total_padding << " │ ";
    out << std::right << std::setw(14) << "" << " │" << std::endl;
    
    out << "└" << std::string(max_name_len + max_type_len + 48, '─') << "┘" << std::endl;
    out << std::endl;
    
    // 统计信息
    double padding_ratio = (static_cast<double>(layout.total_padding) / layout.total_size) * 100;
    out << "Statistics:" << std::endl;
    out << "  Total Size:      " << layout.total_size << " bytes" << std::endl;
    out << "  Total Padding:   " << layout.total_padding << " bytes" << std::endl;
    out << "  Padding Ratio:   " << std::fixed << std::setprecision(2) << padding_ratio << "%" << std::endl;
    out << "  Data Efficiency: " << std::fixed << std::setprecision(2) << (100 - padding_ratio) << "%" << std::endl;
    out << std::endl;
}