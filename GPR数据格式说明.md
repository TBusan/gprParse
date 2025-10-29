# GPR数据格式说明

本文档详细说明GPR雷达数据文件的格式和解析方法。

## 文件概述

GPR数据由三个文件组成：
- `.head` - 头文件（文本格式）
- `.cor` - 坐标文件（CSV格式）
- `.data` - 数据文件（二进制格式）

## 1. HEAD文件格式 (.head)

### 文件格式
纯文本文件，每行一个键值对，格式为 `KEY:VALUE`

### 示例
```
HEADER VERSION:10
DATA VERSION:16
DATE:2024-09-08
START TIME:03:34:51
STOP TIME:03:39:46
ANTENNA:450 MHz
ANTENNA SEPARATION:0.250
SAMPLES:526
SIGNAL POSITION:14
CLIPPED SAMPLES:0
RUNS:32
MAX STACKS:512
AUTOSTACKS:1
FREQUENCY:5120.000
TIMEWINDOW:116.211
LAST TRACE:28239
TRIG SOURCE:wheel
TIME INTERVAL:0.050000
DISTANCE INTERVAL:0.049319
USER DISTANCE INTERVAL:0.050000
STOP POSITION:1392.717238
WHEEL NAME:changchengpao0717
WHEEL CALIBRATION:425.8000000000
ZERO LEVEL:40
SOIL VELOCITY:100.000000
PREPROCESSING:0
OPERATOR COMMENT:_
ANTENNA F/W:48001271
ANTENNA H/W:0
ANTENNA FPGA:CA75
ANTENNA SERIAL:2066
SOFTWARE VERSION:T 1.3.03
POSITIONING:2
CHANNELS:14
CHANNEL CONFIGURATION:T1 - R1
CH_X_OFFSET:-0.685000
CH_Y_OFFSET:-1.300000
POSITION POLE HEIGHT:0.000000
```

### 关键字段说明

| 字段 | 类型 | 说明 |
|------|------|------|
| HEADER VERSION | int | 头文件版本号 |
| DATA VERSION | int | 数据版本号（重要！影响数据解析） |
| SAMPLES | int | 每个trace的采样点数 |
| LAST TRACE | int | 总trace数量 |
| FREQUENCY | double | 采样频率（MHz） |
| TIME INTERVAL | double | 时间间隔 |
| DISTANCE INTERVAL | double | 距离间隔（米） |
| ANTENNA | string | 天线规格 |

### DATA VERSION说明

- **版本8**：8位数据（1字节/样本）
- **版本16**：16位数据（2字节/样本）
- **版本32**：32位浮点数据（4字节/样本）

## 2. COR文件格式 (.cor)

### 文件格式
CSV格式，每行代表一个trace的坐标信息

### 字段说明
```
trace编号,日期,时间,纬度,纬度方向,经度,经度方向,高程,单位
```

### 示例
```csv
1,2024-09-07,19:34:54:046,311586.218848108,N,3782985.20347218,E,471.07,M
3,2024-09-07,19:34:54:203,311586.108610853,N,3782985.3861194,E,471.072,M
4,2024-09-07,19:34:54:250,311585.025933384,N,3782985.45130359,E,471.066,M
```

### 字段详解

| 字段位置 | 字段名 | 类型 | 说明 | 示例 |
|---------|--------|------|------|------|
| 0 | Trace编号 | int | 对应.data文件中的trace序号 | 1 |
| 1 | 日期 | string | YYYY-MM-DD格式 | 2024-09-07 |
| 2 | 时间 | string | HH:MM:SS:mmm格式 | 19:34:54:046 |
| 3 | 纬度 | double | 十进制度数 | 311586.218848108 |
| 4 | 纬度方向 | char | N（北）或S（南） | N |
| 5 | 经度 | double | 十进制度数 | 3782985.20347218 |
| 6 | 经度方向 | char | E（东）或W（西） | E |
| 7 | 高程 | double | 海拔高度 | 471.07 |
| 8 | 单位 | char | M（米） | M |

### 注意事项

1. **Trace编号不连续**：并非所有trace都有GPS坐标记录
2. **坐标系统**：需要根据实际情况确定坐标系（WGS84、GCJ02等）
3. **时间戳**：毫秒级精度

## 3. DATA文件格式 (.data)

### 文件格式
二进制文件，按trace顺序存储采样数据

### 数据结构

```
[Trace 1 数据][Trace 2 数据][Trace 3 数据]...[Trace N 数据]
```

每个Trace的数据结构：
```
[Sample 1][Sample 2][Sample 3]...[Sample M]
```

### 数据类型（由DATA VERSION决定）

**DATA VERSION 16（本例）：**
- 每个样本：2字节（16位整数）
- 字节顺序：小端序（Little-Endian）
- 值范围：0-65535（无符号）或 -32768到32767（有符号）

**计算方法：**
```
每个trace的字节数 = SAMPLES × (DATA VERSION / 8)
文件总大小 ≈ LAST TRACE × 每个trace的字节数
```

**示例计算：**
```
SAMPLES = 526
DATA VERSION = 16
LAST TRACE = 28239

每个trace字节数 = 526 × 2 = 1052 字节
预期文件大小 = 28239 × 1052 ≈ 29.7 MB
```

### 读取方法（C++示例）

```cpp
// DATA VERSION 16的读取示例
std::ifstream file("data.data", std::ios::binary);

int samplesPerTrace = 526;  // 从.head读取
int bytesPerSample = 2;     // DATA VERSION / 8
int bytesPerTrace = samplesPerTrace * bytesPerSample;

std::vector<uint16_t> traceData(samplesPerTrace);

// 读取一个trace
file.read(reinterpret_cast<char*>(traceData.data()), bytesPerTrace);

// traceData[0] 是第一个样本值
// traceData[525] 是最后一个样本值
```

