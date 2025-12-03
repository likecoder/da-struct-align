# Struct Memory Layout Analyzer & Optimizer

一个用C++开发的结构体内存布局分析与优化工具，能够模拟编译器在不同架构下的内存对齐策略，通过输入成员变量列表自动计算内存偏移量与填充字节，并提供直观的可视化展示与空间优化建议。

## 功能特性

### 1. 基础类型系统与架构配置
- 支持标准C++基本数据类型：char, short, int, long, long long, float, double, long double, bool
- 支持指针类型：void*, char*, int*, float*, double*
- 支持32位和64位架构切换，自动调整指针大小
- 每种类型都有预定义的自然对齐属性

### 2. 核心对齐计算引擎
- 根据成员加入顺序计算内存偏移量
- 自动识别并插入填充字节以满足自然对齐要求
- 结构体总大小自动调整以满足最大成员对齐数

### 3. 对齐模数控制
- 支持设置全局压缩对齐数值（如#pragma pack效果）
- 计算时取成员自然对齐值与压缩数值的较小者
- 支持恢复默认对齐（pack=0）

### 4. 智能重排优化算法
- 分析当前成员列表并调整顺序以减少填充字节
- 优化策略：按对齐值降序排序，对齐值相同则按大小降序
- 输出空间占用最小的推荐布局方案

### 5. 内存布局可视化
- 使用ASCII字符绘制条带状内存地图
- 用不同符号区分有效数据区域（#）与填充区域（.）
- 显示详细的成员偏移量报表
- 提供统计信息：总大小、填充字节、填充比例、数据效率

## 支持的类型

| 类型名称         | 32位大小 | 32位对齐 | 64位大小 | 64位对齐 |
|------------------|----------|----------|----------|----------|
| char             | 1        | 1        | 1        | 1        |
| signed char      | 1        | 1        | 1        | 1        |
| unsigned char    | 1        | 1        | 1        | 1        |
| short            | 2        | 2        | 2        | 2        |
| unsigned short   | 2        | 2        | 2        | 2        |
| int              | 4        | 4        | 4        | 4        |
| unsigned int     | 4        | 4        | 4        | 4        |
| long             | 4        | 4        | 8        | 8        |
| unsigned long    | 4        | 4        | 8        | 8        |
| long long        | 8        | 8        | 8        | 8        |
| unsigned long long| 8       | 8        | 8        | 8        |
| float            | 4        | 4        | 4        | 4        |
| double           | 8        | 8        | 8        | 8        |
| long double      | 16       | 16       | 16       | 16       |
| bool             | 1        | 1        | 1        | 1        |
| void*            | 4        | 4        | 8        | 8        |
| char*            | 4        | 4        | 8        | 8        |
| int*             | 4        | 4        | 8        | 8        |
| float*           | 4        | 4        | 8        | 8        |
| double*          | 4        | 4        | 8        | 8        |

## 安装与编译

### 依赖
- C++17编译器（如GCC 7+, Clang 5+, MSVC 2017+）
- CMake 3.10+

### 编译步骤

1. 创建构建目录：
```bash
mkdir build
cd build
```

2. 配置CMake：
```bash
cmake ..
```

3. 编译：
```bash
cmake --build .
```

4. 运行：
```bash
./struct-align
```

## 使用指南

### 主菜单

程序启动后会显示主菜单：

```
┌──────────────────────────────────────────────────────────────┐
│           Struct Memory Layout Analyzer & Optimizer          │
├──────────────────────────────────────────────────────────────┤
│ 1. Set Architecture (32-bit/64-bit)                          │
│ 2. Set Pack Alignment (0 = default)                          │
│ 3. Add Custom Data Type                                      │
│ 4. Analyze Struct Layout                                     │
│ 5. Optimize Struct Layout                                    │
│ 6. Compare Original vs Optimized Layout                      │
│ 7. Show Supported Data Types                                 │
│ 0. Exit                                                      │
└──────────────────────────────────────────────────────────────┘
```

### 使用示例

#### 1. 分析结构体布局

选择选项4，然后输入结构体成员：

```
Enter struct members (name and type):
Example: id int, name char*, age short, salary double

Member name: id
Member type: int
Add another member? (y/n): y
Member name: age
Member type: short
Add another member? (y/n): y
Member name: salary
Member type: double
Add another member? (y/n): y
Member name: name
Member type: char*
Add another member? (y/n): n
```

程序会输出详细的布局报表和可视化：

