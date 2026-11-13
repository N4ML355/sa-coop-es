@echo off
chcp 65001 >nul
rem SA:COOP: installs the ASI loader when the game has none. Run it from the game folder.
cd /d "%~dp0"
rem the game's own files, not its exe: some builds name it otherwise (gta-sa.exe), issue #54
if not exist models\gta3.img (
    echo Aqui no hay archivos del juego. Descomprime el archivo SA-COOP directamente en la carpeta del juego y ejecuta install.bat desde alli.
    pause
    exit /b 1
)
if not exist coop.asi (
    echo Falta coop.asi. Descomprime el archivo SA-COOP entero en la carpeta del juego.
    pause
    exit /b 1
)
rem The game's own vorbisFile.dll has its name inside in lower case ("vorbisfile.dll"), an ASI loader in its place has not.
rem Ultimate ASI Loader (Widescreen Fix brings it as vorbisFile.dll) needs no vorbisHooked.dll: install.bat took it for the
rem game's library and renamed it, and under that name it closed the game ("This library isn't supported", 28.10).
if exist vorbisHooked.dll (
    findstr /m /c:"vorbisfile.dll" vorbisHooked.dll >nul
    if errorlevel 1 (
        findstr /m /c:"vorbisHooked" vorbisFile.dll >nul
        if not errorlevel 1 goto restore
    )
    echo El cargador ASI ya esta instalado. No hace falta cambiar nada.
    echo Puedes iniciar el juego.
    pause
    exit /b 0
)
if not exist vorbisFile.dll (
    echo En la carpeta del juego no hay vorbisFile.dll. Parece que no es GTA San Andreas 1.0.
    pause
    exit /b 1
)
findstr /m /c:"vorbisfile.dll" vorbisFile.dll >nul
if errorlevel 1 (
    echo El juego ya tiene un cargador ASI: vorbisFile.dll no es el original, por ejemplo el de Widescreen Fix.
    echo El propio cargador iniciara SA:COOP, no hace falta cambiar nada. Puedes iniciar el juego.
    pause
    exit /b 0
)
ren vorbisFile.dll vorbisHooked.dll
copy /y "coop\loader\vorbisFile.dll" vorbisFile.dll >nul
if errorlevel 1 (
    ren vorbisHooked.dll vorbisFile.dll
    echo No se pudo copiar el cargador. Si el juego esta en Program Files, ejecuta install.bat como administrador.
    pause
    exit /b 1
)
echo Cargador ASI instalado. El vorbisFile.dll original queda guardado como vorbisHooked.dll.
echo Puedes iniciar el juego.
pause
exit /b 0

:restore
rem vorbisHooked.dll is another loader the old install.bat renamed, and vorbisFile.dll is ours: that one comes back
del vorbisFile.dll
if exist vorbisFile.dll (
    echo No se pudo quitar el cargador de SA-COOP. Cierra el juego y ejecuta install.bat otra vez. Si el juego esta
    echo en Program Files, ejecuta install.bat como administrador.
    pause
    exit /b 1
)
ren vorbisHooked.dll vorbisFile.dll
if not exist vorbisFile.dll (
    echo No se pudo renombrar vorbisHooked.dll a vorbisFile.dll. Renombralo manualmente.
    pause
    exit /b 1
)
echo Tu cargador ASI ^(por ejemplo, el de Widescreen Fix^) vuelve a su sitio: el install.bat antiguo lo habia renombrado
echo a vorbisHooked.dll, y el juego se cerraba con el error «This library isn't supported». El propio cargador iniciara SA:COOP.
echo Puedes iniciar el juego.
pause
