# GPR雷达数据解析工具

这是一个用于解析GPR（Ground Penetrating Radar，探地雷达）数据并生成GeoJSON格式输出的C++工具。

## 功能特性

- 📄 解析 `.head` 头文件（元数据信息）
- 📍 解析 `.cor` 坐标文件（GPS定位数据）
- 📊 解析 `.data` 二进制数据文件（雷达采样数据）
- 🌍 生成标准 GeoJSON 格式输出
- 💪 支持大文件处理
- 🐛 完整的调试支持

## 环境配置

- **MinGW64**: D:\Programs\mingw64\bin
- **CMake**: D:\Program Files\CMake\bin
- **C++标准**: C++17

## 快速开始

### 方法 1: 使用命令行

```powershell
# 1. 创建构建目录
mkdir build
cd build

# 2. 配置项目
cmake -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release ..

# 3. 编译
cmake --build .

# 4. 运行程序（使用默认参数）
.\GPRParser.exe

# 5. 使用自定义参数
.\GPRParser.exe gprData 凤栖东路_001_A01 output.geojson
```

### 方法 2: 使用 VS Code

1. 安装 VS Code 扩展：
   - C/C++ (Microsoft)
   - CMake Tools (Microsoft)

2. 打开项目文件夹

3. 按 `Ctrl+Shift+P`，选择 "CMake: Configure"

4. 按 `F7` 或选择 "CMake: Build"

5. 按 `F5` 调试运行，或 `Ctrl+F5` 直接运行

## 使用说明

### 命令行参数

```bash
GPRParser.exe [数据目录] [文件名] [输出文件]
```

**参数说明：**
- `数据目录`：GPR数据文件所在目录（默认：gprData）
- `文件名`：文件名前缀，不含扩展名（默认：凤栖东路_001_A01）
- `输出文件`：输出的GeoJSON文件路径（默认：output.geojson）

### 输入文件格式

程序需要三个同名的文件（扩展名不同）：

1. **`.head` 文件** - 文本格式的头文件
   - 包含采样参数、设备信息等元数据
   - 关键字段：`DATA VERSION`、`SAMPLES`、`LAST TRACE`

2. **`.cor` 文件** - CSV格式的坐标文件
   - 格式：`trace编号,日期,时间,纬度,N,经度,E,高程,M`
   - 包含每个trace的GPS定位信息

3. **`.data` 文件** - 二进制数据文件
   - 包含雷达采样的原始数据
   - 按trace顺序存储

### 输出文件格式

生成的GeoJSON文件包含：

```json
{
  "type": "FeatureCollection",
  "metadata": {
    "dataVersion": 16,
    "samples": 526,
    "lastTrace": 28239,
    ...
  },
  "features": [
    {
      "type": "Feature",
      "geometry": {
        "type": "Point",
        "coordinates": [经度, 纬度, 高程]
      },
      "properties": {
        "traceNumber": 1,
        "date": "2024-09-07",
        "time": "19:34:54:046",
        "elevation": 471.07,
        "traceDataMin": 20,
        "traceDataMax": 235,
        "traceDataAvg": 127.5
      }
    },
    ...
  ]
}
```

## 项目结构

```
gpr/
├── CMakeLists.txt           # CMake 配置文件
├── include/
│   └── GPRParser.h          # GPR解析器头文件
├── src/
│   ├── main.cpp             # 主程序
│   └── GPRParser.cpp        # GPR解析器实现
├── gprData/                 # GPR数据文件目录
│   ├── 凤栖东路_001_A01.head
│   ├── 凤栖东路_001_A01.cor
│   └── 凤栖东路_001_A01.data
├── build/                   # 构建目录
├── .vscode/                 # VS Code 配置
│   ├── settings.json
│   ├── launch.json
│   └── tasks.json
├── README.md
└── 调试指南.md
```

## 调试

详细的调试说明请参考 [调试指南.md](调试指南.md)

快速调试步骤：
1. 在代码中设置断点（点击行号左侧）
2. 按 `F5` 开始调试
3. 使用 `F10`（单步跳过）和 `F11`（单步进入）调试

## 示例

```powershell
# 解析示例数据
cd build
.\GPRParser.exe ..\gprData 凤栖东路_001_A01 result.geojson
```

输出示例：
```
========================================
  GPR雷达数据解析工具 v1.0
========================================

配置信息:
  数据目录: gprData
  文件名: 凤栖东路_001_A01
  输出文件: output.geojson

开始解析GPR数据...
✓ 头文件解析成功
  - DATA VERSION: 16
  - SAMPLES: 526
  - LAST TRACE: 28239
✓ 坐标文件解析成功，共 4759 个坐标点
✓ 数据文件解析成功，共 28239 个trace

开始生成GeoJSON文件...
✓ GeoJSON文件生成成功: output.geojson
  总要素数: 4759

========================================
✓ 处理完成！
========================================
```

## 常见问题

### 1. 中文路径/文件名乱码

确保在编译时使用了 UTF-8 编码支持（已在CMakeLists.txt中配置）。

### 2. 文件读取失败

检查：
- 文件路径是否正确
- 文件是否存在
- 是否有读取权限

### 3. 内存不足

对于超大文件，可能需要分批处理。可以修改代码实现流式处理。

## 许可证

MIT License

## 作者

GPR Data Analysis Tool

