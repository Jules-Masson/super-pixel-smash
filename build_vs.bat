rem Use this batch file to build for Visual Studio
rmdir /s /q _build_vs
mkdir _build_vs
cd _build_vs
cmake .. -A x64
