clone raylib: git clone https://github.com/raysan5/raylib.git

change directory: cd raylib

cmake: cmake -S raylib -B raylib/build -DBUILD_SHARED_LIBS=OFF -DBUILD_EXAMPLES=OFF && cmake --build raylib/build -j$(nproc)

NOTE 
if it says permission denied, just run chmod +x TCSG

you need the my.lua file in the same directory as the TCSG binary file.
