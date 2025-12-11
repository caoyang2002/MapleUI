#==========================================================
# 文件名: rebuild.sh
# 作者: simons
# 邮箱: reggiesimons2cy@gmail.com
# 创建时间: Thu Dec 11 08:43:49 2025
#==========================================================

#!/bin/bash
rm -rf build
mkdir build && cd build
cmake ..
cmake --build .

./bin/MapleUI