## 4. 数据关系

### Trace编号对应关系

```
.head文件: LAST TRACE = 28239
           表示共有28239个trace

.data文件: 包含28239个trace的数据
           Trace 1, Trace 2, ..., Trace 28239

.cor文件:  只包含有GPS坐标的trace（4759个）
           Trace 1, Trace 3, Trace 4, ...（编号不连续）
```

### 时间轴

```
START TIME (03:34:51) 
    ↓
[Trace 1] → GPS坐标1 (19:34:54:046)
[Trace 2] → 无GPS
[Trace 3] → GPS坐标2 (19:34:54:203)
    ...
[Trace 28239] → GPS坐标4759
    ↓
STOP TIME (03:39:46)
```

### 空间关系

```
沿着测量路径:
┌─────┬─────┬─────┬─────┐
│ T1  │ T2  │ T3  │ T4  │  ← Trace编号
│ ●   │     │ ●   │     │  ● 有GPS坐标
│     │     │     │     │    空白 = 无GPS
└─────┴─────┴─────┴─────┘
  ↑                   ↑
GPS坐标1          GPS坐标2

DISTANCE INTERVAL = 0.049319米
相邻trace间距约5cm
```

## 5. 数据解析流程

### 推荐解析顺序

1. **读取.head文件**
   - 获取SAMPLES、LAST TRACE、DATA VERSION
   - 确定数据格式和大小

2. **读取.cor文件**
   - 建立trace编号到GPS坐标的映射
   - 存储到HashMap或数组中

3. **读取.data文件**
   - 按顺序读取每个trace的数据
   - 如果该trace有GPS坐标，关联起来
   - 计算统计值（最大、最小、平均等）

4. **生成输出**
   - 转换为目标格式（GeoJSON、Shapefile等）
   - 添加必要的元数据

### 伪代码

```python
# 1. 解析头文件
header = parse_head_file("data.head")
samples = header["SAMPLES"]
lastTrace = header["LAST_TRACE"]
dataVersion = header["DATA_VERSION"]

# 2. 解析坐标文件
coordinates = {}  # trace_num -> GPS_coord
for line in parse_cor_file("data.cor"):
    coordinates[line.trace_num] = {
        'lat': line.latitude,
        'lon': line.longitude,
        'ele': line.elevation
    }

# 3. 解析数据文件
bytesPerSample = dataVersion / 8
bytesPerTrace = samples * bytesPerSample

results = []
for trace_num in range(1, lastTrace + 1):
    # 读取trace数据
    trace_data = read_bytes(bytesPerTrace)
    
    # 如果有GPS坐标
    if trace_num in coordinates:
        result = {
            'trace': trace_num,
            'coords': coordinates[trace_num],
            'data': trace_data,
            'stats': calculate_stats(trace_data)
        }
        results.append(result)

# 4. 输出GeoJSON
export_geojson(results, "output.geojson")
```

## 6. 数据验证

### 完整性检查

```cpp
// 检查文件大小是否正确
long expectedSize = lastTrace * samples * (dataVersion / 8);
long actualSize = get_file_size("data.data");

if (actualSize != expectedSize) {
    cerr << "警告：文件大小不匹配！" << endl;
    cerr << "期望: " << expectedSize << " 字节" << endl;
    cerr << "实际: " << actualSize << " 字节" << endl;
}
```

### 数据范围检查

```cpp
// 检查数值是否在合理范围内
for (auto sample : traceData) {
    if (sample < 0 || sample > 65535) {  // DATA VERSION 16
        cerr << "警告：样本值超出范围: " << sample << endl;
    }
}
```

### 坐标有效性检查

```cpp
// 检查GPS坐标是否有效
if (latitude < -90 || latitude > 90) {
    cerr << "警告：纬度无效: " << latitude << endl;
}
if (longitude < -180 || longitude > 180) {
    cerr << "警告：经度无效: " << longitude << endl;
}
```

## 7. 常见问题

### Q1: 为什么.cor文件的trace编号不连续？

A: GPS接收器不是每个trace都能获取有效坐标，可能因为：
- GPS信号弱
- 采样间隔设置
- 移动速度快

### Q2: 如何确定坐标系？

A: 需要查看设备文档或询问数据提供者。常见坐标系：
- WGS84（GPS标准）
- GCJ02（国测局坐标，中国）
- BD09（百度坐标）

### Q3: DATA VERSION不同如何处理？

A: 根据版本号调整读取方式：
```cpp
int bytesPerSample;
switch (dataVersion) {
    case 8:  bytesPerSample = 1; break;  // uint8_t
    case 16: bytesPerSample = 2; break;  // uint16_t
    case 32: bytesPerSample = 4; break;  // float
    default: 
        cerr << "不支持的DATA VERSION: " << dataVersion << endl;
}
```

### Q4: 数据太大内存不足怎么办？

A: 采用流式处理：
```cpp
// 不要一次读取所有数据
// 逐个trace处理
while (file.read(buffer, bytesPerTrace)) {
    process_trace(buffer);
    // 处理完立即释放
}
```

## 8. 参考资料

- GPR原理：[Wikipedia - Ground-penetrating radar](https://en.wikipedia.org/wiki/Ground-penetrating_radar)
- GeoJSON规范：[RFC 7946](https://tools.ietf.org/html/rfc7946)
- 二进制文件处理：C++ `<fstream>` 文档

