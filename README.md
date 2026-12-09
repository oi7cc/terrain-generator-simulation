!!!THIS IS ONLY IF YOU WANNA MODIFY IT!!!

clone raylib: git clone https://github.com/raysan5/raylib.git

change directory: cd raylib

cmake -S . -B build -DBUILD_SHARED_LIBS=OFF -DBUILD_EXAMPLES=OFF && cmake --build build -j$(nproc)

NOTE 
if it says permission denied, just run chmod +x TCSG

you need the my.lua file in the same directory as the TCSG binary file.

!!!FOR ANYONE WHO JUST WANTS TO TEST!!!

you only really need the TCSG file and the my.lua file then.

just run ./TCSG and you should see terrain being generated.

now again, if it says permission denied. just use: chmod +x TCSG

this wont be updated further.
