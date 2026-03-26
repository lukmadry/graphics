#include <stdlib.h>
#include <SDL2/SDL.h>

#ifndef SDL_HELPERS_H
#include "sdl_helpers.h"
#define SDL_HELPERS_H
#endif

//The window we'll be rendering to
// extern SDL_Window* gWindow = NULL;

//The window renderer
// extern SDL_Renderer* gRenderer = NULL;


bool init(int SCREEN_WIDTH, int SCREEN_HEIGHT, SDL_Renderer*& gRenderer, SDL_Window*& gWindow)
{
    //Initialization flag
    bool success = true;

    //Initialize SDL
    if( SDL_Init( SDL_INIT_VIDEO ) < 0 )
    {
        printf( "SDL could not initialize! SDL Error: %s\n", SDL_GetError() );
        success = false;
    }
    else
    {
        //Set texture filtering to linear
        if( !SDL_SetHint( SDL_HINT_RENDER_SCALE_QUALITY, "1" ) )
        {
            printf( "Warning: Linear texture filtering not enabled!" );
        }

        //Create window
        gWindow = SDL_CreateWindow( "TORUS_SPDE", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN );
        if( gWindow == NULL )
        {
            printf( "Window could not be created! SDL Error: %s\n", SDL_GetError() );
            success = false;
        }
        else
        {
            //Create renderer for window
            gRenderer = SDL_CreateRenderer( gWindow, -1, SDL_RENDERER_ACCELERATED );
            printf( "just created window inside init function ");
            printf("%p\n", (void*)&gRenderer ); //it's a hack I do not understand
            if( gRenderer == NULL )
            {
                printf( "Renderer could not be created! SDL Error: %s\n", SDL_GetError() );
                success = false;
            }
            else
            {
                //Initialize renderer color
                SDL_SetRenderDrawColor( gRenderer, 0xFF, 0xFF, 0xFF, 0xFF );

                //Initialize PNG loading
                // int imgFlags = IMG_INIT_PNG;
                // if( !( IMG_Init( imgFlags ) & imgFlags ) )
                // {
                //     printf( "SDL_image could not initialize! SDL_image Error: %s\n", IMG_GetError() );
                //     success = false;
                // }
            }
        }
    }

    return success;
}

void close(SDL_Renderer* gRenderer, SDL_Window* gWindow)
{
    //Destroy window    
    SDL_DestroyRenderer( gRenderer );
    SDL_DestroyWindow( gWindow );
    gWindow = NULL;
    gRenderer = NULL;

    SDL_Quit();
};