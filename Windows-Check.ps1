# Local interactive Windows desktop required. No elevation or installation.
$ErrorActionPreference='Stop'
$studio=Join-Path $PSScriptRoot 'Kivora.exe'
$work=Join-Path $env:TEMP ("Kivora check "+[guid]::NewGuid())
New-Item -ItemType Directory -Path "$work\App\Extras" -Force | Out-Null
Copy-Item $studio "$work\App\Demo.exe"
[IO.File]::WriteAllBytes("$work\App\Extras\test.bin",[byte[]]::new(2300000))
function Run-Studio([string]$arguments,[int]$expected) {
  $p=Start-Process -FilePath $studio -ArgumentList $arguments -PassThru
  if (!$p.WaitForExit(60000)) { $p.Kill(); throw "Timeout $arguments" }
  if ($p.ExitCode -ne $expected) { throw "Exit code $($p.ExitCode) for $arguments" }
}
Run-Studio ('/verify "' + $PSScriptRoot + '\Kivora-Setup.exe"') 0
foreach($mode in 0,4,5) {
  $output="$work\Demo-$mode.exe"
  $path="$work\Demo-$mode.kiv"
  @("KIVORA=13","source=$work\App\Demo.exe","output=$output","compression=$mode","name=Kivora Test","version=0.1.3","folder=Kivora Test") | Set-Content -Encoding utf8 -LiteralPath $path
  Run-Studio ('/build "'+$path+'"') 0
  Run-Studio ('/verify "'+$output+'"') 0
  Run-Studio ('/build "'+$path+'"') 1
  $b=[IO.File]::ReadAllBytes($output)
  if ($mode -gt 0 -and $b.Length -gt 1500000) {throw 'Unexpected compressed size'}
  $b[$b.Length-17]=$b[$b.Length-17] -bxor 1
  [IO.File]::WriteAllBytes("$work\bad.exe",$b)
  Run-Studio ('/verify "'+$work+'\bad.exe"') 1
}
Write-Host "PASS. Packaging, validation, overwrite protection and tampering checks. Scratch files: $work"
