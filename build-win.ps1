param(
	[switch]$FindSystemMSYS2
)

Write-Host "This script will compile K584 Studio."

$msys2_found=$false
$msys2_root=".\winbuild\msys64"
if ( $FindSystemMSYS2 ) {
	foreach ($letter in 'C','D','E','F','G','H','I','J','K','L','M','N','O','P','Q','R','S','T','U','V','W','X','Y','Z','A','B') {
		if ( Test-Path -Path "${letter}:\msys64" -PathType Container ) {
			$msys2_found=$true
			$msys2_root="${letter}:\msys64"
			break
		}
	}
}

New-Item -Path . -Name winbuild -ItemType directory | Out-Null
if ( -not $msys2_found ) {
	Invoke-WebRequest -Uri https://github.com/msys2/msys2-installer/releases/download/nightly-x86_64/msys2-base-x86_64-latest.sfx.exe -OutFile msys2.exe
	.\msys2.exe -y -owinbuild\
	Remove-Item msys2.exe | Out-Null
	Copy-Item -Recurse -Force ".\packaging\windows\pacman.d" "$msys2_root\etc"
}

& "$msys2_root\usr\bin\bash" -lc ' '
& "$msys2_root\usr\bin\bash" -lc 'pacman --noconfirm -Syuu'
& "$msys2_root\usr\bin\bash" -lc 'pacman --noconfirm -Syuu'
& "$msys2_root\usr\bin\bash" -lc 'pacman --noconfirm -Scc'
$env:CHERE_INVOKING="yes"
$env:MSYSTEM="UCRT64"
& "$msys2_root\usr\bin\bash" -lc './build-msys2.sh'
