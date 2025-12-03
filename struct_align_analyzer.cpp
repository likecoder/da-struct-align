#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <iomanip>
#include <cmath>

// 基础类型定义
enum class DataType {
    CHAR,
    SHORT,
    INT,
    LONG,
    LONG_LONG,
    FLOAT,
    DOUBLE,
    POINTER
};

// 类型信息结构体
struct TypeInfo {
    std::string name;
    size_t size32;  // 32位架构下的大小
    size_t size64;  // 64位架构下的大小
    size_t align32; // 32位架构下的自然对齐
    size_t align64; // 64位架构下的自然对齐
};

// 类型信息映射表
const std::map<DataType, TypeInfo> TYPE_INFO = {
    {DataType::CHAR, {"char", 1, 1, 1, 1}},
    {DataType::SHORT, {"short", 2, 2, 2, 2}},
    {DataType::INT, {"int", 4, 4, 4, 4}},
    {DataType::LONG, {"long", 4, 8, 4, 8}},
    {DataType::LONG_LONG, {"long long", 8, 8, 8, 8}},
    {DataType::FLOAT, {"float", 4, 4, 4, 4}},
    {DataType::DOUBLE, {"double", 8, 8, 8, 8}},
    {DataType::POINTER, {"pointer", 4, 8, 4, 8}}
};

// 结构体成员
struct StructMember {
    std::string name;
    DataType type;
    size_t offset;    // 内存偏移量
    size_t padding;   // 该成员前的填充字节数
};

// 结构体布局结果
struct StructLayout {
    std::vector<StructMember> members;
    size_t totalSize;          // 结构体总大小
    size_t totalPadding;       // 总填充字节数
    size_t maxAlignment;       // 最大对齐数
    std::string architecture;  // 架构类型(32/64位)
    size_t packAlignment;      // 压缩对齐值
};

// 架构配置
class ArchitectureConfig {
private:
    bool is64Bit;
    size_t packAlignment;

public:
    ArchitectureConfig(bool is64Bit = true, size_t packAlignment = 0)
        : is64Bit(is64Bit), packAlignment(packAlignment) {}

    // 获取类型大小
    size_t getTypeSize(DataType type) const {
        auto it = TYPE_INFO.find(type);
        if (it != TYPE_INFO.end()) {
            return is64Bit ? it->second.size64 : it->second.size32;
        }
        return 0;
    }

    // 获取类型自然对齐值
    size_t getTypeAlignment(DataType type) const {
        auto it = TYPE_INFO.find(type);
        if (it != TYPE_INFO.end()) {
            size_t naturalAlign = is64Bit ? it->second.align64 : it->second.align32;
            // 应用压缩对齐
            if (packAlignment > 0) {
                return std::min(naturalAlign, packAlignment);
            }
            return naturalAlign;
        }
        return 1;
    }

    // 获取类型名称
    std::string getTypeName(DataType type) const {
        auto it = TYPE_INFO.find(type);
        if (it != TYPE_INFO.end()) {
            return it->second.name;
        }
        return "unknown";
    }

    bool is64BitArchitecture() const {
        return is64Bit;
    }

    size_t getPackAlignment() const {
        return packAlignment;
    }

    void setPackAlignment(size_t pack) {
        packAlignment = pack;
    }
};

// 对齐计算引擎
class AlignmentCalculator {
private:
    ArchitectureConfig config;

public:
    AlignmentCalculator(const ArchitectureConfig& config) : config(config) {}

    // 计算单个成员的偏移量和填充
    size_t calculateMemberOffset(const std::vector<StructMember>& membersSoFar, DataType type) {
        if (membersSoFar.empty()) {
            return 0;
        }

        size_t currentOffset = membersSoFar.back().offset + config.getTypeSize(membersSoFar.back().type);
        size_t alignment = config.getTypeAlignment(type);
        
        // 计算需要的填充字节数
        size_t padding = 0;
        if (currentOffset % alignment != 0) {
            padding = alignment - (currentOffset % alignment);
        }

        return currentOffset + padding;
    }

