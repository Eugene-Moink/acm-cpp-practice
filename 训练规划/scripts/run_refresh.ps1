[CmdletBinding()]
param(
    [switch]$Refresh,
    [ValidateRange(1, 3650)]
    [int]$Days = 14,
    [string]$OutputPath,
    [string]$Python
)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

# Force UTF-8 to avoid mojibake under Windows PowerShell 5.1.
[Console]::OutputEncoding = [System.Text.UTF8Encoding]::new($false)
[Console]::InputEncoding = [System.Text.UTF8Encoding]::new($false)
$OutputEncoding = [System.Text.UTF8Encoding]::new($false)
$env:PYTHONIOENCODING = 'utf-8'
$env:PYTHONUTF8 = '1'

$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$refreshScript = Join-Path $PSScriptRoot 'refresh_stats.py'
if (-not (Test-Path -LiteralPath $refreshScript -PathType Leaf)) {
    throw "Cannot find refresh script: $refreshScript"
}

$chinaNow = [TimeZoneInfo]::ConvertTimeBySystemTimeZoneId(
    [DateTimeOffset]::UtcNow,
    'China Standard Time'
)
$dateStamp = $chinaNow.ToString('yyyy-MM-dd')

if ([string]::IsNullOrWhiteSpace($OutputPath)) {
    $OutputPath = Join-Path $repoRoot "训练规划\附录\最新做题统计_$dateStamp.json"
}
elseif (-not [System.IO.Path]::IsPathRooted($OutputPath)) {
    $OutputPath = Join-Path $repoRoot $OutputPath
}
$OutputPath = [System.IO.Path]::GetFullPath($OutputPath)

function Resolve-PythonCommand {
    param([string]$Requested)

    if (-not [string]::IsNullOrWhiteSpace($Requested)) {
        $command = Get-Command $Requested -ErrorAction SilentlyContinue
        if (-not $command) {
            throw "Cannot find Python: $Requested"
        }
        return [PSCustomObject]@{
            Path = $command.Source
            Prefix = @()
        }
    }

    $candidates = @(
        @{ Name = 'python'; Prefix = @() },
        @{ Name = 'py'; Prefix = @('-3') },
        @{ Name = 'python3'; Prefix = @() }
    )
    foreach ($candidate in $candidates) {
        $command = Get-Command $candidate.Name -ErrorAction SilentlyContinue
        if ($command) {
            return [PSCustomObject]@{
                Path = $command.Source
                Prefix = [string[]]$candidate.Prefix
            }
        }
    }
    throw 'Python 3.8+ was not found. Install it or pass -Python <path>.'
}

$pythonCommand = Resolve-PythonCommand -Requested $Python
$arguments = @($pythonCommand.Prefix) + @($refreshScript, '--json', $OutputPath, '--days', "$Days", '--repo', $repoRoot)
if ($Refresh) {
    $arguments = @($arguments) + '--refresh'
}

Write-Host "Python: $($pythonCommand.Path)" -ForegroundColor Cyan
Write-Host "Output snapshot: $OutputPath" -ForegroundColor Cyan
& $pythonCommand.Path @arguments
$exitCode = $LASTEXITCODE
if ($exitCode -ne 0) {
    [Console]::Error.WriteLine("Refresh incomplete (snapshot may contain partial results), exit code: $exitCode")
    exit $exitCode
}

Write-Host "Snapshot written: $OutputPath" -ForegroundColor Green