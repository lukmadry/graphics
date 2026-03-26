#include <iostream>
#include <random>
#include <cstdlib>
#include <utility>
#include <cmath>
#include <fstream>
#include <array>
#include <stdlib.h>
#include <vector>
#include <string>
#include <SDL2/SDL.h>

using namespace std;

#ifndef MY_ARRAY_H
#include "my_array.h"
#define MY_ARRAY_H
#endif

#include "spde.h"
#include "figures.h"
#include "sdl_helpers.h"

// TODO: 1) dodac obracanie torusem i jego przyblizanie za pomoca klawiszy 2) sprawdzic czy kolorowanie dziala ok

//Loads individual image as texture
// SDL_Texture* loadTexture( std::string path );
//The window we'll be rendering to
SDL_Window* gWindow = NULL;
//The window renderer
SDL_Renderer* gRenderer = NULL;

int main( int argc, char** argv){

	int N_grid(10);
	int N_STEPS(30);
	int SCREEN_HEIGHT(640), SCREEN_WIDTH(640);
	double dt(0.001), dx;
	bool vis(0);
	std::string fname("test.txt");
	std::string pde_name("array.txt");

	bool bool_axis, dir_axis, ifmove(0);

	// this thing below is to be modularized, the best would be to write your own header file to deal with it
	for (int i = 1; i < argc; i++){
		if (std::string(argv[i]) == "-N_grid")
			N_grid = atoi( argv[i+1]);
		if (std::string(argv[i]) == "-dt")
			dt = atof(argv[i+1]);	
		if (std::string(argv[i]) == "-fname")
			fname = argv[i+1];
		if (std::string(argv[i]) == "--graphics")
			vis = 1;
		if (std::string(argv[i]) == "-height")
			SCREEN_HEIGHT = atoi(argv[i+1]);
		if (std::string(argv[i]) == "-width")
			SCREEN_WIDTH = atoi(argv[i+1]);
	};

	dx = my_div(1, N_grid);

	Array init_cond = generate_gaussian_init_cond(N_grid, 2, 2, dx);

	// not needed for now
	Array noise_array(1,1,1);
	Array pde_soln = generate_solution_array(init_cond, noise_array, dt, dx, 10);

	cout << "computed solution" << endl;

	pde_soln.dump_to_textfile(pde_name, 0);
	pde_soln.normalize();
	Array soln_norm = pde_soln.compute_norm_across_time();

	cout << "computed norm" << std::endl;

	soln_norm.dump_to_textfile(fname, 0);


	double CANVAS_LEFT(-SCREEN_WIDTH/2), CANVAS_RIGHT(SCREEN_WIDTH/2), CANVAS_UP(SCREEN_HEIGHT/2), CANVAS_BOTTOM(-SCREEN_HEIGHT/2);
	double END_OF_LINE(900);

	FrameCoords canvas;
    canvas.left = CANVAS_LEFT;
    canvas.right = CANVAS_RIGHT;
    canvas.bottom = CANVAS_BOTTOM;
    canvas.up = CANVAS_UP;
    
    FrameCoords screen;
    screen.left = 0;
    screen.right = SCREEN_WIDTH;
    screen.bottom = 0;
    screen.up = SCREEN_HEIGHT;

    FrameCoords* canvas_ptr;
    FrameCoords* screen_ptr;

    canvas_ptr = &canvas;
    screen_ptr = &screen;

	Torus display_torus({0,0,400}, 200, 50, N_grid, N_grid, 0, 0, 0, canvas_ptr, screen_ptr);

	display_torus.insert_value_array_time(&pde_soln);
	display_torus.set_colors_to_fill(0,0,0,128,255,128);
	display_torus.set_color_edges(255, 0, 0);

	cout << "time to create a depth map" << endl;

	std::vector<double> depth_map((int) SCREEN_WIDTH * SCREEN_HEIGHT, DEPTH_RENDERING_LIMIT);

	cout << "size of a depth map: " << depth_map.size() << endl;
	std::vector<double>* depth_map_ptr = &depth_map;
	int current_idx = 0;

	cout << "number of triangles to paint: " << display_torus.n_triagnles_to_paint << endl;

	cout << "printing first values in the torus " << endl; 

	cout << display_torus.values->n_dim << endl;
	display_torus.values->print_first_values(5);

	cout << "main loop starts" << endl;

	if (vis){
		cout << gRenderer << endl;

		if( !init(SCREEN_HEIGHT, SCREEN_WIDTH, gRenderer, gWindow) )
	    {
	        printf( "Failed to initialize!\n" );
	    }
	    else
	    {

	    	cout << "RENDERER AFTER INIT POINTER " << gRenderer << endl;
	        {   
	            //Main loop flag
	            bool quit = false;

	            //Event handler
	            SDL_Event e;

	            int push = 0; 
	            //While application is running
	            while( !quit )
	            {
	                //Handle events on queue
	                while( SDL_PollEvent( &e ) != 0 )
	                {
	                    //User requests quit
	                    if( e.type == SDL_QUIT )
	                    {
	                        quit = true;
	                    }

	                    else if (e.type == SDL_KEYDOWN)
	                    {
	                    	switch( e.key.keysym.sym ){
			                    case SDLK_LEFT:
			                        bool_axis = 0;
			                        dir_axis = 0;
			                        ifmove = 1;
			                        break;
			                    case SDLK_RIGHT:
			                        bool_axis = 0;
			                        dir_axis = 1;
			                        ifmove = 1;
			                        break;
			                    case SDLK_UP:
			                        bool_axis = 1;
			                        dir_axis = 1;
			                        ifmove = 1;
			                        break;
			                    case SDLK_DOWN:
			                        bool_axis = 1;
			                        dir_axis = 0;
			                        ifmove = 1;
			                        break;
			                    default:
			                        break;
			                }
			                break;

	                    }
	                }

	                SDL_SetRenderDrawColor( gRenderer, 0x00, 0x00, 0x00, 0xFF );
	                SDL_RenderClear( gRenderer );
	                
	                // cout << "there supposed to be a circle" << endl;
	                display_torus.fill_on_canvas_skeleton(gRenderer, depth_map_ptr, 50);
	                display_torus.set_colors_with_array_time_idx(current_idx, 1);
	                display_torus.fill_on_canvas_full(gRenderer, depth_map_ptr, 1);
	                if (ifmove)
	                	display_torus.rotate((2*dir_axis-1)*0.05, (int) bool_axis);
	                current_idx++;

	                SDL_RenderPresent( gRenderer );
                	SDL_Delay(50);
                	fill_vector(depth_map, DEPTH_RENDERING_LIMIT);

                	cout << "current time " << current_idx << endl << endl;
                	cout << "solution norm: " << soln_norm.get_value(current_idx) << endl;

                	ifmove = 0;
            }
        };
    };
	};
};