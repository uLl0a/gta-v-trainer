@echo off

IF "%~1" == "" GOTO Compile

:Compile

premake5.exe vs2019

if not defined DevEnvDir (
    call "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\Common7\Tools\VsDevCmd.bat"
)
set solutionFile="./build/LivanTrainer.sln"
msbuild /t:Build /p:Configuration=Release -m %solutionFile%

:Done
