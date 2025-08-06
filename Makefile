##
# TinyCache
# @Author Fillipe Meireles
# @file
# @version 0.1

initial-build:
	cmake -DCMAKE_EXPORT_COMPILE_COMMANDS=ON -B build

config_and_build:
	cd build && cmake .. && cmake --build .

# end
