$ErrorActionPreference='Stop'
$root=Join-Path $env:TEMP ([guid]::NewGuid().ToString())
New-Item -Type Directory "$root\assets" | Out-Null
Copy-Item "$PSScriptRoot\Kivora.exe" "$root\Demo.exe"
[IO.File]::WriteAllBytes("$root\assets\data.bin",[byte[]]::new(1100000))
$cmd = @('"' + "$root\Demo.exe" + '" Demo 1.0')
$p=Start-Process "$PSScriptRoot\Kivora.exe" -ArgumentList $cmd -PassThru -Wait
if ($p.ExitCode -ne 0) {throw 'Packaging failed'}
$data=[IO.File]::ReadAllBytes("$root-Setup.exe")
if ([BitConverter]::ToUInt32($data,$data.Length-4) -ne 0x5356494b -or [BitConverter]::ToUInt32($data,$data.Length-16) -ne 3 -or $data.Length -gt 1000000) {throw 'Invalid package'}
$p=Start-Process "$PSScriptRoot\Kivora.exe" -ArgumentList $cmd -PassThru -Wait
if ($p.ExitCode -eq 0) {throw 'Expected overwrite refusal'}
Write-Host "Windows packaging passed. Test installer at $root-Setup.exe"
