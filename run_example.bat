@echo off
REM GPR数据解析工具 - 运行示例
REM 使用方法: 双击运行或在命令行中执行 run_example.bat

echo ========================================
echo   GPR数据解析工具 - 运行示例
echo ========================================
echo.

REM 检查可执行文件是否存在
if not exist "build\GPRParser.exe" (
    echo ❌ 可执行文件不存在！
    echo 请先运行 build.bat 编译项目
    echo.
    pause
    exit /b 1
)

cd build

echo 运行GPR数据解析工具...
echo.
echo 参数:
echo   数据目录: ..\gprData
echo   文件名: 凤栖东路_001_A01
echo   输出文件: output.geojson
echo.
echo ========================================
echo.

REM 运行程序
GPRParser.exe ..\gprData 凤栖东路_001_A01 output.geojson

echo.
echo ========================================

if exist "output.geojson" (
    echo.
    echo ✓ 成功生成 output.geojson
    echo.
    echo 您可以使用以下工具查看GeoJSON文件:
    echo   - 在线工具: https://geojson.io
    echo   - QGIS: 开源GIS软件
    echo   - ArcGIS: 商业GIS软件
    echo.
)

pause

