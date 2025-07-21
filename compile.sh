cmake -B build -S . -G 'Unix Makefiles'
cmake --build build -j 4
chmod 777 build/cosuit_engine
cd build && ctest