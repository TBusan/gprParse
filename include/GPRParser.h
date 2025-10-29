#ifndef GPR_PARSER_H
#define GPR_PARSER_H

#include <string>
#include <vector>
#include <map>
#include <fstream>

// 头文件数据结构
struct GPRHeader {
    int headerVersion;
    int dataVersion;
    std::string date;
    std::string startTime;
    std::string stopTime;
    std::string antenna;
    double antennaSeparation;
    int samples;              // 每个trace的采样点数
    int signalPosition;
    int clippedSamples;
    int runs;
    int maxStacks;
    int autoStacks;
    double frequency;
    double timeWindow;
    int lastTrace;            // 总trace数
    std::string trigSource;
    double timeInterval;
    double distanceInterval;
    double userDistanceInterval;
    double stopPosition;
    std::string wheelName;
    double wheelCalibration;
    int zeroLevel;
    double soilVelocity;
    int preprocessing;
    std::string operatorComment;
    std::string antennaFW;
    int antennaHW;
    std::string antennaFPGA;
    int antennaSerial;
    std::string softwareVersion;
    int positioning;
    int channels;
    std::string channelConfiguration;
    double chXOffset;
    double chYOffset;
    double positionPoleHeight;
};

// 坐标数据结构
struct GPRCoordinate {
    int traceNumber;
    std::string date;
    std::string time;
    double latitude;        // 纬度
    char latDirection;      // N/S
    double longitude;       // 经度
    char lonDirection;      // E/W
    double elevation;       // 高程
    char elevationUnit;     // M
};

// GPR数据解析器
class GPRParser {
public:
    GPRParser(const std::string& basePath, const std::string& fileName);
    ~GPRParser();
    
    // 解析所有文件
    bool parse();
    
    // 生成GeoJSON（包含完整trace数据选项）
    bool generateGeoJSON(const std::string& outputPath, bool includeTraceData = false);
    
    // 生成雷达剖面数据（2D矩阵格式）
    bool generateRadarProfile(const std::string& outputPath);
    
    // 生成CSV格式的雷达剖面
    bool generateRadarProfileCSV(const std::string& outputPath);
    
    // 获取数据
    const GPRHeader& getHeader() const { return header; }
    const std::vector<GPRCoordinate>& getCoordinates() const { return coordinates; }
    const std::vector<std::vector<unsigned char>>& getTraceData() const { return traceData; }
    
private:
    std::string basePath;
    std::string fileName;
    
    GPRHeader header;
    std::vector<GPRCoordinate> coordinates;
    std::vector<std::vector<unsigned char>> traceData;
    
    // 解析各个文件
    bool parseHeaderFile(const std::string& filePath);
    bool parseCoordinateFile(const std::string& filePath);
    bool parseDataFile(const std::string& filePath);
    
    // 辅助函数
    std::string trim(const std::string& str);
    std::vector<std::string> split(const std::string& str, char delimiter);
    std::wstring stringToWString(const std::string& str);
};

#endif // GPR_PARSER_H

