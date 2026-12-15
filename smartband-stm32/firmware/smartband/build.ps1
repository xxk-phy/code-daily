# 需要 arm-none-eabi-gcc 13.x（xpack / ARM 官方均可）
# 用法：powershell -ExecutionPolicy Bypass -File build.ps1
param(
    [string]$GccRoot = "C:\Users\asus\Tools\armgcc\xpack-arm-none-eabi-gcc-13.2.1-1.1"
)

$ErrorActionPreference = "Stop"
$root = Split-Path -Parent $MyInvocation.MyCommand.Definition
Set-Location $root

$bin = Join-Path $GccRoot "bin"
$gcc = Join-Path $bin "arm-none-eabi-gcc.exe"
$objcopy = Join-Path $bin "arm-none-eabi-objcopy.exe"
$size = Join-Path $bin "arm-none-eabi-size.exe"
if (-not (Test-Path $gcc)) { throw "找不到 $gcc，请检查 GccRoot" }

$build = Join-Path $root "build"
$objDir = Join-Path $build "obj"
New-Item -ItemType Directory -Force -Path $objDir | Out-Null

$spl = Join-Path $root "..\..\libraries\STM32F10x_StdPeriph_Lib_V3.5.0"
$splSrc = Get-ChildItem (Join-Path $spl "Libraries\STM32F10x_StdPeriph_Driver\src") -Filter *.c

$sources = @()
$sources += Get-ChildItem (Join-Path $root "Core") -Filter *.c | Where-Object { $_.Name -ne "core_cm3.c" }
$sources += Get-ChildItem (Join-Path $root "BSP") -Filter *.c
$sources += Get-ChildItem (Join-Path $root "App") -Filter *.c
$sources += $splSrc

$includes = @(
    "-I$root\Core", "-I$root\BSP", "-I$root\App",
    "-I$spl\Libraries\STM32F10x_StdPeriph_Driver\inc",
    "-I$spl\Libraries\CMSIS\CM3\CoreSupport",
    "-I$spl\Libraries\CMSIS\CM3\DeviceSupport\ST\STM32F10x"
)

$cflags = @("-mcpu=cortex-m3", "-mthumb", "-mfloat-abi=soft",
    "-DSTM32F10X_HD", "-DUSE_STDPERIPH_DRIVER",
    "-O2", "-g", "-Wall", "-ffunction-sections", "-fdata-sections", "-fno-common") + $includes

$objects = @()
foreach ($src in $sources) {
    $obj = Join-Path $objDir ($src.BaseName + ".o")
    Write-Host "CC  $($src.Name)"
    & $gcc @cflags -c $src.FullName -o $obj
    if ($LASTEXITCODE -ne 0) { throw "编译失败: $($src.Name)" }
    $objects += $obj
}

$startup = Join-Path $root "Core\startup_gcc.s"
$startupObj = Join-Path $build "startup.o"
& $gcc @cflags -c $startup -o $startupObj
$objects += $startupObj

$elf = Join-Path $build "smartband.elf"
$ldflags = @("-mcpu=cortex-m3", "-mthumb",
    "-T", "$root\linker\stm32f103vet6.ld",
    "-Wl,--gc-sections", "-Wl,-Map=$build\smartband.map", "-Wl,--print-memory-usage",
    "-specs=nano.specs", "-specs=nosys.specs", "-lm")

& $gcc @objects @ldflags -o $elf
if ($LASTEXITCODE -ne 0) { throw "链接失败" }

& $size $elf
& $objcopy -O ihex $elf (Join-Path $build "smartband.hex")
& $objcopy -O binary $elf (Join-Path $build "smartband.bin")
Write-Host "输出: $build\smartband.hex / smartband.bin"
