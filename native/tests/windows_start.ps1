# Installs HERZ from the setup program in this folder, starts it, and installs over it. For real Windows, in .github/workflows/build.yml.
$ErrorActionPreference = "Stop"
$version = (Get-Content native/release/VERSION).Trim()
$setup = (Resolve-Path "HERZ-$version-windows-x86_64-setup.exe").Path
$herz = "$env:LOCALAPPDATA\Programs\HERZ\herz.exe"
$failed = $false

function Check($what, $good) { "$(if ($good) { 'good  ' } else { 'FAILED' }) $what"; if (-not $good) { $script:failed = $true } }
function Said { "$(Get-Content err.txt -Raw)".Trim() }

$p = Start-Process $setup /S -Wait -PassThru
Check "installed, exit code $($p.ExitCode)" ($p.ExitCode -eq 0)
foreach ($i in 1..5) {      # Windows may lay out the memory differently each time
    $p = Start-Process $herz --version -PassThru -RedirectStandardError err.txt -RedirectStandardOutput out.txt
    $null = $p.Handle       # or the exit code gets lost
    $ended = $p.WaitForExit(20000)
    if (-not $ended) { $p.Kill() }
    $out = "$(Get-Content out.txt -Raw)".Trim()
    Check "start $i`: $out $(Said)" ($ended -and $p.ExitCode -eq 0 -and $out -eq "HERZ $version")
}

$p = Start-Process $herz -PassThru -RedirectStandardError err.txt -RedirectStandardOutput out.txt
$null = $p.Handle
Start-Sleep 12
Add-Type -AssemblyName System.Windows.Forms, System.Drawing
$area = [System.Windows.Forms.Screen]::PrimaryScreen.Bounds
$picture = New-Object System.Drawing.Bitmap $area.Width, $area.Height
[System.Drawing.Graphics]::FromImage($picture).CopyFromScreen($area.Location, [System.Drawing.Point]::Empty, $area.Size)
$picture.Save("$pwd/screen.png")
Check "it runs with a window. It said: $(Said)" (-not $p.HasExited -and (Said) -notmatch "failed")

# As the updater does it: the installer waits for the program to end
$update = Start-Process $setup /S -PassThru
$null = $update.Handle
Start-Sleep 3
Check "the installer waits for the program" (-not $update.HasExited)
if (-not $p.HasExited) { $p.Kill() }
$ended = $update.WaitForExit(40000)
Check "installed over it, exit code $($update.ExitCode)" ($ended -and $update.ExitCode -eq 0)
exit [int]$failed