    // 计算结构体布局
    StructLayout calculateLayout(const std::vector<std::pair<std::string, DataType>>& memberList) {
        StructLayout layout;
        layout.architecture = config.is64BitArchitecture() ? "64-bit" : "32-bit";
        layout.packAlignment = config.getPackAlignment();
        layout.maxAlignment = 1;
        layout.totalPadding = 0;

        std::vector<StructMember> members;
        size_t currentOffset = 0;

        for (const auto& member : memberList) {
            StructMember sm;
            sm.name = member.first;
            sm.type = member.second;
            
            size_t alignment = config.getTypeAlignment(member.second);
            layout.maxAlignment = std::max(layout.maxAlignment, alignment);

            // 计算填充
            sm.padding = 0;
            if (currentOffset % alignment != 0) {
                sm.padding = alignment - (currentOffset % alignment);
            }
            
            sm.offset = currentOffset + sm.padding;
            layout.totalPadding += sm.padding;
            
            members.push_back(sm);
            currentOffset = sm.offset + config.getTypeSize(member.second);
        }

        // 结构体总大小需要满足最大对齐要求
        if (currentOffset % layout.maxAlignment != 0) {
            size_t tailPadding = layout.maxAlignment - (currentOffset % layout.maxAlignment);
            layout.totalPadding += tailPadding;
            layout.totalSize = currentOffset + tailPadding;
        } else {
            layout.totalSize = currentOffset;
        }

        layout.members = members;
        return layout;
    }
};

// 智能重排优化器
class MemberOptimizer {
private:
    ArchitectureConfig config;

    // 计算给定成员顺序的总大小
    size_t calculateTotalSize(const std::vector<std::pair<std::string, DataType>>& memberList) {
        AlignmentCalculator calculator(config);
        StructLayout layout = calculator.calculateLayout(memberList);
        return layout.totalSize;
    }

    // 生成所有可能的排列（适用于小数量成员）
    void generatePermutations(std::vector<std::pair<std::string, DataType>>& members, 
                             size_t start, 
                             std::vector<std::vector<std::pair<std::string, DataType>>>& result) {
        if (start == members.size() - 1) {
            result.push_back(members);
            return;
        }

        for (size_t i = start; i < members.size(); ++i) {
            std::swap(members[start], members[i]);
            generatePermutations(members, start + 1, result);
            std::swap(members[start], members[i]);
        }
    }

public:
    MemberOptimizer(const ArchitectureConfig& config) : config(config) {}

    // 优化成员顺序（对于成员数量较多的情况使用启发式算法）
    std::vector<std::pair<std::string, DataType>> optimizeMembers(
        const std::vector<std::pair<std::string, DataType>>& memberList) {
        if (memberList.size() <= 3) {
            // 成员数量少，使用暴力搜索
            std::vector<std::vector<std::pair<std::string, DataType>>> permutations;
            std::vector<std::pair<std::string, DataType>> mutableMembers = memberList;
            generatePermutations(mutableMembers, 0, permutations);

            size_t minSize = SIZE_MAX;
            std::vector<std::pair<std::string, DataType>> bestLayout;

            for (const auto& perm : permutations) {
                size_t size = calculateTotalSize(perm);
                if (size < minSize) {
                    minSize = size;
                    bestLayout = perm;
                }
            }

            return bestLayout;
        } else {
            // 成员数量多，使用启发式算法：按类型大小降序排列
            std::vector<std::pair<std::string, DataType>> sortedMembers = memberList;
            
            std::sort(sortedMembers.begin(), sortedMembers.end(), 
                [this](const std::pair<std::string, DataType>& a, 
                       const std::pair<std::string, DataType>& b) {
                    size_t sizeA = config.getTypeSize(a.second);
                    size_t sizeB = config.getTypeSize(b.second);
                    if (sizeA != sizeB) {
                        return sizeA > sizeB;
                    }
                    // 大小相同的情况下，按对齐值降序排列
                    size_t alignA = config.getTypeAlignment(a.second);
                    size_t alignB = config.getTypeAlignment(b.second);
                    return alignA > alignB;
                });

            return sortedMembers;
        }
    }
};

