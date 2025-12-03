#include <iostream>
#include <vector>
#include "struct_align_analyzer.cpp"

void testBasicTypes() {
    std::cout << "=== 测试基础类型大小 ===" << std::endl;
    
    ArchitectureConfig config32(false);
    ArchitectureConfig config64(true);
    
    std::cout << "32位架构:" << std::endl;
    std::cout << "char: " << config32.getTypeSize(DataType::CHAR) << "字节, 对齐: " << config32.getTypeAlignment(DataType::CHAR) << std::endl;
    std::cout << "short: " << config32.getTypeSize(DataType::SHORT) << "字节, 对齐: " << config32.getTypeAlignment(DataType::SHORT) << std::endl;
    std::cout << "int: " << config32.getTypeSize(DataType::INT) << "字节, 对齐: " << config32.getTypeAlignment(DataType::INT) << std::endl;
    std::cout << "long: " << config32.getTypeSize(DataType::LONG) << "字节, 对齐: " << config32.getTypeAlignment(DataType::LONG) << std::endl;
    std::cout << "pointer: " << config32.getTypeSize(DataType::POINTER) << "字节, 对齐: " << config32.getTypeAlignment(DataType::POINTER) << std::endl;
    
    std::cout << "\n64位架构:" << std::endl;
    std::cout << "char: " << config64.getTypeSize(DataType::CHAR) << "字节, 对齐: " << config64.getTypeAlignment(DataType::CHAR) << std::endl;
    std::cout << "short: " << config64.getTypeSize(DataType::SHORT) << "字节, 对齐: " << config64.getTypeAlignment(DataType::SHORT) << std::endl;
    std::cout << "int: " << config64.getTypeSize(DataType::INT) << "字节, 对齐: " << config64.getTypeAlignment(DataType::INT) << std::endl;
    std::cout << "long: " << config64.getTypeSize(DataType::LONG) << "字节, 对齐: " << config64.getTypeAlignment(DataType::LONG) << std::endl;
    std::cout << "pointer: " << config64.getTypeSize(DataType::POINTER) << "字节, 对齐: " << config64.getTypeAlignment(DataType::POINTER) << std::endl;
}

void testSimpleStruct() {
    std::cout << "\n=== 测试简单结构体 ===" << std::endl;
    
    ArchitectureConfig config64(true);
    std::vector<std::pair<std::string, DataType>> members = {
        {"a", DataType::CHAR},
        {"b", DataType::INT},
        {"c", DataType::SHORT}
    };
    
    AlignmentCalculator calculator(config64);
    StructLayout layout = calculator.calculateLayout(members);
    
    Visualizer::printLayoutDetails(layout);
    Visualizer::visualizeMemoryLayout(layout);
    
    // 验证计算结果
    std::cout << "\n验证结果:" << std::endl;
    std::cout << "预期总大小: 12字节, 实际: " << layout.totalSize << "字节" << std::endl;
    std::cout << "预期总填充: 5字节, 实际: " << layout.totalPadding << "字节" << std::endl;
}

void testPackedStruct() {
    std::cout << "\n=== 测试压缩对齐结构体 ===" << std::endl;
    
    // 测试不同的压缩对齐值
    for (size_t pack : {1, 2, 4, 8}) {
        std::cout << "\n压缩对齐值: " << pack << std::endl;
        ArchitectureConfig config(true, pack);
        std::vector<std::pair<std::string, DataType>> members = {
            {"a", DataType::CHAR},
            {"b", DataType::INT},
            {"c", DataType::SHORT}
        };
        
        AlignmentCalculator calculator(config);
        StructLayout layout = calculator.calculateLayout(members);
        
        std::cout << "  总大小: " << layout.totalSize << "字节" << std::endl;
        std::cout << "  总填充: " << layout.totalPadding << "字节" << std::endl;
    }
}

void testOptimization() {
    std::cout << "\n=== 测试智能优化算法 ===" << std::endl;
    
    ArchitectureConfig config64(true);
    std::vector<std::pair<std::string, DataType>> members = {
        {"a", DataType::CHAR},
        {"b", DataType::INT},
        {"c", DataType::SHORT},
        {"d", DataType::CHAR},
        {"e", DataType::LONG_LONG}
    };
    
    // 原始布局
    AlignmentCalculator calculator(config64);
    StructLayout originalLayout = calculator.calculateLayout(members);
    std::cout << "原始布局大小: " << originalLayout.totalSize << "字节" << std::endl;
    std::cout << "原始填充字节: " << originalLayout.totalPadding << "字节" << std::endl;
    
    // 优化布局
    MemberOptimizer optimizer(config64);
    auto optimizedMembers = optimizer.optimizeMembers(members);
    StructLayout optimizedLayout = calculator.calculateLayout(optimizedMembers);
    
    std::cout << "优化后大小: " << optimizedLayout.totalSize << "字节" << std::endl;
    std::cout << "优化后填充: " << optimizedLayout.totalPadding << "字节" << std::endl;
    std::cout << "节省空间: " << (originalLayout.totalSize - optimizedLayout.totalSize) << "字节" << std::endl;
    
    // 显示优化后的顺序
    std::cout << "\n优化后的成员顺序:" << std::endl;
    for (const auto& member : optimizedMembers) {
        std::cout << "  " << member.first << " (" << config64.getTypeName(member.second) << ")" << std::endl;
    }
}

void testPointerSizes() {
    std::cout << "\n=== 测试指针大小 ===" << std::endl;
    
    ArchitectureConfig config32(false);
    ArchitectureConfig config64(true);
    
    std::vector<std::pair<std::string, DataType>> members = {
        {"ptr1", DataType::POINTER},
        {"ptr2", DataType::POINTER},
        {"data", DataType::INT}
    };
    
    AlignmentCalculator calc32(config32);
    StructLayout layout32 = calc32.calculateLayout(members);
    std::cout << "32位架构总大小: " << layout32.totalSize << "字节" << std::endl;
    
    AlignmentCalculator calc64(config64);
    StructLayout layout64 = calc64.calculateLayout(members);
    std::cout << "64位架构总大小: " << layout64.totalSize << "字节" << std::endl;
}

int main() {
    std::cout << "=== 结构体内存布局分析工具 - 测试套件 ===" << std::endl;
    
    testBasicTypes();
    testSimpleStruct();
    testPackedStruct();
    testOptimization();
    testPointerSizes();
    
    std::cout << "\n=== 所有测试完成 ===" << std::endl;
    return 0;
}