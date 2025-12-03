#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>

using namespace std;

// 基础类型定义
struct Type {
    string name;
    size_t size;
    size_t align;
};

// 成员变量定义
struct Member {
    string name;
    Type type;
    size_t offset;
    size_t padding_before;
};

// 结构体定义
struct StructLayout {
    vector<Member> members;
    size_t total_size;
    size_t max_align;
};

// 类型系统管理
class TypeSystem {
private:
    vector<Type> types;
public:
    TypeSystem(bool is_64bit) {
        // 添加标准C++基本数据类型
        addType("bool", 1, 1);
        addType("char", 1, 1);
        addType("short", 2, 2);
        addType("int", 4, 4);
        addType("long", is_64bit ? 8 : 4, is_64bit ? 8 : 4);
        addType("long long", 8, 8);
        addType("float", 4, 4);
        addType("double", 8, 8);
        addType("long double", 16, 16);
        
        // 指针类型
        string ptr_suffix = is_64bit ? "* (64bit)" : "* (32bit)";
        addType("void" + ptr_suffix, is_64bit ? 8 : 4, is_64bit ? 8 : 4);
        addType("char" + ptr_suffix, is_64bit ? 8 : 4, is_64bit ? 8 : 4);
        addType("int" + ptr_suffix, is_64bit ? 8 : 4, is_64bit ? 8 : 4);
        addType("long" + ptr_suffix, is_64bit ? 8 : 4, is_64bit ? 8 : 4);
        addType("long long" + ptr_suffix, is_64bit ? 8 : 4, is_64bit ? 8 : 4);
        addType("float" + ptr_suffix, is_64bit ? 8 : 4, is_64bit ? 8 : 4);
        addType("double" + ptr_suffix, is_64bit ? 8 : 4, is_64bit ? 8 : 4);
    }
    
    void addType(const string& name, size_t size, size_t align) {
        types.push_back({name, size, align});
    }
    
    Type getType(const string& name) const {
        for (const auto& type : types) {
            if (type.name == name) {
                return type;
            }
        }
        throw runtime_error("Type not found: " + name);
    }
    
    void listTypes() const {
        cout << "Available types:\n";
        cout << setw(20) << left << "Name" << setw(10) << "Size" << setw(10) << "Align" << endl;
        cout << string(40, '-') << endl;
        for (const auto& type : types) {
            cout << setw(20) << left << type.name << setw(10) << type.size << setw(10) << type.align << endl;
        }
    }
};

// 对齐计算引擎
class AlignmentEngine {
private:
    size_t pack_align;
public:
    AlignmentEngine(size_t pack = 0) : pack_align(pack) {}
    
    void setPackAlign(size_t align) {
        pack_align = align;
    }
    
    size_t getEffectiveAlign(size_t natural_align) const {
        if (pack_align == 0 || natural_align < pack_align) {
            return natural_align;
        }
        return pack_align;
    }
    
    StructLayout calculateLayout(const vector<pair<string, string>>& member_list, const TypeSystem& type_system) const {
        StructLayout layout;
        size_t current_offset = 0;
        size_t max_align = 1;
        
        for (const auto& member_pair : member_list) {
            string member_name = member_pair.first;
            Type member_type = type_system.getType(member_pair.second);
            
            size_t effective_align = getEffectiveAlign(member_type.align);
            
            // 计算需要的填充字节
            size_t padding_before = 0;
            if (current_offset % effective_align != 0) {
                padding_before = effective_align - (current_offset % effective_align);
            }
            
            // 更新偏移量
            size_t member_offset = current_offset + padding_before;
            
            // 添加成员
            layout.members.push_back({member_name, member_type, member_offset, padding_before});
            
            // 更新当前偏移量和最大对齐数
            current_offset = member_offset + member_type.size;
            max_align = max(max_align, effective_align);
        }
        
        // 最后调整结构体总大小以满足最大对齐数
        if (current_offset % max_align != 0) {
            current_offset += max_align - (current_offset % max_align);
        }
        
        layout.total_size = current_offset;
        layout.max_align = max_align;
        
        return layout;
    }
};

