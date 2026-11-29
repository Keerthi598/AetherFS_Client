$ErrorActionPreference = "Stop"

# Save current directory and navigate to script location
Push-Location $PSScriptRoot

try {
    # Go to project root
    Set-Location ..

    Write-Host "=== Preparing build directory ===" -ForegroundColor Cyan

    # Delete existing build folder
    if (Test-Path .\build) {
        Remove-Item .\build -Recurse -Force
    }

    # Recreate build folder
    New-Item -ItemType Directory -Path .\build | Out-Null

    Set-Location .\build

    Write-Host "`n=== CMake Configuration ===" -ForegroundColor Cyan

    cmake ..

    if ($LASTEXITCODE -ne 0) {
        exit $LASTEXITCODE
    }

    Write-Host "`n=== Compilation ===" -ForegroundColor Cyan

    cmake --build . --config Release --parallel

    if ($LASTEXITCODE -ne 0) {
        exit $LASTEXITCODE
    }

    Write-Host "`n=== Executing ===" -ForegroundColor Cyan

    .\src\Release\aether_client.exe
}
finally {
    # Restore original directory, even if script fails
    Pop-Location
}