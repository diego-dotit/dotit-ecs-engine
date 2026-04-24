cmake -B build -S . `
  -DCMAKE_TOOLCHAIN_FILE=vcpkg/scripts/buildsystems/vcpkg.cmake `
  -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
Write-Host "✓ Build complete: .\build\Debug\EcsEngine.exe"