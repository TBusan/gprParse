#include <iostream>
#include <string>
#include "../include/GPRParser.h"

int main(int argc, char* argv[]) {
    std::cout << "========================================" << std::endl;
    std::cout << "  GPR雷达数据解析工具 v1.0" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;
    
    // 默认参数
    std::string dataPath = "gprData";
    std::string fileName = "凤栖东路_001_A01";
    std::string outputFile = "output.geojson";
    
    // 解析命令行参数
    if (argc >= 2) {
        dataPath = argv[1];
    }
    if (argc >= 3) {
        fileName = argv[2];
    }
    if (argc >= 4) {
        outputFile = argv[3];
    }
    
    std::cout << "配置信息:" << std::endl;
    std::cout << "  数据目录: " << dataPath << std::endl;
    std::cout << "  文件名: " << fileName << std::endl;
    std::cout << "  输出文件: " << outputFile << std::endl;
    std::cout << std::endl;
    
    // 创建解析器
    GPRParser parser(dataPath, fileName);
    
    // 解析数据
    if (!parser.parse()) {
        std::cerr << "\n❌ 数据解析失败！" << std::endl;
        return 1;
    }
    
    // 生成GeoJSON（基本版本，不包含完整trace数据）
    if (!parser.generateGeoJSON(outputFile, false)) {
        std::cerr << "\n❌ GeoJSON生成失败！" << std::endl;
        return 1;
    }
    
    // 生成雷达剖面数据文件
    std::string profileFile = "radar_profile.txt";
    std::cout << "\n生成雷达剖面数据文件..." << std::endl;
    if (parser.generateRadarProfile(profileFile)) {
        std::cout << "  剖面文件: " << profileFile << std::endl;
    }
    
    // 生成CSV格式雷达剖面（包含深度信息）
    std::string csvFile = "radar_profile.csv";
    std::cout << "\n生成CSV格式雷达剖面..." << std::endl;
    if (parser.generateRadarProfileCSV(csvFile)) {
        std::cout << "  CSV文件: " << csvFile << std::endl;
    }
    
    std::cout << "\n========================================" << std::endl;
    std::cout << "✓ 处理完成！" << std::endl;
    std::cout << "========================================" << std::endl;
    
    return 0;
}