// 智能重排优化算法
class LayoutOptimizer {
public:
    vector<pair<string, string>> optimize(const vector<pair<string, string>>& member_list, const TypeSystem& type_system, const AlignmentEngine& align_engine) const {
        vector<pair<string, string>> optimized_list = member_list;
        
        // 按照类型大小降序排序（基本优化策略）
        sort(optimized_list.begin(), optimized_list.end(), [&](const pair<string, string>& a, const pair<string, string>& b) {
            Type type_a = type_system.getType(a.second);
            Type type_b = type_system.getType(b.second);
            
            size_t align_a = align_engine.getEffectiveAlign(type_a.align);
            size_t align_b = align_engine.getEffectiveAlign(type_b.align);
            
            // 优先按照对齐数降序，然后按照大小降序
            if (align_a != align_b) {
                return align_a > align_b;
            }
            return type_a.size > type_b.size;
        });
        
        return optimized_list;
    }
};

// 内存布局可视化
class LayoutVisualizer {
public:
    void visualize(const StructLayout& layout) const {
        cout << "\nMemory Layout Visualization:\n";
        cout << string(layout.total_size * 2 + 4, '-') << endl;
        
        size_t current_pos = 0;
        for (const auto& member : layout.members) {
            // 绘制填充区域
            if (member.padding_before > 0) {
                cout << "|";
                for (size_t i = 0; i < member.padding_before; ++i) {
                    cout << "..";
                }
                cout << "| (Padding: " << member.padding_before << " bytes)" << endl;
                current_pos += member.padding_before;
            }
            
            // 绘制成员数据区域
            cout << "|";
            for (size_t i = 0; i < member.type.size; ++i) {
                cout << "XX";
            }
            cout << "| " << member.name << " (" << member.type.name << ")" << endl;
            current_pos += member.type.size;
        }
        
        // 绘制结构体末尾的填充
        size_t total_data_size = 0;
        size_t total_padding = 0;
        for (const auto& member : layout.members) {
            total_data_size += member.type.size;
            total_padding += member.padding_before;
        }
        size_t trailing_padding = layout.total_size - total_data_size - total_padding;
        if (trailing_padding > 0) {
            cout << "|";
            for (size_t i = 0; i < trailing_padding; ++i) {
                cout << "..";
            }
            cout << "| (Trailing Padding: " << trailing_padding << " bytes)" << endl;
        }
        
        cout << string(layout.total_size * 2 + 4, '-') << endl;
        
        // 打印详细报表
        cout << "\nDetailed Layout Report:\n";
        cout << setw(20) << left << "Member" << setw(20) << "Type" << setw(10) << "Offset" << setw(10) << "Size" << setw(15) << "Padding Before" << endl;
        cout << string(75, '-') << endl;
        for (const auto& member : layout.members) {
            cout << setw(20) << left << member.name << setw(20) << member.type.name << setw(10) << member.offset << setw(10) << member.type.size << setw(15) << member.padding_before << endl;
        }
        cout << string(75, '-') << endl;
        cout << setw(20) << left << "Total Data Size:" << setw(55) << right << total_data_size << " bytes" << endl;
        cout << setw(20) << left << "Total Padding:" << setw(55) << right << (total_padding + trailing_padding) << " bytes" << endl;
        cout << setw(20) << left << "Struct Size:" << setw(55) << right << layout.total_size << " bytes" << endl;
        cout << setw(20) << left << "Max Alignment:" << setw(55) << right << layout.max_align << " bytes" << endl;
    }
};

