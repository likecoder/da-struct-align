#include "struct_align.h"
#include <iostream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

// 显示菜单
void show_menu() {
    cout << endl;
    cout << "┌──────────────────────────────────────────────────────────────┐" << endl;
    cout << "│           Struct Memory Layout Analyzer & Optimizer          │" << endl;
    cout << "├──────────────────────────────────────────────────────────────┤" << endl;
    cout << "│ 1. Set Architecture (32-bit/64-bit)                          │" << endl;
    cout << "│ 2. Set Pack Alignment (0 = default)                          │" << endl;
    cout << "│ 3. Add Custom Data Type                                      │" << endl;
    cout << "│ 4. Analyze Struct Layout                                     │" << endl;
    cout << "│ 5. Optimize Struct Layout                                    │" << endl;
    cout << "│ 6. Compare Original vs Optimized Layout                      │" << endl;
    cout << "│ 7. Show Supported Data Types                                 │" << endl;
    cout << "│ 0. Exit                                                      │" << endl;
    cout << "└──────────────────────────────────────────────────────────────┘" << endl;
    cout << endl;
    cout << "Enter your choice: ";
}

// 获取用户输入的结构体成员
vector<pair<string, string>> get_struct_members(const StructAlignAnalyzer& analyzer) {
    vector<pair<string, string>> members;
    string name, type;
    char add_more = 'y';
    
    cout << endl;
    cout << "Enter struct members (name and type):" << endl;
    cout << "Example: id int, name char*, age short, salary double" << endl;
    cout << endl;
    
    while (tolower(add_more) == 'y') {
        cout << "Member name: ";
        cin >> name;
        
        cout << "Member type: ";
        cin >> type;
        
        // 验证类型是否存在
        if (!analyzer.is_type_exists(type)) {
            cout << "Error: Unknown data type '" << type << "'!" << endl;
            cout << "Use option 7 to see supported types." << endl;
            continue;
        }
        
        members.emplace_back(name, type);
        
        cout << "Add another member? (y/n): ";
        cin >> add_more;
        
        // 清除输入缓冲区
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    
    return members;
}

// 显示支持的数据类型
void show_supported_types(const StructAlignAnalyzer& analyzer) {
    cout << endl;
    cout << "┌──────────────────────────────────────────────────────────────┐" << endl;
    cout << "│                    Supported Data Types                      │" << endl;
    cout << "├──────────────────────────────────────────────────────────────┤" << endl;
    cout << "│ Type Name       │ Size (bytes) │ Alignment (bytes)           │" << endl;
    cout << "├─────────────────┼──────────────┼────────────────────────────┤" << endl;
    
    // 基本类型列表
    vector<string> type_names = {
        "char", "signed char", "unsigned char",
        "short", "unsigned short",
        "int", "unsigned int",
        "long", "unsigned long",
        "long long", "unsigned long long",
        "float", "double", "long double",
        "bool",
        "void*", "char*", "int*", "float*", "double*"
    };
    
    for (const auto& type_name : type_names) {
        if (analyzer.is_type_exists(type_name)) {
            DataType type = analyzer.get_type(type_name);
            cout << "│ " << left << setw(15) << type_name << " │ ";
            cout << right << setw(12) << type.size << " │ ";
            cout << right << setw(24) << type.alignment << " │" << endl;
        }
    }
    
    cout << "└─────────────────┴──────────────┴────────────────────────────┘" << endl;
    cout << endl;
}

// 设置架构
void set_architecture(StructAlignAnalyzer& analyzer) {
    int choice;
    cout << endl;
    cout << "Select Architecture:" << endl;
    cout << "1. 32-bit (x86)" << endl;
    cout << "2. 64-bit (x86_64)" << endl;
    cout << "Enter choice: ";
    cin >> choice;
    
    switch (choice) {
        case 1:
            analyzer.set_architecture(Architecture::X86_32);
            cout << "Architecture set to 32-bit." << endl;
            break;
        case 2:
            analyzer.set_architecture(Architecture::X86_64);
            cout << "Architecture set to 64-bit." << endl;
            break;
        default:
            cout << "Invalid choice! Architecture remains unchanged." << endl;
    }
}

// 设置压缩对齐
void set_pack_alignment(StructAlignAnalyzer& analyzer) {
    size_t pack;
    cout << endl;
    cout << "Enter pack alignment value (0 = default, power of two): ";
    cin >> pack;
    
    try {
        analyzer.set_pack_alignment(pack);
        if (pack == 0) {
            cout << "Pack alignment disabled (using default alignment)." << endl;
        } else {
            cout << "Pack alignment set to " << pack << " bytes." << endl;
        }
    } catch (const invalid_argument& e) {
        cout << "Error: " << e.what() << endl;
    }
}

// 添加自定义类型
void add_custom_type(StructAlignAnalyzer& analyzer) {
    string name;
    size_t size, alignment;
    
    cout << endl;
    cout << "Enter custom type name: ";
    cin >> name;
    
    cout << "Enter size (bytes): ";
    cin >> size;
    
    cout << "Enter alignment (bytes, power of two): ";
    cin >> alignment;
    
    try {
        analyzer.add_custom_type(name, size, alignment);
        cout << "Custom type '" << name << "' added successfully!" << endl;
    } catch (const invalid_argument& e) {
        cout << "Error: " << e.what() << endl;
    }
}

// 分析结构体布局
void analyze_struct(StructAlignAnalyzer& analyzer) {
    vector<pair<string, string>> members = get_struct_members(analyzer);
    
    if (members.empty()) {
        cout << "No members added!" << endl;
        return;
    }
    
    try {
        StructLayout layout = analyzer.analyze(members);
        
        cout << endl;
        cout << "┌──────────────────────────────────────────────────────────────┐" << endl;
        cout << "│                    Original Struct Layout                    │" << endl;
        cout << "└──────────────────────────────────────────────────────────────┘" << endl;
        
        analyzer.print_report(layout);
        analyzer.visualize_layout(layout);
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
}

// 优化结构体布局
void optimize_struct(StructAlignAnalyzer& analyzer) {
    vector<pair<string, string>> members = get_struct_members(analyzer);
    
    if (members.empty()) {
        cout << "No members added!" << endl;
        return;
    }
    
    try {
        StructLayout optimized_layout = analyzer.optimize(members);
        
        cout << endl;
        cout << "┌──────────────────────────────────────────────────────────────┐" << endl;
        cout << "│                    Optimized Struct Layout                   │" << endl;
        cout << "└──────────────────────────────────────────────────────────────┘" << endl;
        
        analyzer.print_report(optimized_layout);
        analyzer.visualize_layout(optimized_layout);
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
}

// 比较原始和优化后的布局
void compare_layouts(StructAlignAnalyzer& analyzer) {
    vector<pair<string, string>> members = get_struct_members(analyzer);
    
    if (members.empty()) {
        cout << "No members added!" << endl;
        return;
    }
    
    try {
        StructLayout original_layout = analyzer.analyze(members);
        StructLayout optimized_layout = analyzer.optimize(members);
        
        cout << endl;
        cout << "┌──────────────────────────────────────────────────────────────┐" << endl;
        cout << "│              Original vs Optimized Layout Comparison         │" << endl;
        cout << "├──────────────────────────────────────────────────────────────┤" << endl;
        cout << "│ Metric                  │ Original │ Optimized │ Improvement │" << endl;
        cout << "├─────────────────────────┼──────────┼───────────┼─────────────┤" << endl;
        
        // 总大小比较
        cout << "│ Total Size (bytes)      │ " << setw(8) << original_layout.total_size << " │ " << setw(9) << optimized_layout.total_size << " │ ";
        if (optimized_layout.total_size < original_layout.total_size) {
            cout << setw(11) << (original_layout.total_size - optimized_layout.total_size) << " bytes │" << endl;
        } else {
            cout << setw(11) << "-" << " │" << endl;
        }
        
        // 填充比较
        cout << "│ Padding (bytes)         │ " << setw(8) << original_layout.total_padding << " │ " << setw(9) << optimized_layout.total_padding << " │ ";
        if (optimized_layout.total_padding < original_layout.total_padding) {
            cout << setw(11) << (original_layout.total_padding - optimized_layout.total_padding) << " bytes │" << endl;
        } else {
            cout << setw(11) << "-" << " │" << endl;
        }
        
        // 填充比例比较
        double original_ratio = (static_cast<double>(original_layout.total_padding) / original_layout.total_size) * 100;
        double optimized_ratio = (static_cast<double>(optimized_layout.total_padding) / optimized_layout.total_size) * 100;
        
        cout << "│ Padding Ratio           │ " << setw(7) << fixed << setprecision(2) << original_ratio << "% │ " << setw(8) << fixed << setprecision(2) << optimized_ratio << "% │ ";
        if (optimized_ratio < original_ratio) {
            cout << setw(10) << fixed << setprecision(2) << (original_ratio - optimized_ratio) << "% │" << endl;
        } else {
            cout << setw(11) << "-" << " │" << endl;
        }
        
        // 数据效率比较
        double original_efficiency = 100 - original_ratio;
        double optimized_efficiency = 100 - optimized_ratio;
        
        cout << "│ Data Efficiency         │ " << setw(7) << fixed << setprecision(2) << original_efficiency << "% │ " << setw(8) << fixed << setprecision(2) << optimized_efficiency << "% │ ";
        if (optimized_efficiency > original_efficiency) {
            cout << setw(10) << fixed << setprecision(2) << (optimized_efficiency - original_efficiency) << "% │" << endl;
        } else {
            cout << setw(11) << "-" << " │" << endl;
        }
        
        cout << "└─────────────────────────┴──────────┴───────────┴─────────────┘" << endl;
        cout << endl;
        
        // 显示优化后的布局
        cout << "Optimized Member Order:" << endl;
        for (const auto& member : optimized_layout.members) {
            cout << "  " << member.name << " (" << member.type.name << ")" << endl;
        }
        cout << endl;
        
        // 显示优化后的可视化
        analyzer.visualize_layout(optimized_layout);
        
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
}

int main() {
    // 默认使用64位架构，不压缩对齐
    StructAlignAnalyzer analyzer(Architecture::X86_64, 0);
    int choice;
    
    while (true) {
        show_menu();
        cin >> choice;
        
        // 清除输入缓冲区
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        switch (choice) {
            case 0:
                cout << "Exiting program..." << endl;
                return 0;
            case 1:
                set_architecture(analyzer);
                break;
            case 2:
                set_pack_alignment(analyzer);
                break;
            case 3:
                add_custom_type(analyzer);
                break;
            case 4:
                analyze_struct(analyzer);
                break;
            case 5:
                optimize_struct(analyzer);
                break;
            case 6:
                compare_layouts(analyzer);
                break;
            case 7:
                show_supported_types(analyzer);
                break;
            default:
                cout << "Invalid choice! Please try again." << endl;
        }
        
        // 按回车键继续
        cout << "Press Enter to continue...";
        cin.get();
    }
    
    return 0;
}