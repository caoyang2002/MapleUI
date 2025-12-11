#==========================================================
# 文件名: rebuild.sh
# 作者: simons
# 邮箱: reggiesimons2cy@gmail.com
# 创建时间: Thu Dec 11 08:43:49 2025
#==========================================================


#!/bin/bash
# rebuild.ps1

# 清理旧的构建目录
Write-Host "清理构建目录..." -ForegroundColor Yellow
Remove-Item -Recurse -Force build -ErrorAction SilentlyContinue

# 创建新的构建目录
Write-Host "创建构建目录..." -ForegroundColor Yellow
New-Item -ItemType Directory -Force build

# 进入构建目录并执行 CMake
Set-Location build
Write-Host "配置项目..." -ForegroundColor Yellow
cmake ..

Write-Host "编译项目..." -ForegroundColor Yellow
cmake --build . --config Release

Write-Host "构建完成!" -ForegroundColor Green
