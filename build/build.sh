#!/bin/bash
# chmod +x build.sh
# ./build.sh
OUTPUT="../target/server"   # 编译到当前目录下的 server
g++ -std=c++11 -pthread ../src/server.cpp -o "$OUTPUT"
echo "编译完成：$OUTPUT"