// 主程序
int main() {
    cout << "==========================================" << endl;
    cout << "    Struct Memory Layout Analyzer v1.0  " << endl;
    cout << "==========================================\n" << endl;
    
    // 选择运行模式
    cout << "Select run mode:\n";
    cout << "1. Interactive mode\n";
    cout << "2. Test mode\n";
    cout << "Enter choice (1-2): ";
    int mode_choice;
    cin >> mode_choice;
    
    bool is_64bit;
    size_t pack_align = 0;
    vector<pair<string, string>> member_list;
    
    if (mode_choice == 1) {
        // 交互式模式
        // 选择架构
        cout << "\nSelect target architecture:\n";
        cout << "1. 32-bit\n";
        cout << "2. 64-bit\n";
        cout << "Enter choice (1-2): ";
        int arch_choice;
        cin >> arch_choice;
        is_64bit = (arch_choice == 2);
        
        // 选择是否设置pack对齐
        cout << "\nSet pack alignment? (y/n): ";
        char pack_choice;
        cin >> pack_choice;
        if (pack_choice == 'y' || pack_choice == 'Y') {
            cout << "Enter pack alignment value (1, 2, 4, 8, 16): ";
            cin >> pack_align;
        }
        
        // 输入成员变量
        cout << "\nEnter member variables (name type, enter 'done' to finish):\n";
        while (true) {
            string name, type;
            cin >> name;
            if (name == "done") {
                break;
            }
            cin >> type;
            member_list.emplace_back(name, type);
        }
        
        if (member_list.empty()) {
            cout << "No members entered. Exiting...\n";
            return 0;
        }
    } else {
        // 测试模式
        is_64bit = true; // 默认64位
        pack_align = 0; // 默认不设置pack
        
        // 添加测试成员
        member_list.emplace_back("a", "char");
        member_list.emplace_back("b", "int");
        member_list.emplace_back("c", "short");
        member_list.emplace_back("d", "double");
        
        cout << "\nTest mode activated with default settings:\n";
        cout << "- Architecture: 64-bit\n";
        cout << "- Pack alignment: default\n";
        cout << "- Test members: a(char), b(int), c(short), d(double)\n\n";
    }
    
    // 初始化类型系统
    TypeSystem type_system(is_64bit);
    
    // 初始化对齐引擎和优化器
    AlignmentEngine align_engine(pack_align);
    LayoutOptimizer optimizer;
    LayoutVisualizer visualizer;
    
    // 显示可用类型（仅在交互式模式下）
    if (mode_choice == 1) {
        cout << "\n";
        type_system.listTypes();
    }
    
    // 计算原始布局
    cout << "\n==========================================" << endl;
    cout << "              Original Layout             " << endl;
    cout << "==========================================" << endl;
    StructLayout original_layout = align_engine.calculateLayout(member_list, type_system);
    visualizer.visualize(original_layout);
    
    // 优化布局
    cout << "\n==========================================" << endl;
    cout << "              Optimized Layout            " << endl;
    cout << "==========================================" << endl;
    vector<pair<string, string>> optimized_list = optimizer.optimize(member_list, type_system, align_engine);
    StructLayout optimized_layout = align_engine.calculateLayout(optimized_list, type_system);
    visualizer.visualize(optimized_layout);
    
    // 计算空间节省
    size_t original_padding = original_layout.total_size;
    size_t optimized_padding = optimized_layout.total_size;
    for (const auto& member : original_layout.members) {
        original_padding -= member.type.size;
    }
    for (const auto& member : optimized_layout.members) {
        optimized_padding -= member.type.size;
    }
    
    cout << "\n==========================================" << endl;
    cout << "              Optimization Result         " << endl;
    cout << "==========================================\n";
    cout << "Original Padding: " << original_padding << " bytes\n";
    cout << "Optimized Padding: " << optimized_padding << " bytes\n";
    cout << "Space Saved: " << (original_padding - optimized_padding) << " bytes (";
    if (original_padding > 0) {
        cout << fixed << setprecision(1) << ((double)(original_padding - optimized_padding) / original_padding * 100);
    } else {
        cout << "100.0";
    }
    cout << "% reduction)\n";
    
    // 输出优化建议
    cout << "\nOptimization Suggestions:\n";
    if (optimized_padding < original_padding) {
        cout << "- Reorder members as shown in the optimized layout to reduce padding.\n";
        cout << "- The optimized order is: ";
        for (size_t i = 0; i < optimized_list.size(); ++i) {
            if (i > 0) {
                cout << ", ";
            }
            cout << optimized_list[i].first << " (" << optimized_list[i].second << ")";
        }
        cout << "\n";
    } else {
        cout << "- The current layout is already optimal. No reordering needed.\n";
    }
    
    if (pack_align == 0) {
        cout << "- Consider using #pragma pack to reduce struct size if memory is critical.\n";
    } else {
        cout << "- You are currently using pack alignment of " << pack_align << " bytes.\n";
    }
    
    cout << "\n==========================================\n";
    
    return 0;
}
