@echo off
REM GPR数据解析工具 - 构建脚本
REM 使用方法: 双击运行或在命令行中执行 build.bat

echo ========================================
echo   GPR数据解析工具 - 构建脚本
echo ========================================
echo.

REM 检查是否存在build目录
if not exist build (
    echo 创建build目录...
    mkdir build
)

cd build

echo.
echo 正在配置CMake项目...
echo.

REM 配置项目
cmake -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER="D:/Programs/mingw64/bin/gcc.exe" -DCMAKE_CXX_COMPILER="D:/Programs/mingw64/bin/g++.exe" ..

if %errorlevel% neq 0 (
    echo.
    echo ❌ CMake配置失败！
    echo 请检查：
    echo 1. CMake是否已安装
    echo 2. MinGW路径是否正确
    pause
    exit /b 1
)

echo.
echo 正在编译项目...
echo.

REM 编译项目
cmake --build . --config Release

if %errorlevel% neq 0 (
    echo.
    echo ❌ 编译失败！
    pause
    exit /b 1
)

echo.
echo ========================================
echo ✓ 编译成功！
echo ========================================
echo.
echo 可执行文件位置: build\GPRParser.exe
echo.
echo 运行示例:
echo   .\GPRParser.exe
echo   .\GPRParser.exe ..\gprData 凤栖东路_001_A01 output.geojson
echo.
echo ========================================

pause