```
┌──────────────────────────────────────────────────────────────┐
│                    Original Struct Layout                    │
└──────────────────────────────────────────────────────────────┘

┌──────────────────────────────────────────────────────────────┐
│                    Struct Layout Report                      │
├──────────────────────────────────────────────────────────────┤
│ Member  │ Type     │ Offset │ Size │ Padding │ Effective Align │
├─────────┼──────────┼─────────┼──────┼─────────┼────────────────┤
│ id      │ int      │       0 │    4 │       0 │               4 │
│ age     │ short    │       4 │    2 │       2 │               2 │
│ salary  │ double   │       8 │    8 │       0 │               8 │
│ name    │ char*    │      16 │    8 │       0 │               8 │
├─────────┼──────────┼─────────┼──────┼─────────┼────────────────┤
│ Total   │          │       0 │   24 │       2 │                │
└──────────────────────────────────────────────────────────────┘

Statistics:
  Total Size:      24 bytes
  Total Padding:   2 bytes
  Padding Ratio:   8.33%
  Data Efficiency: 91.67%

┌──────────────────────────────────────────────────────────────┐
│                     Memory Layout Visualization              │
├──────────────────────────────────────────────────────────────┤
│ 0x00000000 - 0x00000003 │ [########                                  ] │ id (int)
│ 0x00000004 - 0x00000005 │ [##                                        ] │ age (short)
│ 0x00000006 - 0x00000007 │ [..                                        ] │ Padding
│ 0x00000008 - 0x0000000f │ [################                          ] │ salary (double)
│ 0x00000010 - 0x00000017 │ [################                          ] │ name (char*)
└──────────────────────────────────────────────────────────────┘

Legend:
  #  : Data (22 bytes)
  .  : Padding (2 bytes)
```

#### 2. 优化结构体布局

选择选项5，输入相同的成员，程序会自动优化成员顺序：

```
┌──────────────────────────────────────────────────────────────┐
│                    Optimized Struct Layout                   │
└──────────────────────────────────────────────────────────────┘

┌──────────────────────────────────────────────────────────────┐
│                    Struct Layout Report                      │
├──────────────────────────────────────────────────────────────┤
│ Member  │ Type     │ Offset │ Size │ Padding │ Effective Align │
├─────────┼──────────┼─────────┼──────┼─────────┼────────────────┤
│ salary  │ double   │       0 │    8 │       0 │               8 │
│ name    │ char*    │       8 │    8 │       0 │               8 │
│ id      │ int      │      16 │    4 │       0 │               4 │
│ age     │ short    │      20 │    2 │       2 │               2 │
├─────────┼──────────┼─────────┼──────┼─────────┼────────────────┤
│ Total   │          │       0 │   24 │       2 │                │
└──────────────────────────────────────────────────────────────┘
```

#### 3. 比较原始与优化布局

选择选项6，可以看到详细的比较结果：

```
┌──────────────────────────────────────────────────────────────┐
│              Original vs Optimized Layout Comparison         │
├──────────────────────────────────────────────────────────────┤
│ Metric                  │ Original │ Optimized │ Improvement │
├─────────────────────────┼──────────┼───────────┼─────────────┤
│ Total Size (bytes)      │        24 │        24 │           - │
│ Padding (bytes)         │         2 │         2 │           - │
│ Padding Ratio           │      8.33% │      8.33% │        0.00% │
│ Data Efficiency         │     91.67% │     91.67% │        0.00% │
└─────────────────────────┴──────────┴───────────┴─────────────┘
```

#### 4. 设置压缩对齐

选择选项2，设置pack=2：

```
Enter pack alignment value (0 = default, power of two): 2
Pack alignment set to 2 bytes.
```

然后重新分析结构体，会看到填充减少：

```
Statistics:
  Total Size:      22 bytes
  Total Padding:   0 bytes
  Padding Ratio:   0.00%
  Data Efficiency: 100.00%
```

## 项目结构

```
struct-align-analyzer/
├─ build/                # 构建目录
├─ src/                  # 源代码
│  ├─ main.cpp           # 主程序入口
│  ├─ struct_align.cpp   # 核心功能实现
│  └─ struct_align.h     # 头文件定义
├─ CMakeLists.txt        # CMake配置
└─ README.md             # 项目说明
```

## 技术实现

### 核心类结构

- `StructAlignAnalyzer`：主分析器类，包含所有功能
- `DataType`：数据类型结构体
- `StructMember`：结构体成员结构体
- `StructLayout`：结构体布局信息
- `MemoryBlock`：内存块信息（用于可视化）

### 关键算法

1. **对齐计算**：`align_up()`函数计算下一个对齐地址
2. **布局计算**：`calculate_layout()`方法计算成员偏移量和填充
3. **优化算法**：`optimize()`方法使用排序策略重排成员
4. **可视化**：`visualize_layout()`方法生成ASCII内存地图

## 扩展功能

### 添加自定义类型

选择选项3，可以添加自定义数据类型：

```
Enter custom type name: MyType
Enter size (bytes): 12
Enter alignment (bytes, power of two): 4
Custom type 'MyType' added successfully!
```

## 注意事项

1. 对齐值必须是2的幂
2. 自定义类型的大小不能小于对齐值
3. 压缩对齐值必须是2的幂或0（默认）
4. 程序模拟编译器行为，但实际结果可能因编译器和平台而异

## 许可证

MIT License

## 贡献

欢迎提交Issue和Pull Request来改进这个工具！