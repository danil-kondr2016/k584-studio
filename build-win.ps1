param(
	[switch]$FindSystemMSYS2,
	[switch]$ForceDownload,
	[switch]$Clean
)

Write-Information -MessageData "This script will compile K584 Studio." -InformationAction Continue

$msys2_found=$false
$msys2_root=".\winbuild\msys64"
if ( $FindSystemMSYS2 ) {
	foreach ($letter in 'C','D','E','F','G','H','I','J','K','L','M','N','O','P','Q','R','S','T','U','V','W','X','Y','Z','A','B') {
		if ( Test-Path -Path "${letter}:\msys64" -PathType Container ) {
			$msys2_found=$true
			$msys2_root="${letter}:\msys64"
			Write-Information -MessageData "MSYS found at $msys2_root" -InformationAction Continue
			break
		}
	}

	if ($msys2_found=$false) {
		Write-Information -MessageData "System MSYS2 not found, falling back to winbuild\msys64" -InformationAction Continue
	}
}

if ( -not $ForceDownload -and ( Test-Path -Path $msys2_root -PathType Container ) )  {
	Write-Information -MessageData "MSYS2 found at $msys2_root" -InformationAction Continue
	$msys2_found=$true
}

if ( $ForceDownload -and ( Test-Path -Path ".\winbuild" -PathType Container ) ) {
	taskkill /f /im ssh-agent.exe
	Write-Information -MessageData "Cleaning winbuild folder" -InformationAction Continue
	Remove-Item -Recurse -Force ".\winbuild"
}

if ( -not $msys2_found ) {
	Write-Information -MessageData "Downloading MSYS2" -InformationAction Continue
	New-Item -Path . -Name winbuild -ItemType directory | Out-Null
	Invoke-WebRequest -Uri https://github.com/msys2/msys2-installer/releases/download/nightly-x86_64/msys2-base-x86_64-latest.sfx.exe -OutFile msys2.exe
	.\msys2.exe -y -owinbuild\
	Remove-Item msys2.exe | Out-Null
	Copy-Item -Recurse -Force ".\packaging\windows\pacman.d" "$msys2_root\etc"
	& "$msys2_root\usr\bin\bash" -lc ' '
}

& "$msys2_root\usr\bin\bash" -lc 'pacman --noconfirm -Sy msys2-keyring'
& "$msys2_root\usr\bin\bash" -lc 'pacman --noconfirm -Syuu'
& "$msys2_root\usr\bin\bash" -lc 'pacman --noconfirm -Syuu'
& "$msys2_root\usr\bin\bash" -lc 'pacman --noconfirm -Scc'
$env:CHERE_INVOKING="yes"
$env:MSYSTEM="UCRT64"

if ( -not $ForceDownload -and $Clean ) {
	& "$msys2_root\usr\bin\bash" -lc 'cmake --build ./winbuild --target clean'
}

& "$msys2_root\usr\bin\bash" -lc './build-msys2.sh'
