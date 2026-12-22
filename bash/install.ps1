# ravel 一键安装脚本（M0）：configure -> build -> install
# 用法: powershell -File bash\install.ps1 [-DelayLoad]
param(
    [string]$Prefix = (Join-Path ([System.IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))) 'install'),
    [string]$Config  = "Release",
    [string]$TensorRTInclude = "E:\ZeroPlan\C++\Clib\TensorRT-10.12.0.36\include",
    [string]$TensorRTLib     = "E:\ZeroPlan\C++\Clib\TensorRT-10.12.0.36\lib",
    [switch]$DelayLoad
)

$Root  = [System.IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
$Build = Join-Path $Root 'cmake-build-release-visual-studio'

if (-not (Test-Path $TensorRTInclude)) { Write-Error "TensorRT include 目录不存在: $TensorRTInclude"; exit 1 }
if (-not (Test-Path $TensorRTLib))     { Write-Error "TensorRT lib 目录不存在: $TensorRTLib"; exit 1 }

# 1) configure
cmake -S $Root -B $Build -G "Visual Studio 17 2022" `
      -DTRT_INCLUDE_DIRS:PATH=$TensorRTInclude `
      -DTRT_LIB_DIRS:PATH=$TensorRTLib `
      -DDELAY_LOAD_LIB:BOOL=$(if ($DelayLoad) {"ON"} else {"OFF"}) `
      -DBUILD_TO_TRT:BOOL=ON `
      -DBUILD_TO_TEST:BOOL=OFF
if ($LASTEXITCODE -ne 0) { Write-Error "cmake configure 失败"; exit $LASTEXITCODE }

# 2) build
cmake --build $Build --config $Config
if ($LASTEXITCODE -ne 0) { Write-Error "cmake build 失败"; exit $LASTEXITCODE }

# 3) install
cmake --install $Build --config $Config --prefix $Prefix
if ($LASTEXITCODE -ne 0) { Write-Error "cmake install 失败"; exit $LASTEXITCODE }

Write-Host ("安装完成 -> " + $Prefix)