// 可视化工具
class Visualizer {
public:
    // 打印结构体布局详细信息
    static void printLayoutDetails(const StructLayout& layout) {
        std::cout << "\n=== 结构体内存布局分析结果 ===" << std::endl;
        std::cout << "架构: " << layout.architecture << std::endl;
        if (layout.packAlignment > 0) {
            std::cout << "压缩对齐: " << layout.packAlignment << " 字节" << std::endl;
        }
        std::cout << "结构体总大小: " << layout.totalSize << " 字节" << std::endl;
        std::cout << "总填充字节: " << layout.totalPadding << " 字节 (" 
                  << std::fixed << std::setprecision(1) 
                  << (static_cast<double>(layout.totalPadding) / layout.totalSize) * 100 
                  << "%)" << std::endl;
        std::cout << "最大对齐数: " << layout.maxAlignment << " 字节" << std::endl;

        std::cout << "\n成员详细信息:" << std::endl;
        std::cout << std::left << std::setw(20) << "成员名称" 
                  << std::setw(15) << "类型" 
                  << std::setw(10) << "偏移量" 
                  << std::setw(10) << "大小" 
                  << std::setw(10) << "前填充" << std::endl;
        std::cout << "----------------------------------------------------------------" << std::endl;

        for (const auto& member : layout.members) {
            std::cout << std::left << std::setw(20) << member.name 
                      << std::setw(15) << TYPE_INFO.at(member.type).name 
                      << std::setw(10) << member.offset 
                      << std::setw(10) << TYPE_INFO.at(member.type).size64 
                      << std::setw(10) << member.padding << std::endl;
        }
    }

    // 可视化内存布局
    static void visualizeMemoryLayout(const StructLayout& layout) {
        std::cout << "\n=== 内存布局可视化 ===" << std::endl;
        
        const size_t LINE_WIDTH = 32; // 每行显示的字节数
        
        // 创建内存映射
        std::vector<char> memoryMap(layout.totalSize, ' ');
        
        // 标记成员数据区域
        for (const auto& member : layout.members) {
            size_t typeSize = TYPE_INFO.at(member.type).size64;
            for (size_t i = 0; i < typeSize; ++i) {
                if (member.offset + i < layout.totalSize) {
                    memoryMap[member.offset + i] = 'D'; // D表示数据(Data)
                }
            }
        }
        
        // 标记填充区域
        for (size_t i = 0; i < layout.totalSize; ++i) {
            if (memoryMap[i] == ' ') {
                memoryMap[i] = 'P'; // P表示填充(Padding)
            }
        }
        
        // 打印内存布局
        for (size_t i = 0; i < layout.totalSize; i += LINE_WIDTH) {
            size_t lineEnd = std::min(i + LINE_WIDTH, layout.totalSize);
            
            // 打印地址
            std::cout << std::hex << std::setw(8) << std::setfill('0') << i << std::dec << std::setfill(' ') << " | ";
            
            // 打印内存内容
            for (size_t j = i; j < lineEnd; ++j) {
                std::cout << memoryMap[j] << " ";
            }
            
            // 补全空格
            for (size_t j = lineEnd - i; j < LINE_WIDTH; ++j) {
                std::cout << "  ";
            }
            
            std::cout << "|" << std::endl;
        }
        
        std::cout << "\n图例: D = 数据区域, P = 填充区域" << std::endl;
    }

