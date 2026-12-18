param(
    [string]$Port = "COM4",
    [switch]$Monitor,
    [string]$Target = "upload"
)
$ErrorActionPreference = "Stop"
$py = "C:\Program Files\Python314\python.exe"
$proj = Join-Path $PSScriptRoot "..\firmware"
$argsList = @("-m", "platformio", "run", "-d", $proj)
if ($Target -eq "upload") {
    $argsList += @("-t", "upload", "--upload-port", $Port)
}
& $py @argsList
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
if ($Monitor) {
    & $py -m platformio device monitor -d $proj -p $Port -b 115200
}
