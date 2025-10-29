#include "../include/GPRParser.h"
#include <iostream>
#include <sstream>
#include <fstream>
#include <algorithm>
#include <iomanip>
#include <cstring>
#include <cmath>
#include <filesystem>
#include <windows.h>

GPRParser::GPRParser(const std::string& basePath, const std::string& fileName)
    : basePath(basePath), fileName(fileName) {
}

GPRParser::~GPRParser() {
}

std::string GPRParser::trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

std::vector<std::string> GPRParser::split(const std::string& str, char delimiter) {
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream tokenStream(str);
    while (std::getline(tokenStream, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

std::wstring GPRParser::stringToWString(const std::string& str) {
    if (str.empty()) return std::wstring();
    int size_needed = MultiByteToWideChar(CP_UTF8, 0, &str[0], (int)str.size(), NULL, 0);
    std::wstring wstrTo(size_needed, 0);
    MultiByteToWideChar(CP_UTF8, 0, &str[0], (int)str.size(), &wstrTo[0], size_needed);
    return wstrTo;
}

bool GPRParser::parse() {
    std::cout << "开始解析GPR数据..." << std::endl;
    
    // 显示当前工作目录
    try {
        std::cout << "  当前工作目录: " << std::filesystem::current_path().string() << std::endl;
    } catch (...) {
        std::cout << "  无法获取当前工作目录" << std::endl;
    }
    
    // 1. 解析头文件
    std::string headFile = basePath + "\\" + fileName + ".head";
    if (!parseHeaderFile(headFile)) {
        std::cerr << "解析头文件失败: " << headFile << std::endl;
        std::cerr << "请检查文件是否存在，路径是否正确" << std::endl;
        return false;
    }
    std::cout << "✓ 头文件解析成功" << std::endl;
    std::cout << "  - DATA VERSION: " << header.dataVersion << std::endl;
    std::cout << "  - SAMPLES: " << header.samples << std::endl;
    std::cout << "  - LAST TRACE: " << header.lastTrace << std::endl;
    
    // 2. 解析坐标文件
    std::string corFile = basePath + "\\" + fileName + ".cor";
    if (!parseCoordinateFile(corFile)) {
        std::cerr << "解析坐标文件失败: " << corFile << std::endl;
        return false;
    }
    std::cout << "✓ 坐标文件解析成功，共 " << coordinates.size() << " 个坐标点" << std::endl;
    
    // 3. 解析数据文件
    std::string dataFile = basePath + "\\" + fileName + ".data";
    if (!parseDataFile(dataFile)) {
        std::cerr << "解析数据文件失败: " << dataFile << std::endl;
        return false;
    }
    std::cout << "✓ 数据文件解析成功，共 " << traceData.size() << " 个trace" << std::endl;
    
    return true;
}

bool GPRParser::parseHeaderFile(const std::string& filePath) {
    std::cout << "  尝试打开: " << filePath << std::endl;
    
    // 转换为宽字符路径以支持中文
    std::wstring wfilePath = stringToWString(filePath);
    std::ifstream file(wfilePath.c_str());
    
    if (!file.is_open()) {
        std::cerr << "  无法打开文件: " << filePath << std::endl;
        return false;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        
        size_t colonPos = line.find(':');
        if (colonPos == std::string::npos) continue;
        
        std::string key = trim(line.substr(0, colonPos));
        std::string value = trim(line.substr(colonPos + 1));
        
        // 解析关键字段
        if (key == "HEADER VERSION") {
            header.headerVersion = std::stoi(value);
        } else if (key == "DATA VERSION") {
            header.dataVersion = std::stoi(value);
        } else if (key == "DATE") {
            header.date = value;
        } else if (key == "START TIME") {
            header.startTime = value;
        } else if (key == "STOP TIME") {
            header.stopTime = value;
        } else if (key == "ANTENNA") {
            header.antenna = value;
        } else if (key == "ANTENNA SEPARATION") {
            header.antennaSeparation = std::stod(value);
        } else if (key == "SAMPLES") {
            header.samples = std::stoi(value);
        } else if (key == "SIGNAL POSITION") {
            header.signalPosition = std::stoi(value);
        } else if (key == "LAST TRACE") {
            header.lastTrace = std::stoi(value);
        } else if (key == "TIME INTERVAL") {
            header.timeInterval = std::stod(value);
        } else if (key == "DISTANCE INTERVAL") {
            header.distanceInterval = std::stod(value);
        } else if (key == "FREQUENCY") {
            header.frequency = std::stod(value);
        } else if (key == "TIMEWINDOW") {
            header.timeWindow = std::stod(value);
        } else if (key == "SOIL VELOCITY") {
            header.soilVelocity = std::stod(value);
        }
    }
    
    file.close();
    return true;
}

bool GPRParser::parseCoordinateFile(const std::string& filePath) {
    // 转换为宽字符路径以支持中文
    std::wstring wfilePath = stringToWString(filePath);
    std::ifstream file(wfilePath.c_str());
    
    if (!file.is_open()) {
        std::cerr << "  无法打开文件: " << filePath << std::endl;
        return false;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        
        std::vector<std::string> tokens = split(line, ',');
        if (tokens.size() < 9) continue;
        
        GPRCoordinate coord;
        coord.traceNumber = std::stoi(tokens[0]);
        coord.date = tokens[1];
        coord.time = tokens[2];
        coord.latitude = std::stod(tokens[3]);
        coord.latDirection = tokens[4][0];
        coord.longitude = std::stod(tokens[5]);
        coord.lonDirection = tokens[6][0];
        coord.elevation = std::stod(tokens[7]);
        coord.elevationUnit = tokens[8][0];
        
        coordinates.push_back(coord);
    }
    
    file.close();
    return true;
}

bool GPRParser::parseDataFile(const std::string& filePath) {
    // 转换为宽字符路径以支持中文
    std::wstring wfilePath = stringToWString(filePath);
    std::ifstream file(wfilePath.c_str(), std::ios::binary);
    
    if (!file.is_open()) {
        std::cerr << "  无法打开文件: " << filePath << std::endl;
        return false;
    }
    
    // 获取文件大小
    file.seekg(0, std::ios::end);
    std::streamsize fileSize = file.tellg();
    file.seekg(0, std::ios::beg);
    
    std::cout << "  数据文件大小: " << fileSize << " 字节" << std::endl;
    
    // 根据DATA VERSION读取数据
    // DATA VERSION 16通常表示每个样本2字节（16位）
    int bytesPerSample = 2;
    int bytesPerTrace = header.samples * bytesPerSample;
    
    std::cout << "  每个trace字节数: " << bytesPerTrace << std::endl;
    
    // 读取所有trace数据
    std::vector<unsigned char> buffer(bytesPerTrace);
    int traceCount = 0;
    
    while (file.read(reinterpret_cast<char*>(buffer.data()), bytesPerTrace)) {
        traceData.push_back(buffer);
        traceCount++;
        
        // 显示进度
        if (traceCount % 1000 == 0) {
            std::cout << "  已读取 " << traceCount << " traces..." << std::endl;
        }
    }
    
    file.close();
    return true;
}

bool GPRParser::generateGeoJSON(const std::string& outputPath, bool includeTraceData) {
    std::cout << "\n开始生成GeoJSON文件..." << std::endl;
    if (includeTraceData) {
        std::cout << "  模式: 包含完整trace数据" << std::endl;
    }
    
    // 转换为宽字符路径以支持中文
    std::wstring woutputPath = stringToWString(outputPath);
    std::ofstream outFile(woutputPath.c_str());
    
    if (!outFile.is_open()) {
        std::cerr << "无法创建输出文件: " << outputPath << std::endl;
        return false;
    }
    
    // GeoJSON头部
    outFile << "{\n";
    outFile << "  \"type\": \"FeatureCollection\",\n";
    outFile << "  \"metadata\": {\n";
    outFile << "    \"dataVersion\": " << header.dataVersion << ",\n";
    outFile << "    \"samples\": " << header.samples << ",\n";
    outFile << "    \"lastTrace\": " << header.lastTrace << ",\n";
    outFile << "    \"antenna\": \"" << header.antenna << "\",\n";
    outFile << "    \"frequency\": " << header.frequency << ",\n";
    outFile << "    \"date\": \"" << header.date << "\",\n";
    outFile << "    \"distanceInterval\": " << header.distanceInterval << ",\n";
    outFile << "    \"timeWindow\": " << header.timeWindow << ",\n";
    outFile << "    \"soilVelocity\": " << header.soilVelocity << "\n";
    outFile << "  },\n";
    outFile << "  \"features\": [\n";
    
    // 生成每个坐标点的Feature
    for (size_t i = 0; i < coordinates.size(); i++) {
        const auto& coord = coordinates[i];
        
        outFile << "    {\n";
        outFile << "      \"type\": \"Feature\",\n";
        outFile << "      \"geometry\": {\n";
        outFile << "        \"type\": \"Point\",\n";
        outFile << "        \"coordinates\": [" << std::fixed << std::setprecision(8) 
                << coord.longitude << ", " << coord.latitude << ", " << coord.elevation << "]\n";
        outFile << "      },\n";
        outFile << "      \"properties\": {\n";
        outFile << "        \"traceNumber\": " << coord.traceNumber << ",\n";
        outFile << "        \"date\": \"" << coord.date << "\",\n";
        outFile << "        \"time\": \"" << coord.time << "\",\n";
        outFile << "        \"elevation\": " << coord.elevation << ",\n";
        
        // 添加trace数据
        if (coord.traceNumber > 0 && coord.traceNumber <= static_cast<int>(traceData.size())) {
            const auto& trace = traceData[coord.traceNumber - 1];
            
            // 计算trace数据的统计值
            int minVal = 255, maxVal = 0;
            long long sum = 0;
            for (unsigned char val : trace) {
                minVal = std::min(minVal, static_cast<int>(val));
                maxVal = std::max(maxVal, static_cast<int>(val));
                sum += val;
            }
            double avgVal = static_cast<double>(sum) / trace.size();
            
            outFile << "        \"traceDataMin\": " << minVal << ",\n";
            outFile << "        \"traceDataMax\": " << maxVal << ",\n";
            outFile << "        \"traceDataAvg\": " << std::fixed << std::setprecision(2) << avgVal << ",\n";
            
            // 如果需要，包含完整trace数据
            if (includeTraceData) {
                outFile << "        \"traceData\": [";
                for (size_t j = 0; j < trace.size(); j++) {
                    outFile << static_cast<int>(trace[j]);
                    if (j < trace.size() - 1) outFile << ",";
                }
                outFile << "],\n";
                outFile << "        \"samples\": " << trace.size() << "\n";
            } else {
                outFile << "        \"samples\": " << trace.size() << "\n";
            }
        } else {
            outFile << "        \"traceDataAvailable\": false\n";
        }
        
        outFile << "      }\n";
        outFile << "    }";
        
        if (i < coordinates.size() - 1) {
            outFile << ",";
        }
        outFile << "\n";
        
        // 显示进度
        if ((i + 1) % 500 == 0) {
            std::cout << "  已生成 " << (i + 1) << " / " << coordinates.size() << " 个要素..." << std::endl;
        }
    }
    
    // GeoJSON尾部
    outFile << "  ]\n";
    outFile << "}\n";
    
    outFile.close();
    
    std::cout << "✓ GeoJSON文件生成成功: " << outputPath << std::endl;
    std::cout << "  总要素数: " << coordinates.size() << std::endl;
    
    return true;
}

bool GPRParser::generateRadarProfile(const std::string& outputPath) {
    std::cout << "\n开始生成雷达剖面数据..." << std::endl;
    
    // 转换为宽字符路径以支持中文
    std::wstring woutputPath = stringToWString(outputPath);
    std::ofstream outFile(woutputPath.c_str());
    
    if (!outFile.is_open()) {
        std::cerr << "无法创建输出文件: " << outputPath << std::endl;
        return false;
    }
    
    // 写入头部信息
    outFile << "# GPR Radar Profile Data\n";
    outFile << "# File: " << fileName << "\n";
    outFile << "# Date: " << header.date << "\n";
    outFile << "# Antenna: " << header.antenna << "\n";
    outFile << "# Samples per trace: " << header.samples << "\n";
    outFile << "# Total traces: " << header.lastTrace << "\n";
    outFile << "# Traces with GPS: " << coordinates.size() << "\n";
    outFile << "# Time window: " << header.timeWindow << " ns\n";
    outFile << "# Distance interval: " << header.distanceInterval << " m\n";
    outFile << "#\n";
    outFile << "# Format: TraceNumber,Longitude,Latitude,Elevation,Distance,Sample1,Sample2,...,Sample" << header.samples << "\n";
    outFile << "#\n";
    
    // 写入雷达剖面数据（只包含有GPS坐标的trace）
    double cumulativeDistance = 0.0;
    
    for (size_t i = 0; i < coordinates.size(); i++) {
        const auto& coord = coordinates[i];
        
        // 计算累积距离
        if (i > 0) {
            const auto& prevCoord = coordinates[i - 1];
            double dx = coord.longitude - prevCoord.longitude;
            double dy = coord.latitude - prevCoord.latitude;
            cumulativeDistance += std::sqrt(dx * dx + dy * dy);
        }
        
        // 写入trace数据
        if (coord.traceNumber > 0 && coord.traceNumber <= static_cast<int>(traceData.size())) {
            const auto& trace = traceData[coord.traceNumber - 1];
            
            outFile << coord.traceNumber << ","
                    << std::fixed << std::setprecision(8) << coord.longitude << ","
                    << coord.latitude << ","
                    << coord.elevation << ","
                    << std::setprecision(3) << cumulativeDistance;
            
            // 写入所有采样点数据
            for (size_t j = 0; j < trace.size(); j++) {
                outFile << "," << static_cast<int>(trace[j]);
            }
            outFile << "\n";
        }
        
        // 显示进度
        if ((i + 1) % 500 == 0) {
            std::cout << "  已写入 " << (i + 1) << " / " << coordinates.size() << " 个trace..." << std::endl;
        }
    }
    
    outFile.close();
    
    std::cout << "✓ 雷达剖面数据生成成功: " << outputPath << std::endl;
    std::cout << "  总trace数: " << coordinates.size() << std::endl;
    std::cout << "  剖面长度: " << std::fixed << std::setprecision(2) << cumulativeDistance << " 度 (约 " 
              << (cumulativeDistance * 111000) << " 米)" << std::endl;
    
    return true;
}

bool GPRParser::generateRadarProfileCSV(const std::string& outputPath) {
    std::cout << "\n开始生成CSV格式雷达剖面..." << std::endl;
    
    // 转换为宽字符路径以支持中文
    std::wstring woutputPath = stringToWString(outputPath);
    std::ofstream outFile(woutputPath.c_str());
    
    if (!outFile.is_open()) {
        std::cerr << "无法创建输出文件: " << outputPath << std::endl;
        return false;
    }
    
    // CSV头部
    outFile << "TraceNumber,Longitude,Latitude,Elevation,Distance,SampleIndex,Depth_ns,Depth_m,Amplitude\n";
    
    // 计算深度转换参数
    double timePerSample = header.timeWindow / header.samples;  // 纳秒/样本
    double depthPerSample = (header.soilVelocity * timePerSample) / 2.0 / 1000.0;  // 米/样本
    
    double cumulativeDistance = 0.0;
    
    for (size_t i = 0; i < coordinates.size(); i++) {
        const auto& coord = coordinates[i];
        
        // 计算累积距离
        if (i > 0) {
            const auto& prevCoord = coordinates[i - 1];
            double dx = coord.longitude - prevCoord.longitude;
            double dy = coord.latitude - prevCoord.latitude;
            cumulativeDistance += std::sqrt(dx * dx + dy * dy);
        }
        
        // 写入trace的每个采样点
        if (coord.traceNumber > 0 && coord.traceNumber <= static_cast<int>(traceData.size())) {
            const auto& trace = traceData[coord.traceNumber - 1];
            
            for (size_t j = 0; j < trace.size(); j++) {
                double depth_ns = j * timePerSample;
                double depth_m = j * depthPerSample;
                
                outFile << coord.traceNumber << ","
                        << std::fixed << std::setprecision(8) << coord.longitude << ","
                        << coord.latitude << ","
                        << coord.elevation << ","
                        << std::setprecision(3) << cumulativeDistance << ","
                        << j << ","
                        << std::setprecision(2) << depth_ns << ","
                        << std::setprecision(4) << depth_m << ","
                        << static_cast<int>(trace[j]) << "\n";
            }
        }
        
        // 显示进度
        if ((i + 1) % 100 == 0) {
            std::cout << "  已处理 " << (i + 1) << " / " << coordinates.size() << " 个trace..." << std::endl;
        }
    }
    
    outFile.close();
    
    std::cout << "✓ CSV雷达剖面生成成功: " << outputPath << std::endl;
    std::cout << "  总数据点: " << (coordinates.size() * header.samples) << std::endl;
    
    return true;
}

