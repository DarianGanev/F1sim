# run_mvp.ps1 — convenience script to run the Java MVP from repo root
# Usage: open PowerShell in the repo root (where this script is located) and run:
#   .\run_mvp.ps1

# Resolve the repository root (script location)
$repoRoot = Split-Path -Parent $MyInvocation.MyCommand.Path
Set-Location $repoRoot

# Ensure java module exists
if (-Not (Test-Path -Path (Join-Path $repoRoot 'java\gradlew.bat'))) {
    Write-Error "Gradle wrapper not found under $repoRoot\java. Please run 'gradle wrapper' inside the java folder or generate the wrapper." ; exit 1
}

# Run the Gradle wrapper from the java folder so Gradle finds the right settings
Set-Location (Join-Path $repoRoot 'java')
Write-Host "Running Gradle wrapper in: $(Get-Location)"
# Use the default weekend JSON; change this path if you want another file
$weekendJson = '..\data\weekend_default.json'
if (-Not (Test-Path $weekendJson)) {
    Write-Warning "Default weekend JSON not found at $weekendJson — please provide a path as first argument."
}

# Invoke the wrapper
& .\gradlew.bat run --args="$weekendJson"
