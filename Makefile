torus_vis: 
	clang++ run_spde.cpp figures.cpp my_array.cpp sdl_helpers.cpp spde.cpp -std=c++17 -o torus -I include -L lib -l SDL2-2.0.0
