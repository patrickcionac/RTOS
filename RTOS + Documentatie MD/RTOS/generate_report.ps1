# Script PowerShell pentru generarea raportului TEXT cu progress bars ASCII
# Folosire: .\generate_report.ps1 -SessionNumber 1

param(
    [int]$SessionNumber = 1
)

$inputFile = "sesiuni\output_session_$SessionNumber.txt"
$outputFile = "sesiuni\distributie_taskuri_sesiunea_$SessionNumber.txt"

# Verifică dacă fișierul de input există
if (-not (Test-Path $inputFile)) {
    Write-Host "[ERROR] File not found: $inputFile" -ForegroundColor Red
    exit 1
}

Write-Host "Generating report for Session #$SessionNumber..." -ForegroundColor Cyan

# Analizează fișierul și numără mesajele per task
$t1Count = (Select-String -Path $inputFile -Pattern "^\[T1\]").Count
$t2Count = (Select-String -Path $inputFile -Pattern "^\[T2\]").Count
$t3Count = (Select-String -Path $inputFile -Pattern "^\[T3\]").Count
$totalCount = $t1Count + $t2Count + $t3Count

# Calculează procentele
if ($totalCount -gt 0) {
    $t1Percent = [math]::Round(($t1Count / $totalCount) * 100, 1)
    $t2Percent = [math]::Round(($t2Count / $totalCount) * 100, 1)
    $t3Percent = [math]::Round(($t3Count / $totalCount) * 100, 1)
} else {
    $t1Percent = 0
    $t2Percent = 0
    $t3Percent = 0
}

# Funcție pentru generarea progress bar-ului ASCII
function Get-ProgressBar {
    param(
        [double]$Percent,
        [int]$Width = 100
    )
    
    $filled = [math]::Round(($Percent / 100) * $Width)
    if ($filled -lt 1 -and $Percent -gt 0) { $filled = 1 }
    
    $bar = "[" + ("|" * $filled) + (" " * ($Width - $filled)) + "]"
    return $bar
}

# Generează conținutul raportului TEXT
$textContent = @"
================================================================================
                    DISTRIBUTIE TASK-URI RTOS
                         Sesiunea #$SessionNumber
================================================================================

STATISTICI:

  Task    Mesaje    Procent    Prioritate
  ----    ------    -------    ----------
  T1      $($t1Count.ToString().PadLeft(6))    $($t1Percent.ToString("0.0").PadLeft(5))%    High
  T2      $($t2Count.ToString().PadLeft(6))    $($t2Percent.ToString("0.0").PadLeft(5))%    Medium
  T3      $($t3Count.ToString().PadLeft(6))    $($t3Percent.ToString("0.0").PadLeft(5))%    Low

================================================================================

DISTRIBUTIE VIZUALA:

T1 (High Priority) - $t1Count mesaje ($t1Percent%)
$(Get-ProgressBar -Percent $t1Percent -Width 100) $t1Percent%

T2 (Medium Priority) - $t2Count mesaje ($t2Percent%)
$(Get-ProgressBar -Percent $t2Percent -Width 100) $t2Percent%

T3 (Low Priority) - $t3Count mesaje ($t3Percent%)
$(Get-ProgressBar -Percent $t3Percent -Width 100) $t3Percent%

================================================================================
Total mesaje: $totalCount
Fisier analizat: output_session_$SessionNumber.txt
Generat: $(Get-Date -Format "dd.MM.yyyy HH:mm:ss")
================================================================================
"@

# Salvează raportul TEXT
$textContent | Out-File -FilePath $outputFile -Encoding UTF8

Write-Host ""
Write-Host "✅ Report generated successfully!" -ForegroundColor Green
Write-Host "   File: $outputFile" -ForegroundColor Cyan
Write-Host ""
Write-Host "Statistics:" -ForegroundColor Yellow
Write-Host "  T1: $t1Count messages ($t1Percent%)" -ForegroundColor Red
Write-Host "  T2: $t2Count messages ($t2Percent%)" -ForegroundColor DarkYellow
Write-Host "  T3: $t3Count messages ($t3Percent%)" -ForegroundColor Green
Write-Host ""
