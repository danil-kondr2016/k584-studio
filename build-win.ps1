Write-Host "This script will compile K584 Studio."

New-Item -Path . -Name winbuild -ItemType directory
Invoke-WebRequest -Uri https://github.com/msys2/msys2-installer/releases/download/nightly-x86_64/msys2-base-x86_64-latest.sfx.exe -OutFile msys2.exe
.\msys2.exe -y -owinbuild\
Remove-Item msys2.exe

& ".\winbuild\msys64\usr\bin\bash" -lc ' '
& ".\winbuild\msys64\usr\bin\bash" -lc 'pacman --noconfirm -Syuu'
& ".\winbuild\msys64\usr\bin\bash" -lc 'pacman --noconfirm -Syuu'
& ".\winbuild\msys64\usr\bin\bash" -lc 'pacman --noconfirm -Scc'
$env:CHERE_INVOKING="yes"
$env:MSYSTEM="UCRT64"
& ".\winbuild\msys64\usr\bin\bash" -lc './build-msys2.sh'
