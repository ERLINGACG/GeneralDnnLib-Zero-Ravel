# ravel 一键安装脚本（M1）：configure -> build -> install
# 用法: powershell -File bash\install.ps1 [-ConfigPath <json>] [-Prefix <dir>] [-Config <Release|Debug>] [-DelayLoad]
# 配置来源优先级: CLI 显式参数 > JSON 配置 > 内置默认
param(
    [string]$ConfigPath = (Join-Path $PSScriptRoot 'ravel.config.json'),
    [string]$Prefix,
    [string]$Config,
    [switch]$DelayLoad,
    [switch]$Monolithic
)

$Root  = [System.IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
$Build = Join-Path $Root 'cmake-build-release-visual-studio'

# 1) 读取 JSON 配置（不存在则跳过，用默认值兜底）
$json = $null
if (Test-Path $ConfigPath) {
    try {
        $json = Get-Content -Raw -Encoding UTF8 $ConfigPath | ConvertFrom-Json
    } catch {
        Write-Error "JSON 配置解析失败: $ConfigPath ($_)"; exit 1
    }
} else {
    Write-Warning ("未找到配置文件, 使用内置默认: " + $ConfigPath)
}

# 优先级: cliSet 为真用 CLI; 否则用 JSON; 否则默认
function Get-Effective($cliSet, $cliVal, $jsonVal, [string]$default) {
    if ($cliSet) { return $cliVal }
    if ($null -ne $jsonVal -and "$jsonVal" -ne '') { return "$jsonVal" }
    return $default
}

# 2) 合并出生效配置（CLI > JSON > 默认）
$efPrefix = Get-Effective ($PSBoundParameters.ContainsKey('Prefix')) $Prefix ($json.prefix)  (Join-Path $Root 'install')
$efConfig = Get-Effective ($PSBoundParameters.ContainsKey('Config')) $Config ($json.config)  'Release'
$efDelay  = if ($PSBoundParameters.ContainsKey('DelayLoad')) { [bool]$DelayLoad }
            elseif ($null -ne $json.delay_load) { [bool]$json.delay_load }
            else { $false }
$efMono   = if ($PSBoundParameters.ContainsKey('Monolithic')) { [bool]$Monolithic }
            elseif ($null -ne $json.monolithic) { [bool]$json.monolithic }
            else { $true }
$efTrtInc = Get-Effective $false $null $json.tensorrt.include  "E:\ZeroPlan\C++\Clib\TensorRT-10.12.0.36\include"
$efTrtLib = Get-Effective $false $null $json.tensorrt.lib      "E:\ZeroPlan\C++\Clib\TensorRT-10.12.0.36\lib"
$efCudaInc = Get-Effective $false $null $json.cuda.include     "E:\VScode\CUDA\include"
$efCudaLib = Get-Effective $false $null $json.cuda.lib         "E:\VScode\CUDA\lib\x64"

# 3) 路径存在性校验
foreach ($p in @($efTrtInc, $efTrtLib, $efCudaInc, $efCudaLib)) {
    if (-not (Test-Path $p)) { Write-Error "路径不存在: $p"; exit 1 }
}

Write-Host "== 生效配置 =="
Write-Host ("  prefix      : " + $efPrefix)
Write-Host ("  config      : " + $efConfig)
Write-Host ("  delay_load  : " + $efDelay)
Write-Host ("  monolithic  : " + $efMono)
Write-Host ("  TRT include : " + $efTrtInc)
Write-Host ("  TRT lib     : " + $efTrtLib)
Write-Host ("  CUDA include: " + $efCudaInc)
Write-Host ("  CUDA lib    : " + $efCudaLib)

# 4) configure
cmake -S $Root -B $Build -G "Visual Studio 17 2022" `
      -DTRT_INCLUDE_DIRS:PATH=$efTrtInc `
      -DTRT_LIB_DIRS:PATH=$efTrtLib `
      -DCUDA_INCLUDE_DIRS:PATH=$efCudaInc `
      -DCUDA_LIB_DIRS:PATH=$efCudaLib `
      -DDELAY_LOAD_LIB:BOOL=$(if ($efDelay) {"ON"} else {"OFF"}) `
      -DRAVEL_CUDA_MONOLITHIC:BOOL=$(if ($efMono) {"ON"} else {"OFF"}) `
      -DBUILD_TO_TRT:BOOL=ON `
      -DBUILD_TO_TEST:BOOL=OFF
if ($LASTEXITCODE -ne 0) { Write-Error "cmake configure 失败"; exit $LASTEXITCODE }

# 5) build
cmake --build $Build --config $efConfig
if ($LASTEXITCODE -ne 0) { Write-Error "cmake build 失败"; exit $LASTEXITCODE }

# 6) install
cmake --install $Build --config $efConfig --prefix $efPrefix
if ($LASTEXITCODE -ne 0) { Write-Error "cmake install 失败"; exit $LASTEXITCODE }

Write-Host ("安装完成 -> " + $efPrefix)