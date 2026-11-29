@echo off
rmdir /S /Q dist 2>nul
mkdir dist\GIRAS
copy x64\Release\GIRAS.exe dist\GIRAS\
xcopy /E /I /Y assets dist\GIRAS\assets
powershell Compress-Archive -Force dist\GIRAS GIRAS_win64.zip