$ErrorActionPreference = "Stop"

$ProjectRoot = Split-Path -Parent $MyInvocation.MyCommand.Path
$BuildDir = Join-Path $ProjectRoot "build"

function Find-CMake {
    $cmake = Get-Command cmake -ErrorAction SilentlyContinue
    if ($cmake) { return $cmake.Source }

    $candidates = @(
        "C:\Program Files\CMake\bin\cmake.exe",
        "C:\Program Files (x86)\CMake\bin\cmake.exe"
    )

    $jetbrainsRoot = "C:\Program Files\JetBrains"
    if (Test-Path $jetbrainsRoot) {
        $candidates += Get-ChildItem $jetbrainsRoot -Directory -Filter "CLion*" -ErrorAction SilentlyContinue |
            ForEach-Object {
                @(
                    (Join-Path $_.FullName "bin\cmake\win\x64\bin\cmake.exe"),
                    (Join-Path $_.FullName "bin\cmake\cygwin\x64\bin\cmake.exe")
                )
            }
    }

    foreach ($path in $candidates) {
        if ($path -and (Test-Path $path)) { return $path }
    }

    throw "CMake not found. Install CMake or CLion, or add cmake to PATH."
}

function Find-MinGWBin {
    $gpp = Get-Command g++ -ErrorAction SilentlyContinue
    if ($gpp) { return Split-Path -Parent $gpp.Source }

    $candidates = @(
        "C:\msys64\mingw64\bin",
        "C:\msys64\ucrt64\bin",
        "C:\MinGW\bin"
    )

    $jetbrainsRoot = "C:\Program Files\JetBrains"
    if (Test-Path $jetbrainsRoot) {
        $candidates = @(
            (Get-ChildItem $jetbrainsRoot -Directory -Filter "CLion*" -ErrorAction SilentlyContinue |
                ForEach-Object { Join-Path $_.FullName "bin\mingw\bin" })
        ) + $candidates
    }

    foreach ($path in $candidates) {
        if ($path -and (Test-Path (Join-Path $path "g++.exe"))) { return $path }
    }

    throw "MinGW g++ not found. Install MinGW or CLion, or add g++ to PATH."
}

$cmakeExe = Find-CMake
$mingwBin = Find-MinGWBin
$env:PATH = "$mingwBin;$env:PATH"

Write-Host "Using CMake: $cmakeExe"
Write-Host "Using MinGW: $mingwBin"
Write-Host ""

New-Item -ItemType Directory -Force -Path $BuildDir | Out-Null
Push-Location $BuildDir
try {
    & $cmakeExe .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

    & $cmakeExe --build .
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

    Write-Host ""
    Write-Host "Build succeeded: $BuildDir\SDiZO_2_REMAKE.exe"
}
finally {
    Pop-Location
}
