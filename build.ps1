if (Get-Command make -ErrorAction SilentlyContinue) {
    make -j release
} else {
    x86_64-w64-mingw32-g++ -std=c++23 -O3 -Wall -Wextra -Iinc src/*.cpp src/probes/*.cpp -o frogfetch.exe -ladvapi32 -lstdc++exp
}
