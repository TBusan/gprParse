@echo off
REM GPR数据解析工具 - 清理脚本
REM 使用方法: 双击运行或在命令行中执行 clean.bat

echo ========================================
echo   GPR数据解析工具 - 清理脚本
echo ========================================
echo.

echo 该脚本将删除以下内容:
echo   - build/ 目录（编译产物）
echo   - output.geojson（生成的文件）
echo.

set /p confirm="确定要清理吗? (Y/N): "

if /i "%confirm%"=="Y" (
    echo.
    echo 正在清理...
    
    REM 删除build目录
    if exist build (
        echo 删除 build/ 目录...
        rmdir /s /q build
    )
    
    REM 删除输出文件
    if exist output.geojson (
        echo 删除 output.geojson...
        del /q output.geojson
    )
    
    echo.
    echo ✓ 清理完成！
) else (
    echo.
    echo 已取消清理操作
)

echo.
pause