    // 打印优化建议
    static void printOptimizationSuggestions(const StructLayout& originalLayout, 
                                             const StructLayout& optimizedLayout) {
        std::cout << "\n=== 空间优化建议 ===" << std::endl;
        
        if (optimizedLayout.totalSize < originalLayout.totalSize) {
            std::cout << "建议优化成员顺序，可减少 " 
                      << (originalLayout.totalSize - optimizedLayout.totalSize) 
                      << " 字节内存占用 (" 
                      << std::fixed << std::setprecision(1) 
                      << (1.0 - static_cast<double>(optimizedLayout.totalSize) / originalLayout.totalSize) * 100 
                      << "%)" << std::endl;
            
            std::cout << "\n优化后的成员顺序:" << std::endl;
            for (size_t i = 0; i < optimizedLayout.members.size(); ++i) {
                std::cout << i + 1 << ". " << optimizedLayout.members[i].name 
                          << " (" << TYPE_INFO.at(optimizedLayout.members[i].type).name << ")" << std::endl;
            }
        } else {
            std::cout << "当前成员顺序已经是最优布局，无需优化。" << std::endl;
        }
        
        // 压缩对齐建议
        if (originalLayout.packAlignment == 0) {
            std::cout << "\n压缩对齐建议:" << std::endl;
            std::cout << "- 使用 #pragma pack(n) 可以进一步减小结构体大小" << std::endl;
            std::cout << "- 常见的压缩值: 1, 2, 4, 8" << std::endl;
            std::cout << "- 注意: 过度压缩可能会影响访问性能" << std::endl;
        }
    }
};

// 辅助函数：字符串转DataType
DataType stringToDataType(const std::string& typeStr) {
    if (typeStr == "char") return DataType::CHAR;
    if (typeStr == "short") return DataType::SHORT;
    if (typeStr == "int") return DataType::INT;
    if (typeStr == "long") return DataType::LONG;
    if (typeStr == "long long") return DataType::LONG_LONG;
    if (typeStr == "float") return DataType::FLOAT;
    if (typeStr == "double") return DataType::DOUBLE;
    if (typeStr == "pointer") return DataType::POINTER;
    return DataType::CHAR; // 默认返回char
}

// 交互式用户界面
void interactiveMode() {
    std::cout << "=== 结构体内存布局分析与优化工具 ===" << std::endl;
    
    // 选择架构
    int archChoice;
    std::cout << "\n请选择目标架构:" << std::endl;
    std::cout << "1. 32位" << std::endl;
    std::cout << "2. 64位" << std::endl;
    std::cout << "输入选项 (1/2): ";
    std::cin >> archChoice;
    bool is64Bit = (archChoice == 2);

    // 设置压缩对齐
    int packChoice;
    std::cout << "\n是否启用压缩对齐?" << std::endl;
    std::cout << "1. 否(使用自然对齐)" << std::endl;
    std::cout << "2. 是" << std::endl;
    std::cout << "输入选项 (1/2): ";
    std::cin >> packChoice;
    
    size_t packAlignment = 0;
    if (packChoice == 2) {
        std::cout << "请输入压缩对齐值(1, 2, 4, 8等): ";
        std::cin >> packAlignment;
    }

    // 创建架构配置
    ArchitectureConfig config(is64Bit, packAlignment);

    // 输入成员列表
    std::vector<std::pair<std::string, DataType>> memberList;
    int memberCount;
    std::cout << "\n请输入结构体成员数量: ";
    std::cin >> memberCount;
    std::cin.ignore(); // 忽略换行符

    std::cout << "\n支持的类型: char, short, int, long, long long, float, double, pointer" << std::endl;
    for (int i = 0; i < memberCount; ++i) {
        std::string name, typeStr;
        std::cout << "\n成员 " << i + 1 << ":" << std::endl;
        std::cout << "  名称: ";
        std::cin >> name;
        std::cout << "  类型: ";
        std::cin >> typeStr;
        
        DataType type = stringToDataType(typeStr);
        memberList.emplace_back(name, type);
    }

    // 计算原始布局
    AlignmentCalculator calculator(config);
    StructLayout originalLayout = calculator.calculateLayout(memberList);

    // 计算优化布局
    MemberOptimizer optimizer(config);
    auto optimizedMemberList = optimizer.optimizeMembers(memberList);
    StructLayout optimizedLayout = calculator.calculateLayout(optimizedMemberList);

    // 输出结果
    std::cout << "\n" << std::string(60, '=') << std::endl;
    Visualizer::printLayoutDetails(originalLayout);
    Visualizer::visualizeMemoryLayout(originalLayout);
    Visualizer::printOptimizationSuggestions(originalLayout, optimizedLayout);
}